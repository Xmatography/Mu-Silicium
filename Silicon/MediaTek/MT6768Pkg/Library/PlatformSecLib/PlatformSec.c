/**
  Copyright (c) 2011-2012, ARM Limited. All rights reserved.
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/BaseMemoryLib.h>
#include <Library/IoLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/PlatformSecLib.h>

#include "PlatformRegisters.h"

VOID
DisableWatchDogTimer ()
{
  EFI_STATUS                   Status;
  EFI_MEMORY_REGION_DESCRIPTOR WDogRegion;

  // Locate "WatchDog Timer" Memory Region
  Status = LocateMemoryRegionByName ("WatchDog Timer", &WDogRegion);
  if (EFI_ERROR (Status)) {
    return;
  }

  // Disable WatchDog Timer
  MmioWrite32 (WDogRegion.Address, WDT_MODE_KEY);
}

VOID
EnableConstantBlending ()
{
  EFI_STATUS                   Status;
  EFI_MEMORY_REGION_DESCRIPTOR OvlRegion;
  EFI_MEMORY_REGION_DESCRIPTOR DisplayPoolRegion;

  // Clear LK Boot Logo Overlay Buffer (Layer 3) if present so Layer 0 is visible
  Status = LocateMemoryRegionByName ("Display Pool", &DisplayPoolRegion);
  if (!EFI_ERROR (Status) && DisplayPoolRegion.Address != 0 && DisplayPoolRegion.Length != 0) {
    ZeroMem ((VOID *)DisplayPoolRegion.Address, DisplayPoolRegion.Length);
  }

  // Locate "Display OVL" Memory Region
  Status = LocateMemoryRegionByName ("Display OVL", &OvlRegion);
  if (EFI_ERROR (Status)) {
    return;
  }

  // Disable Extra OVL Layers (e.g. LK Logo on Layer 3) and keep Layer 0 enabled
  MmioAndThenOr32 (OvlRegion.Address + OVL_SRC_CON, ~(BIT1 | BIT2 | BIT3), OVL_L0_EN);

  // Enable Constant Blending on Layer 0
  MmioOr32 (OvlRegion.Address + OVL_PITCH_OFFSET (0), OVL_CONST_BLEND);
}

VOID
PlatformInitialize ()
{
  // Disable WatchDog Timer
  DisableWatchDogTimer ();

  // Enable Constant Blending
  EnableConstantBlending ();
}
