#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Data/VehicleConfigTypes.h"
#include "VehicleConfigDataAsset.generated.h"

UCLASS(BlueprintType)
class VEHICLECONFIGURATOR_API UVehicleConfigDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle")
	FText VehicleDisplayName = FText::FromString(TEXT("GT Coupe Performance"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vehicle")
	FText ModelCode = FText::FromString(TEXT("GT-01"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Options")
	TArray<FVehiclePaintOption> PaintOptions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Options")
	TArray<FVehicleColorZoneOption> CaliperOptions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Options")
	TArray<FVehicleColorZoneOption> RimOptions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Options")
	TArray<FVehicleColorZoneOption> InteriorOptions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	TArray<FVehicleCameraPresetConfig> CameraPresets;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Material Parameters")
	FName PaintColorParameterName = FName(TEXT("BaseColor"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Material Parameters")
	FName PaintRoughnessParameterName = FName(TEXT("Roughness"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Material Parameters")
	FName CaliperColorParameterName = FName(TEXT("BaseColor"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Material Parameters")
	FName RimColorParameterName = FName(TEXT("BaseColor"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Material Parameters")
	FName InteriorColorParameterName = FName(TEXT("BaseColor"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Material Parameters")
	FName LightEmissiveParameterName = FName(TEXT("EmissiveIntensity"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	FVehicleConfiguratorState DefaultState;

	UFUNCTION(BlueprintPure, Category = "Vehicle Config")
	bool GetPaintOption(int32 Index, FVehiclePaintOption& OutOption) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle Config")
	bool GetCaliperOption(int32 Index, FVehicleColorZoneOption& OutOption) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle Config")
	bool GetRimOption(int32 Index, FVehicleColorZoneOption& OutOption) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle Config")
	bool GetInteriorOption(int32 Index, FVehicleColorZoneOption& OutOption) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle Config")
	bool FindCameraPreset(EVehicleCameraPreset Preset, FVehicleCameraPresetConfig& OutConfig) const;

	UFUNCTION(BlueprintPure, Category = "Vehicle Config")
	int32 FindPaintIndexById(FName OptionId) const;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
};