#include "Modules/ModuleManager.h"

#if WITH_EDITOR
#include "Editor.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Misc/CoreDelegates.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UObjectIterator.h"

#include "K2Node_SelectorForEach.h"
#include "K2Node_SelectorSelect.h"
#include "Selector.h"
#include "SelectorK2NodeHelpers.h"
#endif

/**
 * Keeps the Selector K2 nodes' Result pin type in sync with the asset set as their Selector variable's
 * default value. Neither editing that default nor compiling (outside of load) rebuilds nodes, so without
 * this a node placed before the asset was assigned would keep a wildcard Result pin.
 */
class FSelectorUncookedOnlyModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
#if WITH_EDITOR
		PropertyChangedHandle = FCoreUObjectDelegates::OnObjectPropertyChanged.AddRaw(this, &FSelectorUncookedOnlyModule::OnObjectPropertyChanged);

		// GEditor doesn't exist yet when Default-phase modules start up.
		if (GEditor)
		{
			RegisterPreCompile();
		}
		else
		{
			PostEngineInitHandle = FCoreDelegates::GetOnPostEngineInit().AddRaw(this, &FSelectorUncookedOnlyModule::RegisterPreCompile);
		}
#endif
	}

	virtual void ShutdownModule() override
	{
#if WITH_EDITOR
		FCoreUObjectDelegates::OnObjectPropertyChanged.Remove(PropertyChangedHandle);
		FCoreDelegates::GetOnPostEngineInit().Remove(PostEngineInitHandle);
		if (GEditor && PreCompileHandle.IsValid())
		{
			GEditor->OnBlueprintPreCompile().Remove(PreCompileHandle);
		}
#endif
	}

#if WITH_EDITOR
private:
	void RegisterPreCompile()
	{
		// GEditor is null in commandlets and -game.
		if (GEditor && !PreCompileHandle.IsValid())
		{
			PreCompileHandle = GEditor->OnBlueprintPreCompile().AddRaw(this, &FSelectorUncookedOnlyModule::OnBlueprintPreCompile);
		}
	}

	/** Before compiling, so EarlyValidation and ExpandNode see the current asset's type. */
	void OnBlueprintPreCompile(UBlueprint* Blueprint)
	{
		// Loading already rebuilds every node.
		if (!Blueprint || Blueprint->bIsRegeneratingOnLoad)
		{
			return;
		}

		RefreshNodesIn<UK2Node_SelectorSelect>(*Blueprint);
		RefreshNodesIn<UK2Node_SelectorForEach>(*Blueprint);
	}

	/** Updates the nodes right away when a Selector variable's default value is edited. */
	void OnObjectPropertyChanged(UObject* Object, FPropertyChangedEvent& Event)
	{
		// Variable defaults live on class default objects.
		if (!Object || !Object->HasAnyFlags(RF_ClassDefaultObject))
		{
			return;
		}

		// No property (e.g. undo): any Selector variable may have changed.
		FName VariableName = NAME_None;
		if (const FProperty* ChangedProperty = Event.MemberProperty ? Event.MemberProperty : Event.Property)
		{
			const FStructProperty* StructProperty = CastField<FStructProperty>(ChangedProperty);
			if (!StructProperty || StructProperty->Struct != FSelector::StaticStruct())
			{
				return;
			}
			VariableName = StructProperty->GetFName();
		}

		RefreshNodesUsingVariable<UK2Node_SelectorSelect>(VariableName);
		RefreshNodesUsingVariable<UK2Node_SelectorForEach>(VariableName);
	}

	template<typename NodeType>
	static void RefreshNodesIn(const UBlueprint& Blueprint)
	{
		TArray<NodeType*> Nodes;
		FBlueprintEditorUtils::GetAllNodesOfClass(&Blueprint, Nodes);
		for (NodeType* Node : Nodes)
		{
			Node->RefreshFromSelectorDefaults();
		}
	}

	/** VariableName None refreshes every node. Variables are matched by name, since the getter may be on another Blueprint. */
	template<typename NodeType>
	static void RefreshNodesUsingVariable(FName VariableName)
	{
		for (TObjectIterator<NodeType> It(RF_ClassDefaultObject); It; ++It)
		{
			NodeType* Node = *It;
			if (!IsValid(Node) || !Node->GetGraph())
			{
				continue;
			}

			if (VariableName.IsNone() || UE::SelectorUncookedOnly::GetSelectorVariableName(Node->GetSelectorPin()) == VariableName)
			{
				Node->RefreshFromSelectorDefaults();
			}
		}
	}

	FDelegateHandle PropertyChangedHandle;
	FDelegateHandle PostEngineInitHandle;
	FDelegateHandle PreCompileHandle;
#endif
};

IMPLEMENT_MODULE(FSelectorUncookedOnlyModule, SelectorUncookedOnly)
