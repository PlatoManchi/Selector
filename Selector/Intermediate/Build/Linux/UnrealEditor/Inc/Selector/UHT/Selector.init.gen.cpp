// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeSelector_init() {}
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
	static FPackageRegistrationInfo Z_Registration_Info_UPackage__Script_Selector;
	FORCENOINLINE UPackage* Z_Construct_UPackage__Script_Selector(ETypeConstructPhase)
	{
		if (!Z_Registration_Info_UPackage__Script_Selector.OuterSingleton)
		{
		static const UECodeGen_Private::FPackageParams PackageParams = {
			"/Script/Selector",
			nullptr,
			0,
			PKG_CompiledIn | 0x00000000,
			0x7EC9E598,
			0x517D722E,
			METADATA_PARAMS(0, nullptr)
		};
		UECodeGen_Private::ConstructUPackage(Z_Registration_Info_UPackage__Script_Selector.OuterSingleton, PackageParams);
	}
	return Z_Registration_Info_UPackage__Script_Selector.OuterSingleton;
}
static FRegisterCompiledInInfo Z_CompiledInDeferPackage_UPackage__Script_Selector(Z_Construct_UPackage__Script_Selector, TEXT("/Script/Selector"), Z_Registration_Info_UPackage__Script_Selector, CONSTRUCT_RELOAD_VERSION_INFO(FPackageReloadVersionInfo, 0x7EC9E598, 0x517D722E));
PRAGMA_ENABLE_DEPRECATION_WARNINGS
