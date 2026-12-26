#include "Subsystems/VehicleConfiguratorSubsystem.h"
#include "Data/VehicleConfigDataAsset.h"
#include "VehicleConfigurator.h"

bool UVehicleConfiguratorSubsystem::InitializeCatalog(UVehicleConfigDataAsset* InCatalog, bool bBroadcastCurrentState)
{
	if (!InCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("InitializeCatalog called with null catalog."));
		return false;
	}

	ActiveCatalog = InCatalog;
	CurrentState = ActiveCatalog->DefaultState;

	if (ActiveCatalog->PaintOptions.Num() > 0 && !ActiveCatalog->PaintOptions.IsValidIndex(CurrentState.PaintIndex))
	{
		CurrentState.PaintIndex = 0;
	}
	if (ActiveCatalog->CaliperOptions.Num() > 0 && !ActiveCatalog->CaliperOptions.IsValidIndex(CurrentState.CaliperIndex))
	{
		CurrentState.CaliperIndex = 0;
	}
	if (ActiveCatalog->RimOptions.Num() > 0 && !ActiveCatalog->RimOptions.IsValidIndex(CurrentState.RimIndex))
	{
		CurrentState.RimIndex = 0;
	}
	if (ActiveCatalog->InteriorOptions.Num() > 0 && !ActiveCatalog->InteriorOptions.IsValidIndex(CurrentState.InteriorIndex))
	{
		CurrentState.InteriorIndex = 0;
	}

	OnCatalogInitialized.Broadcast(ActiveCatalog, CurrentState);

	if (bBroadcastCurrentState)
	{
		BroadcastFullState();
	}

	UE_LOG(LogVehicleConfigurator, Log, TEXT("Initialized catalog '%s'."), *ActiveCatalog->GetName());
	return true;
}

bool UVehicleConfiguratorSubsystem::SelectPaint(int32 PaintIndex)
{
	if (!ActiveCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectPaint failed: no active catalog."));
		return false;
	}

	FVehiclePaintOption Option;
	if (!ActiveCatalog->GetPaintOption(PaintIndex, Option))
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectPaint failed: invalid index %d."), PaintIndex);
		return false;
	}

	if (CurrentState.PaintIndex == PaintIndex)
	{
		return false;
	}

	CurrentState.PaintIndex = PaintIndex;
	OnPaintChanged.Broadcast(PaintIndex, Option);
	return true;
}

bool UVehicleConfiguratorSubsystem::SelectPaintById(FName OptionId)
{
	if (!ActiveCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectPaintById failed: no active catalog."));
		return false;
	}

	const int32 FoundIndex = ActiveCatalog->FindPaintIndexById(OptionId);
	if (FoundIndex == INDEX_NONE)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectPaintById failed: option '%s' not found."), *OptionId.ToString());
		return false;
	}

	return SelectPaint(FoundIndex);
}

bool UVehicleConfiguratorSubsystem::SelectCaliper(int32 CaliperIndex)
{
	if (!ActiveCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectCaliper failed: no active catalog."));
		return false;
	}

	FVehicleColorZoneOption Option;
	if (!ActiveCatalog->GetCaliperOption(CaliperIndex, Option))
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectCaliper failed: invalid index %d."), CaliperIndex);
		return false;
	}

	if (CurrentState.CaliperIndex == CaliperIndex)
	{
		return false;
	}

	CurrentState.CaliperIndex = CaliperIndex;
	OnCaliperChanged.Broadcast(CaliperIndex, Option);
	return true;
}

bool UVehicleConfiguratorSubsystem::SelectRim(int32 RimIndex)
{
	if (!ActiveCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectRim failed: no active catalog."));
		return false;
	}

	FVehicleColorZoneOption Option;
	if (!ActiveCatalog->GetRimOption(RimIndex, Option))
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectRim failed: invalid index %d."), RimIndex);
		return false;
	}

	if (CurrentState.RimIndex == RimIndex)
	{
		return false;
	}

	CurrentState.RimIndex = RimIndex;
	OnRimChanged.Broadcast(RimIndex, Option);
	return true;
}

bool UVehicleConfiguratorSubsystem::SelectInterior(int32 InteriorIndex)
{
	if (!ActiveCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectInterior failed: no active catalog."));
		return false;
	}

	FVehicleColorZoneOption Option;
	if (!ActiveCatalog->GetInteriorOption(InteriorIndex, Option))
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectInterior failed: invalid index %d."), InteriorIndex);
		return false;
	}

	if (CurrentState.InteriorIndex == InteriorIndex)
	{
		return false;
	}

	CurrentState.InteriorIndex = InteriorIndex;
	OnInteriorChanged.Broadcast(InteriorIndex, Option);
	return true;
}

