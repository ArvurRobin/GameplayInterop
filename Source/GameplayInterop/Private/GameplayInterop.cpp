//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInterop.cpp
//
//	DESCRIPTION:
//	Implements the GameplayInterop module, including its startup and
//	shutdown initialization routines.
//=============================================================================

#include "GameplayInterop.h"

#define LOCTEXT_NAMESPACE "FGameplayInteropModule"

void FGameplayInteropModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FGameplayInteropModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FGameplayInteropModule, GameplayInterop)