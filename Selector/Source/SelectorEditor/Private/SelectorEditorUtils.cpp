#include "SelectorEditorUtils.h"

bool SelectorPinTypeUtils::IsPinCategorySupported(const FName& PinCategory)
{
    return PinCategory == UEdGraphSchema_K2::PC_Boolean 
    || PinCategory == UEdGraphSchema_K2::PC_Byte 
    || PinCategory == UEdGraphSchema_K2::PC_Enum 
    || PinCategory == UEdGraphSchema_K2::PC_Int 
    || PinCategory == UEdGraphSchema_K2::PC_Int64
    || PinCategory == UEdGraphSchema_K2::PC_Real
    || PinCategory == UEdGraphSchema_K2::PC_Double
    || PinCategory == UEdGraphSchema_K2::PC_Name 
    || PinCategory == UEdGraphSchema_K2::PC_String 
    || PinCategory == UEdGraphSchema_K2::PC_Text 
    || PinCategory == UEdGraphSchema_K2::PC_Struct 
    || PinCategory == UEdGraphSchema_K2::PC_Object 
    || PinCategory == UEdGraphSchema_K2::PC_Class
    || PinCategory == UEdGraphSchema_K2::PC_SoftObject
    || PinCategory == UEdGraphSchema_K2::PC_SoftClass;
}

bool SelectorPinTypeUtils::ConvertPinTypeToPropertyType(const FName& Category, const FName& SubCategory, TWeakObjectPtr<UObject> SubCategoryObject, FSelectorPropertyType& OutPropertyType)
{
    if (!IsPinCategorySupported(Category)) return false;
    
    OutPropertyType = {};
    
    if (Category == UEdGraphSchema_K2::PC_Boolean)
    {
        OutPropertyType.PropertyType = EPropertyBagPropertyType::Bool;
    }
    else if (Category == UEdGraphSchema_K2::PC_Byte || Category == UEdGraphSchema_K2::PC_Enum)
    {
        // C++ enums are represented as bytes while blueprint enums are represented as PC_Enum
        if (TObjectPtr<UEnum> Enum = Cast<UEnum>(SubCategoryObject))
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Enum;
            OutPropertyType.PropertyTypeObject = Enum;
        }
        else
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Byte;
        }
    }
    else if (Category == UEdGraphSchema_K2::PC_Int)
    {
        OutPropertyType.PropertyType = EPropertyBagPropertyType::Int32;
    }
    else if (Category == UEdGraphSchema_K2::PC_Int64)
    {
        OutPropertyType.PropertyType = EPropertyBagPropertyType::Int64;
    }
    else if (Category == UEdGraphSchema_K2::PC_Real)
    {
        if (SubCategory == UEdGraphSchema_K2::PC_Double)
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Double;
        }
        else
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Float;
        }
    }
    else if (Category == UEdGraphSchema_K2::PC_Name)
    {
        OutPropertyType.PropertyType = EPropertyBagPropertyType::Name;
    }
    else if (Category == UEdGraphSchema_K2::PC_String)
    {
        OutPropertyType.PropertyType = EPropertyBagPropertyType::String;
    }
    else if (Category == UEdGraphSchema_K2::PC_Text)
    {
        OutPropertyType.PropertyType = EPropertyBagPropertyType::Text;
    }
    else if (Category == UEdGraphSchema_K2::PC_Struct)
    {
        if (TObjectPtr<UObject> ScriptStruct = Cast<UScriptStruct>(SubCategoryObject))
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Struct;
            OutPropertyType.PropertyTypeObject = ScriptStruct;
        }
        else
        {
            return false;
        }
    }
    else if (Category == UEdGraphSchema_K2::PC_Object)
    {
        if (TObjectPtr<UObject> ObjectClass = Cast<UClass>(SubCategoryObject))
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Object;
            OutPropertyType.PropertyTypeObject = ObjectClass;
        }
        else
        {
            return false;
        }
    }
    else if (Category == UEdGraphSchema_K2::PC_Class)
    {
        if (TObjectPtr<UObject> ObjectClass = Cast<UClass>(SubCategoryObject))
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::Class;
            OutPropertyType.PropertyTypeObject = ObjectClass;
        }
        else
        {
            return false;
        }
    }
    else if (Category == UEdGraphSchema_K2::PC_SoftObject)
    {
        if (TObjectPtr<UObject> ObjectClass = Cast<UClass>(SubCategoryObject))
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::SoftObject;
            OutPropertyType.PropertyTypeObject = ObjectClass;
        }
        else
        {
            return false;
        }
    }
    else if (Category == UEdGraphSchema_K2::PC_SoftClass)
    {
        if (TObjectPtr<UObject> ObjectClass = Cast<UClass>(SubCategoryObject))
        {
            OutPropertyType.PropertyType = EPropertyBagPropertyType::SoftClass;
            OutPropertyType.PropertyTypeObject = ObjectClass;
        }
        else
        {
            return false;
        }
    }
    else
    {
        // Unsupported category.
        return false;
    }
    
    return true;
}

bool SelectorPinTypeUtils::ConvertPinTypeToPropertyBagType(const FEdGraphPinType& PinType, FSelectorReturnType& OutReturnType)
{
	// Translate Blueprint pin category, subcategory,
	// referenced type and container information into
	// the runtime descriptor.
    if (!IsPinCategorySupported(PinType.PinCategory)) return false;
    
    OutReturnType = {};
    if (!ConvertPinTypeToPropertyType(PinType.PinCategory, PinType.PinSubCategory, PinType.PinSubCategoryObject, OutReturnType.ValueType))
    {
        OutReturnType = {};
        return false;
    }
    
    // Set container type
    switch (PinType.ContainerType)
    {
    case EPinContainerType::None:
        OutReturnType.ContainerType = EPropertyBagContainerType::None;
        break;
        
    case EPinContainerType::Array:
        OutReturnType.ContainerType = EPropertyBagContainerType::Array;
        break;
        
    case EPinContainerType::Set:
        OutReturnType.ContainerType = EPropertyBagContainerType::Set;
        break;
        
    case EPinContainerType::Map:
        OutReturnType.ContainerType = EPropertyBagContainerType::Map;
        // Set value type
        if (!ConvertPinTypeToPropertyType(PinType.PinValueType.TerminalCategory, PinType.PinValueType.TerminalSubCategory, PinType.PinValueType.TerminalSubCategoryObject, OutReturnType.MapValueType))
        {
            OutReturnType = {};
            return false;
        }
        break;
    }
    
    return true;
}