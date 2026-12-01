# Selector

A data-driven **selection tree** for Unreal Engine 5. A Selector asset holds a tree of entries. Each entry has a list of **conditions** and a typed **result** value. At runtime you ask the selector to `Select`. It checks the entries against a **context** object that you fill with game state, then returns the result of the first entry whose conditions all pass.

Use it for anything that picks one value from rules you author in data, such as which mesh, montage, sound, AI behavior, loot table or dialogue line to use, without hard-coding `if/else` chains.

![Selector asset editor](Docs/Images/selector-editor-overview.png)
<!-- IMAGE: Full asset editor with the graph, details panel and toolbar visible. -->

---

## Table of contents

- [Features](#features)
- [Installation](#installation)
- [Quick start](#quick-start)
- [How selection works](#how-selection-works)
- [Contexts](#contexts)
- [Conditions](#conditions)
  - [Composite conditions](#composite-conditions)
    - [Editing composite conditions in the graph](#editing-composite-conditions-in-the-graph)
- [C++ usage](#c-usage)
  - [Reading single values](#reading-single-values)
  - [Reading arrays](#reading-arrays)
  - [Reading sets](#reading-sets)
  - [Reading maps](#reading-maps)
  - [Reading a whole container as a typed TArray / TMap](#reading-a-whole-container-as-a-typed-tarray--tmap)
  - [Visiting every entry](#visiting-every-entry)
- [Blueprint usage](#blueprint-usage)
  - [The For Each Selector Result node](#3-the-for-each-selector-result-node)
- [Debugging](#debugging)
  - [Linux: lost mouse releases](#linux-lost-mouse-releases)
- [Module layout](#module-layout)

---

## Features

- **Typed results.** Each Selector asset has one return type. It can be a bool, byte, enum, int, int64, float, double, name, string, text, struct, object or class, or an **Array**, **Set** or **Map** of those.
- **Tree of entries** edited in a graph editor. Each `Select` call moves at most one level down the tree, so you can build multi-step sequences.
- **Contexts and conditions** that you can extend in **C++ or Blueprint**.
- **Per-user state.** Every `FSelector` variable has its own selection state and its own context instance. Two actors using the same asset don't interfere with each other.
- **A typed Blueprint `Select` node** whose `Result` pin matches the asset's return type.
- **Visit every entry** with `FSelector::ForEachResult` in C++ (untyped or typed) or the **For Each Selector Result** Blueprint node, breadth first or depth first. Useful for setup work before the first `Select`, such as granting every ability a selector can pick.
- **A live debugger** in the asset editor that highlights the entry each selector picked during Play In Editor (PIE).

---

## Installation

1. Copy the `Selector` folder into your project's `Plugins/` directory.
2. Regenerate project files and build.
3. Enable **Selector** in *Edit → Plugins* if it isn't enabled already.
4. To use it from C++, add the runtime module to your `*.Build.cs`:

```csharp
PublicDependencyModuleNames.AddRange(new string[]
{
    "Core",
    "CoreUObject",
    "Engine",
    "Selector",
});
```

> `FInstancedPropertyBag` (the type `Select` returns) is in `CoreUObject` (`StructUtils/PropertyBag.h`), so you don't need an extra module for it.

---

## Quick start

1. **Create a context.** In the Content Browser, choose *Right click → Selector → Selector Context*, or subclass `USelectorContext` in C++. See [Contexts](#contexts).
2. **Create the asset.** Choose *Right click → Selector → Selector*. A dialog asks for:
   - **Return type**: the type of value every entry returns. You can't change it later.
   - **Context**: the context class this selector evaluates against.

   ![Create selector dialog](Docs/Images/create-selector-dialog.png)
   <!-- IMAGE: The "Choose Selector return type" dialog with the Return type and Context pickers. -->

3. **Author the tree.** Open the asset, add entries to the graph, set each entry's **Result** value, and add **Conditions** in the details panel.

   ![Entry details](Docs/Images/entry-details.png)
   <!-- IMAGE: An entry node selected, with Result and Conditions shown in the details panel. -->

4. **Use it.** Add an `FSelector` variable to an actor or component, set its **Asset**, then call `Select` from [C++](#c-usage) or [Blueprint](#blueprint-usage).

---

## How selection works

```
Root
├── Entry A   [Conditions: InCombat]
│   ├── Entry A1   [HealthBelow 0.25]
│   └── Entry A2   []                 ← no conditions = always passes
└── Entry B   []
```

Each call to `Select`:

1. If `bShouldGatherContextData` is true, calls `GatherContextData()` on the context first.
2. Looks at the **direct children** of the *current entry*. If nothing is selected yet, it looks at the children of **Root**.
3. Checks those children **in array order** and picks the **first** one whose conditions **all** pass. Conditions combine with AND. An entry with no conditions always passes, and empty condition slots are ignored.
4. If a child matches, it becomes the new current entry and its **Result** is returned.
5. If no child matches, `Select` returns `nullptr` (`Found = false` in Blueprint) and the **current entry is kept**. A later call can still move down once one of its children passes.

When the current entry is a **leaf** (it has no children), the asset's **Leaf Behavior** decides what happens:

| Leaf Behavior     | Effect                                                                                            |
|-------------------|---------------------------------------------------------------------------------------------------|
| `RestartFromRoot` | Clears the current entry and selects from Root's children again in the same call. This is the default. |
| `ReturnNothing`   | Keeps the leaf and returns nothing until you call `Reset`.                                        |

`Reset()` (or **Reset Selector** in Blueprint) clears the current entry, so the next `Select` starts from Root again.

In the example above, with `InCombat` true, the first `Select` returns **A**. The second returns **A1** if health is below 25%, and **A2** otherwise.

---

## Contexts

A **context** (`USelectorContext`) is the data your conditions read. Conditions never query the world directly. They read fields on the context, which keeps them simple, fast and reusable.

Key behavior:

- **One instance per `FSelector`.** The runtime creates a new object of the asset's *Context Class* for each selector variable, on first use. Its initial values come from the class defaults.
- **Owning object.** The context stores a *weak* pointer to the object it gathers data from. By default this is the object that holds the `FSelector`. You can change it with `SetOwningObject` (for example, to point a component's selector at its owning actor).
- **Two ways to fill it.**
  - *Push*: write fields yourself from `GetContext()` before calling `Select(..., false)`.
  - *Pull*: implement `GatherContextData()` and call `Select(..., true)`. It runs before **every** select, so keep it cheap.
- **World access.** `GetWorld()` resolves through the owning object, so Blueprint contexts can use world-context nodes such as traces and timers.

### Creating a context in C++

```cpp
// HealthSelectorContext.h
#pragma once

#include "CoreMinimal.h"
#include "SelectorContext.h"
#include "HealthSelectorContext.generated.h"

UCLASS(Blueprintable, BlueprintType, meta = (DisplayName = "Health Selector Context"))
class MYGAME_API UHealthSelectorContext : public USelectorContext
{
    GENERATED_BODY()

public:
    // Transient: runtime state only. Writes during play never touch the saved asset.
    UPROPERTY(Transient, EditAnywhere, BlueprintReadWrite, Category = "Selector")
    float HealthPercent = 1.f;

    UPROPERTY(Transient, EditAnywhere, BlueprintReadWrite, Category = "Selector")
    bool bIsInCombat = false;

protected:
`   virtual void OnOwningObjectSet_Implementation(UObject* NewOwningObject) override;
    virtual void GatherContextData_Implementation() override;
    
    UPROPERTY(Transient, BlueprintReadOnly, Category = "Selector")
    AMyCharacter* OwningCharacter = nullptr;
};
```

```cpp
// HealthSelectorContext.cpp
#include "HealthSelectorContext.h"

#include "MyCharacter.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(HealthSelectorContext)

void UHealthSelectorContext::OnOwningObjectSet_Implementation(UObject* NewOwningObject)
{
    OwningCharacter = Cast<AMyCharacter>(NewOwningObject);
}

void UHealthSelectorContext::GatherContextData_Implementation()
{
    if (OwningCharacter)
    {
        HealthPercent = OwningCharacter->GetHealthPercent();
        bIsInCombat   = OwningCharacter->IsInCombat();
    }
}
```

> Don't mark your context class `Abstract`. The selector has to instantiate it.

### Creating a context in Blueprint

1. Choose *Add → Selector → Selector Context* and pick `SelectorContext` (or one of your C++ contexts) as the parent.
2. Add variables for the data your conditions need.
3. Override **Gather Context Data** if you want pull-style filling. Use **Get Owning Object** and cast it to your actor.

![Blueprint context](Docs/Images/blueprint-context.png)
<!-- IMAGE: A Blueprint context's Gather Context Data graph that reads values from Get Owning Object. -->

From the Selector asset editor, the **Selector Context** mode button opens the asset's context class. For Blueprint contexts it opens the Blueprint editor. For C++ contexts it opens your code editor.

---

## Conditions

A **condition** (`USelectorCondition`) is a small, configurable rule. It gets the context and returns true or false.

Key behavior:

- **Instanced per entry.** Conditions are `EditInlineNew` / `DefaultToInstanced`. Each entry owns its own copy, so you can set its properties (thresholds, tags, enums) separately on each entry in the details panel.
- **AND logic.** All conditions on an entry must pass for the entry to match. Use **Any Of** / **All Of** for other combinations (see [Composite conditions](#composite-conditions)).
- **The base class always returns false.** Your subclass decides when a condition passes.
- **Cast the context.** A condition receives a `USelectorContext*` and casts it to the concrete type it expects. If the cast fails, return `false`.
- **Keep them `const` and side-effect free.** A condition may run many times per `Select`.

### Creating a condition in C++

```cpp
// HealthBelowCondition.h
#pragma once

#include "CoreMinimal.h"
#include "SelectorCondition.h"
#include "HealthBelowCondition.generated.h"

/** Passes when the context's health is below Threshold. */
UCLASS(meta = (DisplayName = "Health Below"))
class MYGAME_API UHealthBelowCondition : public USelectorCondition
{
    GENERATED_BODY()

public:
    // Set separately on every entry that uses this condition.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Selector", meta = (ClampMin = "0", ClampMax = "1"))
    float Threshold = 0.25f;

protected:
    virtual bool IsSatisfied_Implementation(USelectorContext* Context) const override;
};
```

```cpp
// HealthBelowCondition.cpp
#include "HealthBelowCondition.h"

#include "HealthSelectorContext.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(HealthBelowCondition)

bool UHealthBelowCondition::IsSatisfied_Implementation(USelectorContext* Context) const
{
    const UHealthSelectorContext* HealthContext = Cast<UHealthSelectorContext>(Context);
    return HealthContext && HealthContext->HealthPercent < Threshold;
}
```

### Creating a condition in Blueprint

1. Choose *Add → Selector → Selector Condition*, or click **New Condition** in the Selector asset editor's toolbar. For a condition that combines sub-conditions, see [Creating a composite condition in Blueprint](#creating-a-composite-condition-in-blueprint).
2. Add instance-editable variables for the condition's settings.
3. Override **Is Satisfied**, cast **Context** to your context class, and return the result.

![Blueprint condition](Docs/Images/blueprint-condition.png)
<!-- IMAGE: The Is Satisfied override of a Blueprint condition: cast Context, compare, return. -->

### Tips for extending

- **Make conditions generic and data-driven**, for example `FloatBelow` with a property name, or `HasGameplayTag` with a tag. Then a handful of classes covers most entries.
- **Build a context hierarchy.** For example, `UCharacterContext` → `UEnemyContext`. Conditions written for the base context keep working with derived contexts.
- **For OR logic**, use the built-in [composite conditions](#composite-conditions), or add sibling entries with the same result.

### Composite conditions

The plugin ships two conditions that combine a list of sub-conditions. Add one to an entry like any other condition, then add sub-conditions to it (see [Editing composite conditions in the graph](#editing-composite-conditions-in-the-graph)).

| Condition  | Passes when                        | With no sub-conditions |
|------------|------------------------------------|------------------------|
| **Any Of** | at least one sub-condition passes  | fails                  |
| **All Of** | every sub-condition passes         | passes                 |

- Both stop at the first sub-condition that decides the result.
- Empty slots are ignored, the same as on an entry.
- They can be nested. For example, `All Of [ InCombat, Any Of [ HealthBelow 0.25, OutOfAmmo ] ]`.

#### Editing composite conditions in the graph

Each sub-condition is drawn in its own box inside the composite's node, with the composite's operator word (**OR**, **AND**) between them. Nested composites are drawn as boxes inside boxes, each a little darker than the one around it.

![Composite condition node](Docs/Images/composite-condition-node.png)
<!-- IMAGE: An Any Of condition on an entry, holding a Click Type condition and a nested All Of, with OR and AND separators. -->

To add a sub-condition, right-click the composite and choose **Add Condition to ...**. The menu lists the same condition classes as an entry's **Add Condition**.

- Right-click inside a nested composite's box to add to that composite. The menu then reads **Add Condition to Nested All Of...** (or the nested composite's name).
- Right-click anywhere else on the node, including on a non-composite sub-condition's box, to add to the nearest composite around it.
- New sub-conditions go at the end of the list. Undo removes them.

Each box also has the usual array controls: the class picker changes a sub-condition's type, and the element menu inserts, duplicates or deletes it. Use the **+** button on a **Conditions** row to add an empty slot.

#### Creating a composite condition in C++

Derive from `USelectorCompositeCondition` (`SelectorCompositeConditions.h`). It provides the instanced `Conditions` array, so you only override `IsSatisfied_Implementation`. Override `GetOperatorText_Implementation` to set the word the graph node shows between sub-conditions (Any Of shows **OR**, All Of shows **AND**).

#### Creating a composite condition in Blueprint

1. Choose *Add → Selector → Selector Composite Condition*. This creates a Blueprint whose parent is `SelectorCompositeCondition`.
2. Override **Is Satisfied**. Loop over **Conditions**, skip empty slots, and call **Is Satisfied** on each one with **Context**. If you don't override it, the condition always fails.
3. Override **Get Operator Text** to set the word shown between sub-conditions. If you don't override it, the node shows no separator.

To extend **Any Of** or **All Of** instead, click **New Condition** in the Selector asset editor's toolbar and pick one of them as the parent class.

---

## C++ usage

### Declaring and running a selector

```cpp
// MyCharacter.h
#include "Selector.h"

UCLASS()
class MYGAME_API AMyCharacter : public ACharacter
{
    GENERATED_BODY()

    /** Pick the asset in the details panel. Each character gets its own selection state and context. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Selector")
    FSelector Selector;
};
```

```cpp
// MyCharacter.cpp
#include "SelectorReturnType.h"   // UE::Selector::ResultValuePropertyName
#include "StructUtils/PropertyBag.h"

void AMyCharacter::UpdateSelection()
{
    // "this" is the Owner: the object that holds the FSelector. The runtime state is created on it.
    // true = call GatherContextData() on the context before evaluating.
    const FInstancedPropertyBag* Result = Selector.Select(this, /*bShouldGatherContextData*/ true);
    if (!Result)
    {
        return; // No entry matched (or no asset is set).
    }

    // Every result bag holds exactly one property, named "Value".
    const FName ValueName = UE::Selector::ResultValuePropertyName;
    // ... read it with one of the snippets below.
}
```

### Push-style: filling the context yourself

```cpp
if (UHealthSelectorContext* Context = Cast<UHealthSelectorContext>(Selector.GetContext(this)))
{
    Context->HealthPercent = Health / MaxHealth;
    Context->bIsInCombat   = bInCombat;
}

// The context is already filled, so skip GatherContextData.
const FInstancedPropertyBag* Result = Selector.Select(this, false);
```

`GetContext` creates the runtime state if it doesn't exist yet, so you can fill the context before the first `Select`.

### Other `FSelector` calls

```cpp
Selector.Reset();                         // Next Select starts from Root again.
Selector.SetOwningObject(this, GetOwner()); // The context now gathers data from the owner.
USelectorContext* Context = Selector.GetContext(this);
```

### Reading single values

All getters return `TValueOrError<T, EPropertyBagResult>`. Check `HasValue()` before calling `GetValue()`. An error usually means the asset's return type doesn't match the type you asked for.

```cpp
// int32 / float / bool / FName / FString / FText ...
TValueOrError<int32, EPropertyBagResult> IntResult = Result->GetValueInt32(ValueName);
if (IntResult.HasValue())
{
    const int32 Value = IntResult.GetValue();
}

TValueOrError<float, EPropertyBagResult>   FloatResult = Result->GetValueFloat(ValueName);
TValueOrError<bool, EPropertyBagResult>    BoolResult  = Result->GetValueBool(ValueName);
TValueOrError<FName, EPropertyBagResult>   NameResult  = Result->GetValueName(ValueName);
TValueOrError<FString, EPropertyBagResult> StrResult   = Result->GetValueString(ValueName);

// UObject (typed)
TValueOrError<UStaticMesh*, EPropertyBagResult> MeshResult = Result->GetValueObject<UStaticMesh>(ValueName);
if (MeshResult.HasValue())
{
    MeshComponent->SetStaticMesh(MeshResult.GetValue());
}

// UClass
TValueOrError<UClass*, EPropertyBagResult> ClassResult = Result->GetValueClass(ValueName);

// Struct (returns a pointer into the asset's data, so treat it as read-only)
TValueOrError<FVector*, EPropertyBagResult> VectorResult = Result->GetValueStruct<FVector>(ValueName);
if (VectorResult.HasValue())
{
    const FVector Offset = *VectorResult.GetValue();
}

// Enum
TValueOrError<ECollisionChannel, EPropertyBagResult> EnumResult = Result->GetValueEnum<ECollisionChannel>(ValueName);
```

### Reading arrays

Use `GetArrayRef`, then read the items by index. `FPropertyBagArrayRef` has typed getters (`GetValueFloat(Index)`, `GetValueObject<T>(Index)`, `GetValueStruct<T>(Index)` and so on).

```cpp
TValueOrError<const FPropertyBagArrayRef, EPropertyBagResult> ArrayResult = Result->GetArrayRef(ValueName);
if (ArrayResult.HasValue())
{
    const FPropertyBagArrayRef& Array = ArrayResult.GetValue();
    for (int32 Index = 0; Index < Array.Num(); ++Index)
    {
        // Example: TArray<UStaticMesh*> return type
        TValueOrError<UStaticMesh*, EPropertyBagResult> Mesh = Array.GetValueObject<UStaticMesh>(Index);
        if (Mesh.HasValue())
        {
            // ...
        }

        // Example: TArray<float> return type
        // TValueOrError<float, EPropertyBagResult> Item = Array.GetValueFloat(Index);
    }
}
```

### Reading sets

```cpp
TValueOrError<const FPropertyBagSetRef, EPropertyBagResult> SetResult = Result->GetSetRef(ValueName);
if (SetResult.HasValue())
{
    const FPropertyBagSetRef& Set = SetResult.GetValue();

    // Example: TSet<FName> return type
    TValueOrError<bool, EPropertyBagResult> HasFire = Set.Contains(FName(TEXT("Fire")));
    const int32 Count = Set.Num();
}
```

### Reading maps

For maps, the asset's return type stores the **key** type and the **value** type separately. Use `GetMapRef` and look up values by key. `Find` takes the key type and the value type as template arguments.

```cpp
#include "StructUtils/PropertyBagMapRef.h"

TValueOrError<const FPropertyBagMapRef, EPropertyBagResult> MapResult = Result->GetMapRef(ValueName);
if (MapResult.HasValue())
{
    const FPropertyBagMapRef& Map = MapResult.GetValue();

    // Example: TMap<FName, int32> return type
    TValueOrError<int32, EPropertyBagResult> SwordWeight = Map.Find<FName, int32>(FName(TEXT("Sword")));
    if (SwordWeight.HasValue())
    {
        const int32 Weight = SwordWeight.GetValue();
    }

    TValueOrError<bool, EPropertyBagResult> HasBow = Map.Contains(FName(TEXT("Bow")));
    const int32 Count = Map.Num();
}
```

### Reading a whole container as a typed TArray / TMap

`FPropertyBagMapRef` supports lookups but not iteration. To iterate over every pair, or to use a container as a normal `TArray` / `TMap`, check the property type and then read the memory directly. **Always check the type first.** The cast below is only safe when the property really is that container type.

```cpp
if (const FPropertyBagPropertyDesc* Desc = Result->FindPropertyDescByName(ValueName))
{
    const void* Container = Result->GetValue().GetMemory();

    // TMap<FName, int32>
    const FMapProperty* MapProperty = CastField<FMapProperty>(Desc->CachedProperty);
    if (MapProperty && MapProperty->KeyProp->IsA<FNameProperty>() && MapProperty->ValueProp->IsA<FIntProperty>())
    {
        const TMap<FName, int32>& Weights = *MapProperty->ContainerPtrToValuePtr<TMap<FName, int32>>(Container);
        for (const TPair<FName, int32>& Pair : Weights)
        {
            UE_LOG(LogMyGame, Log, TEXT("%s = %d"), *Pair.Key.ToString(), Pair.Value);
        }
    }

    // TArray<float>
    const FArrayProperty* ArrayProperty = CastField<FArrayProperty>(Desc->CachedProperty);
    if (ArrayProperty && ArrayProperty->Inner->IsA<FFloatProperty>())
    {
        const TArray<float>& Values = *ArrayProperty->ContainerPtrToValuePtr<TArray<float>>(Container);
    }
}
```

> The result points into the shared asset. **Don't modify it.** Copy the value if you need to change it.

### Visiting every entry

`ForEachResult` calls a lambda once for the Result of **every entry** in the asset, whether or not its conditions would pass. Use it when you need all the possible values up front. For example, grant every ability a selector can pick, or preload every mesh it can return.

It only reads the asset:

- **Conditions aren't evaluated**, and the context isn't used.
- **The selection isn't changed.** You can call it before, between or after `Select` calls, and `Select` carries on where it was.
- **No runtime state is needed.** It works before the first `Select` and doesn't create the runtime state. With no **Asset** set, it visits nothing.

Each entry is visited **exactly once**. Root has no Result, so it isn't visited, and empty entry slots are skipped.

#### Untyped

The lambda receives the same `FInstancedPropertyBag` that `Select` returns, so you read it with the getters shown above.

```cpp
Selector.ForEachResult([](const FInstancedPropertyBag& Result)
{
    TValueOrError<float, EPropertyBagResult> Value = Result.GetValueFloat(UE::Selector::ResultValuePropertyName);
});
```

#### Typed

`ForEachResult<T>` reads each value as `T` and passes it to the lambda directly. Values are passed by reference to the asset's data, without copying. The one exception is raw object pointers (`U*`), which are passed by value.

```cpp
// Return type: Class reference to UGameplayAbility
AbilitySelector.ForEachResult<TSubclassOf<UGameplayAbility>>([&](const TSubclassOf<UGameplayAbility>& AbilityClass)
{
    if (AbilityClass)
    {
        AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(AbilityClass));
    }
});

// Return type: Map of Name to Vector
Selector.ForEachResult<TMap<FName, FVector>>([](const TMap<FName, FVector>& Offsets) { /* ... */ });
```

`T` must match the asset's return type:

| Return type            | `T`                                                                                     |
|------------------------|-----------------------------------------------------------------------------------------|
| Bool, numbers          | `bool`, `uint8`, `int32`, `int64`, `float`, `double` (and the other integer sizes)      |
| Name, String, Text     | `FName`, `FString`, `FText`                                                             |
| Enum                   | The `enum class` itself. Old-style namespace enums need `TEnumAsByte<E>`.               |
| Struct                 | The struct (`FVector`, `FTransform`, your USTRUCT), or a parent struct                  |
| Object                 | `TObjectPtr<U>` or `U*`, where `U` is the stored class or one of its parents            |
| Class                  | `TSubclassOf<U>`                                                                        |
| Soft object / class    | `TSoftObjectPtr<U>` / `TSoftClassPtr<U>`                                                |
| Array / Set / Map      | `TArray<E>`, `TSet<E>`, `TMap<K, V>` of the types above                                 |

- Inside containers, write object elements as `TObjectPtr<U>`. `TArray<U*>` doesn't compile, because the stored elements are `TObjectPtr` and can't safely be read as raw pointers.
- Entries whose value can't be read as `T` are skipped. `ForEachResult<T>` returns **false** if any entry was skipped, which usually means `T` doesn't match the return type.
- The type rules live in `SelectorResultValueType.h` (`UE::Selector::TResultValueType<T>`).

#### Visit order

Both versions take an optional `ESelectorTraversalOrder`. Siblings are always visited in array order.

| Order                     | Visits                                                                                      | Example tree in [How selection works](#how-selection-works) |
|---------------------------|---------------------------------------------------------------------------------------------|----------------------------------------|
| `BreadthFirst` (default)  | Level by level: all of Root's entries, then all of their children, and so on.               | A, B, A1, A2                           |
| `DepthFirst`              | An entry, then all of its descendants, before its next sibling. This is the order `Select` checks entries. | A, A1, A2, B                           |

```cpp
Selector.ForEachResult<float>([](const float& Value) { /* ... */ }, ESelectorTraversalOrder::DepthFirst);
```

---

## Blueprint usage

### 1. Add a Selector variable

Add a variable of type **Selector** to your Blueprint, then set its **Asset** in the variable's default value.

![Selector variable](Docs/Images/bp-selector-variable.png)
<!-- IMAGE: Details panel of a Selector variable with the Asset picker set. -->

> The `Select` and `For Each Selector Result` nodes read the **Result** pin type from the asset set as the variable's *default* value. If the asset isn't set yet, the type is taken from whatever you connect to **Result**.

### 2. The Select node

Right-click in the graph and search for **Select** (category *Selector*). Connect your Selector variable to the **Selector** pin.

![Select node](Docs/Images/bp-select-node.png)
<!-- IMAGE: The "Select <AssetName>" node with the Selector, Gather Context Data, Found and Result pins. -->

| Pin                     | Description                                                                                          |
|-------------------------|------------------------------------------------------------------------------------------------------|
| **Selector**            | The Selector variable to evaluate.                                                                   |
| **Gather Context Data** | If true, calls the context's *Gather Context Data* before evaluating.                                |
| **Found**               | True when an entry matched. **Result** is only valid when this is true.                              |
| **Result**              | The matched entry's value, typed to the asset's return type. This can be a single value, Array, Set or Map. |

Container results come out as normal Blueprint arrays, sets and maps, so you can use **For Each Loop**, **Find**, **Keys**, **Values** and other standard nodes on them.

![Select with map result](Docs/Images/bp-select-map.png)
<!-- IMAGE: A Select node with a Map Result feeding a Find node, and an Array Result feeding a For Each Loop. -->

The node updates its **Result** type when you assign or swap the variable's default asset, and again just before the Blueprint compiles. If a link on **Result** no longer fits the new type, it's kept and the compiler reports it, rather than the link silently disappearing. If a node still looks out of date, right-click it and choose **Refresh Node**. If the types don't match at runtime, **Found** is false and the selector logs a `LogSelector` warning.

### 3. The For Each Selector Result node

Right-click in the graph and search for **For Each Selector Result** (category *Selector*). Connect your Selector variable to the **Selector** pin. **Loop Body** runs once for every entry in the asset, with that entry's value on **Result**. This is the Blueprint version of [`ForEachResult`](#visiting-every-entry): conditions aren't evaluated, the selection isn't changed, and it works before the first **Select**.

![For Each Selector Result node](Docs/Images/bp-foreach-node.png)
<!-- IMAGE: The "For Each Result in <AssetName>" node with the Selector, Order, Loop Body, Result and Completed pins. -->

| Pin            | Description                                                                                                  |
|----------------|--------------------------------------------------------------------------------------------------------------|
| **Selector**   | The Selector variable whose entries are visited. Like **Select**, it only accepts a variable.               |
| **Order**      | **Breadth First** (default) or **Depth First**. See [Visit order](#visit-order).                            |
| **Loop Body**  | Runs once per entry.                                                                                         |
| **Result**     | The current entry's value, typed the same way as the **Select** node's **Result**.                         |
| **Completed**  | Runs after every entry has been visited.                                                                     |

If an entry's value doesn't match the **Result** type at runtime, that entry is skipped and a `LogSelector` warning is logged.

For example, to grant every ability a selector can pick when the character spawns, and later use **Select** to choose which one to activate:

![Granting abilities with For Each](Docs/Images/bp-foreach-abilities.png)
<!-- IMAGE: Event BeginPlay → For Each Selector Result (Result: Gameplay Ability class) → Give Ability. -->

### 4. Other nodes

| Node                            | Description                                                                         |
|---------------------------------|-------------------------------------------------------------------------------------|
| **Get Selector Context**        | Returns this selector's context, created if needed. Cast it to your context class to set values before **Select**. |
| **Reset Selector**              | Clears the selection so the next **Select** starts from Root.                       |
| **Set Selector Owning Object**  | Changes the object the context gathers data from.                                  |

![Push-style Blueprint](Docs/Images/bp-push-context.png)
<!-- IMAGE: Get Selector Context → Cast to MyContext → set variables → Select (Gather Context Data unchecked). -->

---

## Debugging

- **Debug object dropdown.** In the Selector asset editor toolbar, pick a running `FSelector` variable during PIE. The graph highlights the entry its last `Select` picked.
- **Live context.** While a debug object is selected, the context panel shows that instance's live values. Edits apply until play stops.
- **Logs.** The plugin logs to the **`LogSelector`** category. Filter on it in the Output Log, or raise its verbosity with:

```
Log LogSelector Verbose
```

![Debugger](Docs/Images/debugger.png)
<!-- IMAGE: Asset editor during PIE with a debug object selected and the current entry highlighted. -->

### Linux: lost mouse releases

On Linux, the engine drops a mouse release addressed to a window that no longer exists. Graph action menus (**Add Entry**, **Add Condition**) run their action and close on the mouse press, so the release is lost and Slate keeps the left button held. Until the next click, right-clicks open no context menu and conditions follow the mouse.

`SelectorEditor` works around this on Linux with an input pre-processor (`FSelectorLostMouseReleaseProcessor`). When a left press starts in a menu window and that menu closes while the button still reads as held, it sends Slate the missing release and consumes it, so no widget receives a stray click. It is registered for the whole editor, so it also fixes the same problem in other graph editors such as Behavior Trees. Other platforms are not affected and don't register it.

---

## Module layout

| Module                  | Type         | Contents                                                                 |
|-------------------------|--------------|--------------------------------------------------------------------------|
| `Selector`              | Runtime      | `FSelector`, `USelectorContext`, `USelectorCondition`, the data asset, runtime evaluation, Blueprint library |
| `SelectorUncookedOnly`  | UncookedOnly | The `Select` and `For Each Selector Result` K2 nodes (`UK2Node_SelectorSelect`, `UK2Node_SelectorForEach`) |
| `SelectorEditor`        | Editor       | Asset editor, graph, factories, details customizations, debugger, Linux mouse-release workaround |

Only the `Selector` runtime module ships in cooked builds. Game code should depend on `Selector` only.
