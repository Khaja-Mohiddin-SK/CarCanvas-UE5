#include "Camera/VehicleOrbitPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Subsystems/VehicleConfiguratorSubsystem.h"

AVehicleOrbitPawn::AVehicleOrbitPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	OrbitPivot = CreateDefaultSubobject<USceneComponent>(TEXT("OrbitPivot"));
	SetRootComponent(OrbitPivot);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(OrbitPivot);
	SpringArm->TargetArmLength = TargetArmLength;
	SpringArm->SetRelativeRotation(TargetRotation);
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = false;
	SpringArm->bEnableCameraRotationLag = false;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	CameraComponent->FieldOfView = TargetFOV;
}

void AVehicleOrbitPawn::BeginPlay()
{
	Super::BeginPlay();

	TargetPivotOffset = OrbitPivot->GetRelativeLocation();
	TargetRotation = SpringArm->GetRelativeRotation();
	TargetArmLength = SpringArm->TargetArmLength;
	TargetFOV = CameraComponent->FieldOfView;
	ActiveBlendSpeed = InterpSpeed;

	RegisterInputMappingContext();
	BindToSubsystem();
}

void AVehicleOrbitPawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnbindFromSubsystem();
	Super::EndPlay(EndPlayReason);
}

void AVehicleOrbitPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	RegisterInputMappingContext();

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInput)
	{
		return;
	}

	if (OrbitDragAction)
	{
		EnhancedInput->BindAction(OrbitDragAction, ETriggerEvent::Started, this, &AVehicleOrbitPawn::HandleOrbitDragStarted);
		EnhancedInput->BindAction(OrbitDragAction, ETriggerEvent::Completed, this, &AVehicleOrbitPawn::HandleOrbitDragEnded);
		EnhancedInput->BindAction(OrbitDragAction, ETriggerEvent::Canceled, this, &AVehicleOrbitPawn::HandleOrbitDragEnded);
	}
	if (OrbitLookAction)
	{
		EnhancedInput->BindAction(OrbitLookAction, ETriggerEvent::Triggered, this, &AVehicleOrbitPawn::HandleOrbitLook);
	}
	if (ZoomAction)
	{
		EnhancedInput->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &AVehicleOrbitPawn::HandleZoom);
	}
	if (ResetViewAction)
	{
		EnhancedInput->BindAction(ResetViewAction, ETriggerEvent::Started, this, &AVehicleOrbitPawn::HandleResetView);
	}
	if (ToggleHeadlightsAction)
	{
		EnhancedInput->BindAction(ToggleHeadlightsAction, ETriggerEvent::Started, this, &AVehicleOrbitPawn::HandleToggleHeadlights);
	}
	if (ToggleLeftDoorAction)
	{
		EnhancedInput->BindAction(ToggleLeftDoorAction, ETriggerEvent::Started, this, &AVehicleOrbitPawn::HandleToggleLeftDoor);
	}
	if (ToggleRightDoorAction)
	{
		EnhancedInput->BindAction(ToggleRightDoorAction, ETriggerEvent::Started, this, &AVehicleOrbitPawn::HandleToggleRightDoor);
	}
}

void AVehicleOrbitPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	constexpr float LocTol = 0.1f;
	constexpr float RotTol = 0.05f;
	constexpr float FloatTol = 0.1f;

	const FVector CurrentLoc = OrbitPivot->GetRelativeLocation();
	const FRotator CurrentRot = SpringArm->GetRelativeRotation();
	const float CurrentArm = SpringArm->TargetArmLength;
	const float CurrentFOV = CameraComponent->FieldOfView;

	const FVector NextLoc = FMath::VInterpTo(CurrentLoc, TargetPivotOffset, DeltaSeconds, ActiveBlendSpeed);
	const FRotator NextRot = FMath::RInterpTo(CurrentRot, TargetRotation, DeltaSeconds, ActiveBlendSpeed);
	const float NextArm = FMath::FInterpTo(CurrentArm, TargetArmLength, DeltaSeconds, ActiveBlendSpeed);
	const float NextFOV = FMath::FInterpTo(CurrentFOV, TargetFOV, DeltaSeconds, ActiveBlendSpeed);

	OrbitPivot->SetRelativeLocation(NextLoc);
	SpringArm->SetRelativeRotation(NextRot);
	SpringArm->TargetArmLength = NextArm;
	CameraComponent->SetFieldOfView(NextFOV);

	const bool bConverged =
		NextLoc.Equals(TargetPivotOffset, LocTol) &&
		NextRot.Equals(TargetRotation, RotTol) &&
		FMath::IsNearlyEqual(NextArm, TargetArmLength, FloatTol) &&
		FMath::IsNearlyEqual(NextFOV, TargetFOV, FloatTol);

	if (bConverged)
	{
		OrbitPivot->SetRelativeLocation(TargetPivotOffset);
		SpringArm->SetRelativeRotation(TargetRotation);
		SpringArm->TargetArmLength = TargetArmLength;
		CameraComponent->SetFieldOfView(TargetFOV);
		SetActorTickEnabled(false);
	}
}