bool UVehicleConfiguratorSubsystem::SetDoorOpen(EVehicleDoorSide Side, bool bOpen)
{
	bool& bCurrentFlag = (Side == EVehicleDoorSide::Left) ? CurrentState.bLeftDoorOpen : CurrentState.bRightDoorOpen;
	if (bCurrentFlag == bOpen)
	{
		return false;
	}

	bCurrentFlag = bOpen;
	OnDoorStateChanged.Broadcast(Side, bOpen);
	return true;
}

bool UVehicleConfiguratorSubsystem::ToggleDoor(EVehicleDoorSide Side)
{
	return SetDoorOpen(Side, !IsDoorOpen(Side));
}

bool UVehicleConfiguratorSubsystem::SetLightMode(EVehicleLightMode NewMode)
{
	if (CurrentState.LightMode == NewMode)
	{
		return false;
	}

	CurrentState.LightMode = NewMode;
	OnLightModeChanged.Broadcast(NewMode);
	return true;
}

bool UVehicleConfiguratorSubsystem::ToggleHeadlights()
{
	const EVehicleLightMode NextMode = (CurrentState.LightMode == EVehicleLightMode::Off || CurrentState.LightMode == EVehicleLightMode::DaytimeRunning)
		? EVehicleLightMode::LowBeam
		: EVehicleLightMode::Off;

	return SetLightMode(NextMode);
}

bool UVehicleConfiguratorSubsystem::SelectCameraPreset(EVehicleCameraPreset Preset)
{
	if (!ActiveCatalog)
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectCameraPreset failed: no active catalog."));
		return false;
	}

	FVehicleCameraPresetConfig PresetConfig;
	if (!ActiveCatalog->FindCameraPreset(Preset, PresetConfig))
	{
		UE_LOG(LogVehicleConfigurator, Warning, TEXT("SelectCameraPreset failed: preset %d not found in catalog."), static_cast<int32>(Preset));
		return false;
	}

	if (CurrentState.ActiveCameraPreset == Preset)
	{
		return false;
	}

	CurrentState.ActiveCameraPreset = Preset;
	OnCameraPresetChanged.Broadcast(Preset, PresetConfig);
	return true;
}

void UVehicleConfiguratorSubsystem::ResetConfiguration()
{
	CurrentState = ActiveCatalog ? ActiveCatalog->DefaultState : FVehicleConfiguratorState{};
	BroadcastFullState();
	OnStateReset.Broadcast(CurrentState);
}

bool UVehicleConfiguratorSubsystem::IsDoorOpen(EVehicleDoorSide Side) const
{
	return (Side == EVehicleDoorSide::Left) ? CurrentState.bLeftDoorOpen : CurrentState.bRightDoorOpen;
}

void UVehicleConfiguratorSubsystem::BroadcastFullState()
{
	if (ActiveCatalog)
	{
		FVehiclePaintOption PaintOption;
		if (ActiveCatalog->GetPaintOption(CurrentState.PaintIndex, PaintOption))
		{
			OnPaintChanged.Broadcast(CurrentState.PaintIndex, PaintOption);
		}

		FVehicleColorZoneOption CaliperOption;
		if (ActiveCatalog->GetCaliperOption(CurrentState.CaliperIndex, CaliperOption))
		{
			OnCaliperChanged.Broadcast(CurrentState.CaliperIndex, CaliperOption);
		}

		FVehicleColorZoneOption RimOption;
		if (ActiveCatalog->GetRimOption(CurrentState.RimIndex, RimOption))
		{
			OnRimChanged.Broadcast(CurrentState.RimIndex, RimOption);
		}

		FVehicleColorZoneOption InteriorOption;
		if (ActiveCatalog->GetInteriorOption(CurrentState.InteriorIndex, InteriorOption))
		{
			OnInteriorChanged.Broadcast(CurrentState.InteriorIndex, InteriorOption);
		}

		FVehicleCameraPresetConfig PresetConfig;
		if (ActiveCatalog->FindCameraPreset(CurrentState.ActiveCameraPreset, PresetConfig))
		{
			OnCameraPresetChanged.Broadcast(CurrentState.ActiveCameraPreset, PresetConfig);
		}
	}

	OnDoorStateChanged.Broadcast(EVehicleDoorSide::Left, CurrentState.bLeftDoorOpen);
	OnDoorStateChanged.Broadcast(EVehicleDoorSide::Right, CurrentState.bRightDoorOpen);
	OnLightModeChanged.Broadcast(CurrentState.LightMode);
}