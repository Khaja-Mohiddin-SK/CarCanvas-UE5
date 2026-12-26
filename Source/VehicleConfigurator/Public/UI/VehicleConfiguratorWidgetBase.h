#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/VehicleConfigTypes.h"
#include "VehicleConfiguratorWidgetBase.generated.h"

class UVehicleConfigDataAsset;
class UVehicleConfiguratorSubsystem;

UCLASS(Abstract, Blueprintable)
class VEHICLECONFIGURATOR_API UVehicleConfiguratorWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSelectPaint(int32 PaintIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSelectCaliper(int32 CaliperIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSelectRim(int32 RimIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSelectInterior(int32 InteriorIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestToggleDoor(EVehicleDoorSide Side);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSetDoorOpen(EVehicleDoorSide Side, bool bOpen);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestToggleHeadlights();

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSetLightMode(EVehicleLightMode NewMode);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	bool RequestSelectCameraPreset(EVehicleCameraPreset Preset);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator|UI")
	void RequestResetConfiguration();

	UFUNCTION(BlueprintPure, Category = "Vehicle Configurator|UI")
	UVehicleConfiguratorSubsystem* GetConfiguratorSubsystem() const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnCatalogInitialized(UVehicleConfigDataAsset* Catalog, const FVehicleConfiguratorState& CurrentState);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnPaintChanged(int32 PaintIndex, const FVehiclePaintOption& PaintOption);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnCaliperChanged(int32 CaliperIndex, const FVehicleColorZoneOption& CaliperOption);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnRimChanged(int32 RimIndex, const FVehicleColorZoneOption& RimOption);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnInteriorChanged(int32 InteriorIndex, const FVehicleColorZoneOption& InteriorOption);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnDoorStateChanged(EVehicleDoorSide Side, bool bIsOpen);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnLightModeChanged(EVehicleLightMode NewMode);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnCameraPresetChanged(EVehicleCameraPreset Preset, const FVehicleCameraPresetConfig& PresetConfig);

	UFUNCTION(BlueprintImplementableEvent, Category = "Vehicle Configurator|Events")
	void BP_OnStateReset(const FVehicleConfiguratorState& NewState);

private:
	UFUNCTION()
	void HandleCatalogInitialized(UVehicleConfigDataAsset* Catalog, const FVehicleConfiguratorState& InitialState);

	UFUNCTION()
	void HandlePaintChanged(int32 PaintIndex, const FVehiclePaintOption& PaintOption);

	UFUNCTION()
	void HandleCaliperChanged(int32 CaliperIndex, const FVehicleColorZoneOption& CaliperOption);

	UFUNCTION()
	void HandleRimChanged(int32 RimIndex, const FVehicleColorZoneOption& RimOption);

	UFUNCTION()
	void HandleInteriorChanged(int32 InteriorIndex, const FVehicleColorZoneOption& InteriorOption);

	UFUNCTION()
	void HandleDoorStateChanged(EVehicleDoorSide Side, bool bIsOpen);

	UFUNCTION()
	void HandleLightModeChanged(EVehicleLightMode NewMode);

	UFUNCTION()
	void HandleCameraPresetChanged(EVehicleCameraPreset Preset, const FVehicleCameraPresetConfig& PresetConfig);

	UFUNCTION()
	void HandleStateReset(const FVehicleConfiguratorState& NewState);

	void PushCurrentState(UVehicleConfiguratorSubsystem* Subsystem);

	TWeakObjectPtr<UVehicleConfiguratorSubsystem> CachedSubsystem;
};