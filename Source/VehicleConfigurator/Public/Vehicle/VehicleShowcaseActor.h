#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Data/VehicleConfigTypes.h"
#include "VehicleShowcaseActor.generated.h"

class UMaterialInstanceDynamic;
class UMeshComponent;
class USceneComponent;
class UVehicleConfigDataAsset;
class UVehicleConfiguratorSubsystem;

UCLASS(Blueprintable)
class VEHICLECONFIGURATOR_API AVehicleShowcaseActor : public AActor
{
	GENERATED_BODY()

public:
	AVehicleShowcaseActor();

	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config")
	TObjectPtr<UVehicleConfigDataAsset> VehicleConfig = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Doors")
	float DoorOpenAngle = 62.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Doors")
	float DoorInterpSpeed = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Doors")
	float LeftDoorOpenSign = -1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Doors")
	float RightDoorOpenSign = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Materials")
	TArray<FName> PaintMeshComponentNames;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Materials")
	TArray<FName> PaintMaterialSlotKeywords;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Materials")
	TArray<FName> CaliperMaterialKeywords;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Materials")
	TArray<FName> RimMaterialKeywords;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Materials")
	TArray<FName> InteriorMaterialKeywords;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Materials")
	TArray<FName> HeadlightMaterialKeywords;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Lighting")
	float DaytimeRunningIntensity = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Lighting")
	float LowBeamIntensity = 12.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle Config|Lighting")
	float HighBeamIntensity = 28.0f;

	UFUNCTION(BlueprintCallable, Category = "Vehicle Config|Setup")
	void RegisterDoorPivots(USceneComponent* InLeftDoorPivot, USceneComponent* InRightDoorPivot);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Config|Setup")
	void RegisterPaintMeshes(const TArray<UMeshComponent*>& InPaintMeshes);

	UFUNCTION(BlueprintCallable, Category = "Vehicle Config|Setup")
	void RefreshMaterialZoneCaches();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Vehicle Config|Apply")
	void ApplyPaintOption(const FVehiclePaintOption& PaintOption);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Vehicle Config|Apply")
	void ApplyCaliperOption(const FVehicleColorZoneOption& CaliperOption);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Vehicle Config|Apply")
	void ApplyRimOption(const FVehicleColorZoneOption& RimOption);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Vehicle Config|Apply")
	void ApplyInteriorOption(const FVehicleColorZoneOption& InteriorOption);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Vehicle Config|Apply")
	void ApplyLightMode(EVehicleLightMode NewMode);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Vehicle Config|Apply")
	void OnDoorAngleUpdated(EVehicleDoorSide Side, float CurrentAngleDegrees);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	struct FMaterialSlotBinding
	{
		TWeakObjectPtr<UMeshComponent> MeshComponent;
		int32 MaterialIndex = INDEX_NONE;
	};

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

	void BindToSubsystem();
	void UnbindFromSubsystem();
	void ApplyColorZoneToSlots(
		const FVehicleColorZoneOption& Option,
		const TArray<FMaterialSlotBinding>& Slots,
		const TArray<TObjectPtr<UMaterialInstanceDynamic>>& DynamicMaterials,
		const FName& ColorParameterName);
	bool MatchesAnyKeyword(const FString& Candidate, const TArray<FName>& Keywords) const;
	float GetEmissiveForLightMode(EVehicleLightMode Mode) const;

	TWeakObjectPtr<UVehicleConfiguratorSubsystem> CachedSubsystem;

	TWeakObjectPtr<USceneComponent> LeftDoorPivot;
	TWeakObjectPtr<USceneComponent> RightDoorPivot;
	FRotator LeftDoorBaseRotation = FRotator::ZeroRotator;
	FRotator RightDoorBaseRotation = FRotator::ZeroRotator;

	float CurrentLeftDoorAngle = 0.0f;
	float TargetLeftDoorAngle = 0.0f;
	float CurrentRightDoorAngle = 0.0f;
	float TargetRightDoorAngle = 0.0f;

	TArray<TWeakObjectPtr<UMeshComponent>> RegisteredPaintMeshes;
	TArray<FMaterialSlotBinding> PaintSlots;
	TArray<FMaterialSlotBinding> CaliperSlots;
	TArray<FMaterialSlotBinding> RimSlots;
	TArray<FMaterialSlotBinding> InteriorSlots;
	TArray<FMaterialSlotBinding> HeadlightSlots;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> PaintDynamicMaterials;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> CaliperDynamicMaterials;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> RimDynamicMaterials;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> InteriorDynamicMaterials;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> HeadlightDynamicMaterials;
};