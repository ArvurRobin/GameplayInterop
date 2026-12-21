//	Copyright © 2027 Robin Hasenbach
//	SPDX-License-Identifier: Apache-2.0
//
//=============================================================================
//	PLUGIN:		GameplayInterop
//	MODULE:		GameplayInterop
//	FILE:		GameplayInterop.h
//
//	DESCRIPTION:
//	Defines the GameplayInterop module and its startup and shutdown
//	initialization routines.
//=============================================================================

#pragma once

#include "Modules/ModuleManager.h"

class FGameplayInteropModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
