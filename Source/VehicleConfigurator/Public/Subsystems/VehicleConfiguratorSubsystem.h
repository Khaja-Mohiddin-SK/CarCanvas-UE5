#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Data/VehicleConfigTypes.h"
#include "VehicleConfiguratorSubsystem.generated.h"

class UVehicleConfigDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleCatalogInitialized, UVehicleConfigDataAsset*, Catalog, const FVehicleConfiguratorState&, InitialState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehiclePaintChanged, int32, PaintIndex, const FVehiclePaintOption&, PaintOption);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleCaliperChanged, int32, CaliperIndex, const FVehicleColorZoneOption&, CaliperOption);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleRimChanged, int32, RimIndex, const FVehicleColorZoneOption&, RimOption);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleInteriorChanged, int32, InteriorIndex, const FVehicleColorZoneOption&, InteriorOption);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleDoorStateChanged, EVehicleDoorSide, Side, bool, bIsOpen);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleLightModeChanged, EVehicleLightMode, NewMode);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVehicleCameraPresetChanged, EVehicleCameraPreset, Preset, const FVehicleCameraPresetConfig&, PresetConfig);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVehicleStateReset, const FVehicleConfiguratorState&, NewState);

UCLASS()
class VEHICLECONFIGURATOR_API UVehicleConfiguratorSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleCatalogInitialized OnCatalogInitialized;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehiclePaintChanged OnPaintChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleCaliperChanged OnCaliperChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleRimChanged OnRimChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleInteriorChanged OnInteriorChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleDoorStateChanged OnDoorStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleLightModeChanged OnLightModeChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleCameraPresetChanged OnCameraPresetChanged;

	UPROPERTY(BlueprintAssignable, Category = "Vehicle Configurator|Events")
	FOnVehicleStateReset OnStateReset;

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool InitializeCatalog(UVehicleConfigDataAsset* InCatalog, bool bBroadcastCurrentState = true);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SelectPaint(int32 PaintIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SelectPaintById(FName OptionId);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SelectCaliper(int32 CaliperIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SelectRim(int32 RimIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SelectInterior(int32 InteriorIndex);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SetDoorOpen(EVehicleDoorSide Side, bool bOpen);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool ToggleDoor(EVehicleDoorSide Side);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SetLightMode(EVehicleLightMode NewMode);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool ToggleHeadlights();

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	bool SelectCameraPreset(EVehicleCameraPreset Preset);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Configurator")
	void ResetConfiguration();

	UFUNCTION(BlueprintPure, Category = "Vehicle Configurator")
	UVehicleConfigDataAsset* GetActiveCatalog() const { return ActiveCatalog; }

	UFUNCTION(BlueprintPure, Category = "Vehicle Configurator")
	const FVehicleConfiguratorState& GetCurrentState() const { return CurrentState; }

	UFUNCTION(BlueprintPure, Category = "Vehicle Configurator")
	bool IsDoorOpen(EVehicleDoorSide Side) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle Configurator")
	EVehicleLightMode GetLightMode() const { return CurrentState.LightMode; }

	UFUNCTION(BlueprintPure, Category = "Vehicle Configurator")
	EVehicleCameraPreset GetActiveCameraPreset() const { return CurrentState.ActiveCameraPreset; }

private:
	void BroadcastFullState();

	UPROPERTY(Transient)
	TObjectPtr<UVehicleConfigDataAsset> ActiveCatalog = nullptr;

	UPROPERTY(Transient)
	FVehicleConfiguratorState CurrentState;
};