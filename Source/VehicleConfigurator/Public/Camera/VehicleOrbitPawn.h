#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Data/VehicleConfigTypes.h"
#include "VehicleOrbitPawn.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USceneComponent;
class USpringArmComponent;
class UVehicleConfiguratorSubsystem;
struct FInputActionValue;

UCLASS(Blueprintable)
class VEHICLECONFIGURATOR_API AVehicleOrbitPawn : public APawn
{
	GENERATED_BODY()

public:
	AVehicleOrbitPawn();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USceneComponent> OrbitPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> OrbitDragAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> OrbitLookAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ZoomAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ResetViewAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ToggleHeadlightsAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ToggleLeftDoorAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> ToggleRightDoorAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float OrbitSensitivity = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float ZoomStep = 45.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float MinArmLength = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float MaxArmLength = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float MinPitch = -75.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float MaxPitch = -5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit Settings")
	float InterpSpeed = 8.0f;

	UFUNCTION(BlueprintCallable, Category = "Orbit Camera")
	void AddOrbitInput(FVector2D Delta);

	UFUNCTION(BlueprintCallable, Category = "Orbit Camera")
	void AddZoomInput(float Delta);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void RegisterInputMappingContext();
	void HandleOrbitDragStarted(const FInputActionValue& Value);
	void HandleOrbitDragEnded(const FInputActionValue& Value);
	void HandleOrbitLook(const FInputActionValue& Value);
	void HandleZoom(const FInputActionValue& Value);
	void HandleResetView(const FInputActionValue& Value);
	void HandleToggleHeadlights(const FInputActionValue& Value);
	void HandleToggleLeftDoor(const FInputActionValue& Value);
	void HandleToggleRightDoor(const FInputActionValue& Value);

	UFUNCTION()
	void HandleCameraPresetChanged(EVehicleCameraPreset Preset, const FVehicleCameraPresetConfig& PresetConfig);

	void BindToSubsystem();
	void UnbindFromSubsystem();

	TWeakObjectPtr<UVehicleConfiguratorSubsystem> CachedSubsystem;

	bool bIsOrbitDragging = false;
	FVector TargetPivotOffset = FVector::ZeroVector;
	FRotator TargetRotation = FRotator(-15.0f, -35.0f, 0.0f);
	float TargetArmLength = 520.0f;
	float TargetFOV = 45.0f;
	float ActiveBlendSpeed = 8.0f;
};