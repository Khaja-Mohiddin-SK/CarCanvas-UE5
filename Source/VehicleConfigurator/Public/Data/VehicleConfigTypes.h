#pragma once

#include "CoreMinimal.h"
#include "UObject/SoftObjectPtr.h"
#include "VehicleConfigTypes.generated.h"

class UMaterialInterface;

UENUM(BlueprintType)
enum class EVehicleDoorSide : uint8
{
	Left  UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right")
};

UENUM(BlueprintType)
enum class EVehicleLightMode : uint8
{
	Off            UMETA(DisplayName = "Off"),
	DaytimeRunning UMETA(DisplayName = "Daytime Running"),
	LowBeam        UMETA(DisplayName = "Low Beam"),
	HighBeam       UMETA(DisplayName = "High Beam")
};

UENUM(BlueprintType)
enum class EVehicleCameraPreset : uint8
{
	HeroExterior      UMETA(DisplayName = "Hero Exterior"),
	FrontThreeQuarter UMETA(DisplayName = "Front Three-Quarter"),
	RearThreeQuarter  UMETA(DisplayName = "Rear Three-Quarter"),
	WheelCaliper      UMETA(DisplayName = "Wheel & Caliper"),
	InteriorCockpit   UMETA(DisplayName = "Interior Cockpit"),
	TopDown           UMETA(DisplayName = "Top Down")
};

USTRUCT(BlueprintType)
struct FVehiclePaintOption
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint")
	FName OptionId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint")
	FLinearColor SwatchColor = FLinearColor::White;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint")
	TSoftObjectPtr<UMaterialInterface> PaintMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint")
	bool bUseMaterialOverride = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint", meta = (EditCondition = "!bUseMaterialOverride"))
	FLinearColor BaseColorTint = FLinearColor::White;

	/** Negative value leaves the material's authored roughness untouched. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Paint", meta = (EditCondition = "!bUseMaterialOverride"))
	float RoughnessOverride = -1.0f;
};

USTRUCT(BlueprintType)
struct FVehicleColorZoneOption
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Zone")
	FName OptionId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Zone")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Zone")
	FLinearColor ZoneColor = FLinearColor::White;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Zone")
	TSoftObjectPtr<UMaterialInterface> MaterialOverride;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Zone")
	bool bUseMaterialOverride = false;
};

USTRUCT(BlueprintType)
struct FVehicleCameraPresetConfig
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	EVehicleCameraPreset Preset = EVehicleCameraPreset::HeroExterior;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FVector TargetOffset = FVector::ZeroVector;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	FRotator TargetRotation = FRotator(-15.0f, -35.0f, 0.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera", meta = (ClampMin = "50.0"))
	float TargetArmLength = 520.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera", meta = (ClampMin = "15.0", ClampMax = "110.0"))
	float TargetFOV = 45.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera", meta = (ClampMin = "0.5"))
	float BlendSpeed = 6.0f;
};

USTRUCT(BlueprintType)
struct FVehicleConfiguratorState
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	int32 PaintIndex = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	int32 CaliperIndex = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	int32 RimIndex = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	int32 InteriorIndex = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	bool bLeftDoorOpen = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	bool bRightDoorOpen = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	EVehicleLightMode LightMode = EVehicleLightMode::Off;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State")
	EVehicleCameraPreset ActiveCameraPreset = EVehicleCameraPreset::HeroExterior;
};