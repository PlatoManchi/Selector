// Copyright Epic Games, Inc. All Rights Reserved.

#include "SelectorModule.h"

#include "SelectorLog.h"

DEFINE_LOG_CATEGORY(LogSelector);

#define LOCTEXT_NAMESPACE "FSelectorModule"

void FSelectorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FSelectorModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FSelectorModule, Selector)