void AVehicleOrbitPawn::AddOrbitInput(FVector2D Delta)
{
	if (Delta.IsNearlyZero())
	{
		return;
	}

	TargetRotation.Yaw += Delta.X * OrbitSensitivity;
	TargetRotation.Pitch = FMath::Clamp(TargetRotation.Pitch + Delta.Y * OrbitSensitivity, MinPitch, MaxPitch);
	ActiveBlendSpeed = InterpSpeed;
	SetActorTickEnabled(true);
}

void AVehicleOrbitPawn::AddZoomInput(float Delta)
{
	if (FMath::IsNearlyZero(Delta))
	{
		return;
	}

	TargetArmLength = FMath::Clamp(TargetArmLength - Delta * ZoomStep, MinArmLength, MaxArmLength);
	ActiveBlendSpeed = InterpSpeed;
	SetActorTickEnabled(true);
}

void AVehicleOrbitPawn::RegisterInputMappingContext()
{
	if (!DefaultMappingContext)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AVehicleOrbitPawn::HandleOrbitDragStarted(const FInputActionValue& Value)
{
	bIsOrbitDragging = true;
}

void AVehicleOrbitPawn::HandleOrbitDragEnded(const FInputActionValue& Value)
{
	bIsOrbitDragging = false;
}

void AVehicleOrbitPawn::HandleOrbitLook(const FInputActionValue& Value)
{
	if (!bIsOrbitDragging)
	{
		return;
	}
	AddOrbitInput(Value.Get<FVector2D>());
}

void AVehicleOrbitPawn::HandleZoom(const FInputActionValue& Value)
{
	AddZoomInput(Value.Get<float>());
}

void AVehicleOrbitPawn::HandleResetView(const FInputActionValue& Value)
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		if (!Subsystem->SelectCameraPreset(EVehicleCameraPreset::HeroExterior))
		{
			TargetPivotOffset = FVector::ZeroVector;
			TargetRotation = FRotator(-15.0f, -35.0f, 0.0f);
			TargetArmLength = FMath::Clamp(520.0f, MinArmLength, MaxArmLength);
			TargetFOV = 45.0f;
			ActiveBlendSpeed = InterpSpeed;
			SetActorTickEnabled(true);
		}
	}
}

void AVehicleOrbitPawn::HandleToggleHeadlights(const FInputActionValue& Value)
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		Subsystem->ToggleHeadlights();
	}
}

void AVehicleOrbitPawn::HandleToggleLeftDoor(const FInputActionValue& Value)
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		Subsystem->ToggleDoor(EVehicleDoorSide::Left);
	}
}

void AVehicleOrbitPawn::HandleToggleRightDoor(const FInputActionValue& Value)
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		Subsystem->ToggleDoor(EVehicleDoorSide::Right);
	}
}

void AVehicleOrbitPawn::HandleCameraPresetChanged(EVehicleCameraPreset Preset, const FVehicleCameraPresetConfig& PresetConfig)
{
	TargetPivotOffset = PresetConfig.TargetOffset;
	TargetRotation = PresetConfig.TargetRotation;
	TargetRotation.Pitch = FMath::Clamp(TargetRotation.Pitch, MinPitch, MaxPitch);
	TargetArmLength = FMath::Clamp(PresetConfig.TargetArmLength, MinArmLength, MaxArmLength);
	TargetFOV = PresetConfig.TargetFOV;
	ActiveBlendSpeed = FMath::Max(PresetConfig.BlendSpeed, 0.5f);
	SetActorTickEnabled(true);
}

void AVehicleOrbitPawn::BindToSubsystem()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (!GameInstance)
	{
		return;
	}
	UVehicleConfiguratorSubsystem* Subsystem = GameInstance->GetSubsystem<UVehicleConfiguratorSubsystem>();
	if (!Subsystem)
	{
		return;
	}

	CachedSubsystem = Subsystem;
	Subsystem->OnCameraPresetChanged.AddUniqueDynamic(this, &AVehicleOrbitPawn::HandleCameraPresetChanged);
}

void AVehicleOrbitPawn::UnbindFromSubsystem()
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		Subsystem->OnCameraPresetChanged.RemoveDynamic(this, &AVehicleOrbitPawn::HandleCameraPresetChanged);
	}
	CachedSubsystem.Reset();
}