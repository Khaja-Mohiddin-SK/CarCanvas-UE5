#include "UI/VehicleConfiguratorWidgetBase.h"
#include "Data/VehicleConfigDataAsset.h"
#include "Engine/GameInstance.h"
#include "Subsystems/VehicleConfiguratorSubsystem.h"

void UVehicleConfiguratorWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	if (UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem())
	{
		CachedSubsystem = Subsystem;
		Subsystem->OnCatalogInitialized.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleCatalogInitialized);
		Subsystem->OnPaintChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandlePaintChanged);
		Subsystem->OnCaliperChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleCaliperChanged);
		Subsystem->OnRimChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleRimChanged);
		Subsystem->OnInteriorChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleInteriorChanged);
		Subsystem->OnDoorStateChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleDoorStateChanged);
		Subsystem->OnLightModeChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleLightModeChanged);
		Subsystem->OnCameraPresetChanged.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleCameraPresetChanged);
		Subsystem->OnStateReset.AddUniqueDynamic(this, &UVehicleConfiguratorWidgetBase::HandleStateReset);

		PushCurrentState(Subsystem);
	}
}

void UVehicleConfiguratorWidgetBase::NativeDestruct()
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		Subsystem->OnCatalogInitialized.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleCatalogInitialized);
		Subsystem->OnPaintChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandlePaintChanged);
		Subsystem->OnCaliperChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleCaliperChanged);
		Subsystem->OnRimChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleRimChanged);
		Subsystem->OnInteriorChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleInteriorChanged);
		Subsystem->OnDoorStateChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleDoorStateChanged);
		Subsystem->OnLightModeChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleLightModeChanged);
		Subsystem->OnCameraPresetChanged.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleCameraPresetChanged);
		Subsystem->OnStateReset.RemoveDynamic(this, &UVehicleConfiguratorWidgetBase::HandleStateReset);
	}
	CachedSubsystem.Reset();

	Super::NativeDestruct();
}

bool UVehicleConfiguratorWidgetBase::RequestSelectPaint(int32 PaintIndex)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SelectPaint(PaintIndex) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestSelectCaliper(int32 CaliperIndex)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SelectCaliper(CaliperIndex) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestSelectRim(int32 RimIndex)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SelectRim(RimIndex) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestSelectInterior(int32 InteriorIndex)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SelectInterior(InteriorIndex) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestToggleDoor(EVehicleDoorSide Side)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->ToggleDoor(Side) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestSetDoorOpen(EVehicleDoorSide Side, bool bOpen)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SetDoorOpen(Side, bOpen) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestToggleHeadlights()
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->ToggleHeadlights() : false;
}

bool UVehicleConfiguratorWidgetBase::RequestSetLightMode(EVehicleLightMode NewMode)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SetLightMode(NewMode) : false;
}

bool UVehicleConfiguratorWidgetBase::RequestSelectCameraPreset(EVehicleCameraPreset Preset)
{
	UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem();
	return Subsystem ? Subsystem->SelectCameraPreset(Preset) : false;
}

void UVehicleConfiguratorWidgetBase::RequestResetConfiguration()
{
	if (UVehicleConfiguratorSubsystem* Subsystem = GetConfiguratorSubsystem())
	{
		Subsystem->ResetConfiguration();
	}
}

UVehicleConfiguratorSubsystem* UVehicleConfiguratorWidgetBase::GetConfiguratorSubsystem() const
{
	if (UVehicleConfiguratorSubsystem* Cached = CachedSubsystem.Get())
	{
		return Cached;
	}
	UGameInstance* GameInstance = GetGameInstance();
	return GameInstance ? GameInstance->GetSubsystem<UVehicleConfiguratorSubsystem>() : nullptr;
}

void UVehicleConfiguratorWidgetBase::HandleCatalogInitialized(UVehicleConfigDataAsset* Catalog, const FVehicleConfiguratorState& InitialState)
{
	BP_OnCatalogInitialized(Catalog, InitialState);
}

void UVehicleConfiguratorWidgetBase::HandlePaintChanged(int32 PaintIndex, const FVehiclePaintOption& PaintOption)
{
	BP_OnPaintChanged(PaintIndex, PaintOption);
}

void UVehicleConfiguratorWidgetBase::HandleCaliperChanged(int32 CaliperIndex, const FVehicleColorZoneOption& CaliperOption)
{
	BP_OnCaliperChanged(CaliperIndex, CaliperOption);
}

void UVehicleConfiguratorWidgetBase::HandleRimChanged(int32 RimIndex, const FVehicleColorZoneOption& RimOption)
{
	BP_OnRimChanged(RimIndex, RimOption);
}

void UVehicleConfiguratorWidgetBase::HandleInteriorChanged(int32 InteriorIndex, const FVehicleColorZoneOption& InteriorOption)
{
	BP_OnInteriorChanged(InteriorIndex, InteriorOption);
}

void UVehicleConfiguratorWidgetBase::HandleDoorStateChanged(EVehicleDoorSide Side, bool bIsOpen)
{
	BP_OnDoorStateChanged(Side, bIsOpen);
}

void UVehicleConfiguratorWidgetBase::HandleLightModeChanged(EVehicleLightMode NewMode)
{
	BP_OnLightModeChanged(NewMode);
}

void UVehicleConfiguratorWidgetBase::HandleCameraPresetChanged(EVehicleCameraPreset Preset, const FVehicleCameraPresetConfig& PresetConfig)
{
	BP_OnCameraPresetChanged(Preset, PresetConfig);
}

void UVehicleConfiguratorWidgetBase::HandleStateReset(const FVehicleConfiguratorState& NewState)
{
	BP_OnStateReset(NewState);
}

void UVehicleConfiguratorWidgetBase::PushCurrentState(UVehicleConfiguratorSubsystem* Subsystem)
{
	UVehicleConfigDataAsset* Catalog = Subsystem->GetActiveCatalog();
	if (!Catalog)
	{
		return;
	}

	const FVehicleConfiguratorState& State = Subsystem->GetCurrentState();
	BP_OnCatalogInitialized(Catalog, State);

	FVehiclePaintOption PaintOption;
	if (Catalog->GetPaintOption(State.PaintIndex, PaintOption))
	{
		BP_OnPaintChanged(State.PaintIndex, PaintOption);
	}

	FVehicleColorZoneOption ZoneOption;
	if (Catalog->GetCaliperOption(State.CaliperIndex, ZoneOption))
	{
		BP_OnCaliperChanged(State.CaliperIndex, ZoneOption);
	}
	if (Catalog->GetRimOption(State.RimIndex, ZoneOption))
	{
		BP_OnRimChanged(State.RimIndex, ZoneOption);
	}
	if (Catalog->GetInteriorOption(State.InteriorIndex, ZoneOption))
	{
		BP_OnInteriorChanged(State.InteriorIndex, ZoneOption);
	}

	BP_OnDoorStateChanged(EVehicleDoorSide::Left, State.bLeftDoorOpen);
	BP_OnDoorStateChanged(EVehicleDoorSide::Right, State.bRightDoorOpen);
	BP_OnLightModeChanged(State.LightMode);

	FVehicleCameraPresetConfig PresetConfig;
	if (Catalog->FindCameraPreset(State.ActiveCameraPreset, PresetConfig))
	{
		BP_OnCameraPresetChanged(State.ActiveCameraPreset, PresetConfig);
	}
}