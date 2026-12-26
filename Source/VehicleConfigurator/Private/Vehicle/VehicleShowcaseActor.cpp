#include "Vehicle/VehicleShowcaseActor.h"
#include "Components/MeshComponent.h"
#include "Components/SceneComponent.h"
#include "Data/VehicleConfigDataAsset.h"
#include "Engine/GameInstance.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Subsystems/VehicleConfiguratorSubsystem.h"
#include "VehicleConfigurator.h"

AVehicleShowcaseActor::AVehicleShowcaseActor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	PaintMaterialSlotKeywords = { FName(TEXT("CarPaint")), FName(TEXT("BMW_Paint")), FName(TEXT("Paint")) };
	CaliperMaterialKeywords = { FName(TEXT("Calliper_Color")), FName(TEXT("Caliper")) };
	RimMaterialKeywords = { FName(TEXT("Rim2A")), FName(TEXT("Rim")) };
	InteriorMaterialKeywords = { FName(TEXT("InteriorColourZone")), FName(TEXT("InteriorTillingColourZone")) };
	HeadlightMaterialKeywords = { FName(TEXT("Headlight_Glow")), FName(TEXT("headlight")), FName(TEXT("highbeam")), FName(TEXT("runninglight")) };
}

void AVehicleShowcaseActor::BeginPlay()
{
	Super::BeginPlay();

	RefreshMaterialZoneCaches();
	BindToSubsystem();

	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		if (VehicleConfig)
		{
			Subsystem->InitializeCatalog(VehicleConfig, true);
		}
		else if (const UVehicleConfigDataAsset* ActiveCatalog = Subsystem->GetActiveCatalog())
		{
			const FVehicleConfiguratorState& State = Subsystem->GetCurrentState();
			FVehiclePaintOption PaintOption;
			if (ActiveCatalog->GetPaintOption(State.PaintIndex, PaintOption))
			{
				ApplyPaintOption(PaintOption);
			}
			FVehicleColorZoneOption ZoneOption;
			if (ActiveCatalog->GetCaliperOption(State.CaliperIndex, ZoneOption))
			{
				ApplyCaliperOption(ZoneOption);
			}
			if (ActiveCatalog->GetRimOption(State.RimIndex, ZoneOption))
			{
				ApplyRimOption(ZoneOption);
			}
			if (ActiveCatalog->GetInteriorOption(State.InteriorIndex, ZoneOption))
			{
				ApplyInteriorOption(ZoneOption);
			}
			HandleDoorStateChanged(EVehicleDoorSide::Left, State.bLeftDoorOpen);
			HandleDoorStateChanged(EVehicleDoorSide::Right, State.bRightDoorOpen);
			ApplyLightMode(State.LightMode);
		}
	}
}

void AVehicleShowcaseActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnbindFromSubsystem();
	Super::EndPlay(EndPlayReason);
}

void AVehicleShowcaseActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	constexpr float ConvergenceTolerance = 0.05f;
	bool bStillMoving = false;

	if (!FMath::IsNearlyEqual(CurrentLeftDoorAngle, TargetLeftDoorAngle, ConvergenceTolerance))
	{
		CurrentLeftDoorAngle = FMath::FInterpTo(CurrentLeftDoorAngle, TargetLeftDoorAngle, DeltaSeconds, DoorInterpSpeed);
		if (FMath::IsNearlyEqual(CurrentLeftDoorAngle, TargetLeftDoorAngle, ConvergenceTolerance))
		{
			CurrentLeftDoorAngle = TargetLeftDoorAngle;
		}
		else
		{
			bStillMoving = true;
		}

		if (USceneComponent* Pivot = LeftDoorPivot.Get())
		{
			FRotator UpdatedRotation = LeftDoorBaseRotation;
			UpdatedRotation.Yaw += CurrentLeftDoorAngle * LeftDoorOpenSign;
			Pivot->SetRelativeRotation(UpdatedRotation);
		}
		OnDoorAngleUpdated(EVehicleDoorSide::Left, CurrentLeftDoorAngle);
	}

	if (!FMath::IsNearlyEqual(CurrentRightDoorAngle, TargetRightDoorAngle, ConvergenceTolerance))
	{
		CurrentRightDoorAngle = FMath::FInterpTo(CurrentRightDoorAngle, TargetRightDoorAngle, DeltaSeconds, DoorInterpSpeed);
		if (FMath::IsNearlyEqual(CurrentRightDoorAngle, TargetRightDoorAngle, ConvergenceTolerance))
		{
			CurrentRightDoorAngle = TargetRightDoorAngle;
		}
		else
		{
			bStillMoving = true;
		}

		if (USceneComponent* Pivot = RightDoorPivot.Get())
		{
			FRotator UpdatedRotation = RightDoorBaseRotation;
			UpdatedRotation.Yaw += CurrentRightDoorAngle * RightDoorOpenSign;
			Pivot->SetRelativeRotation(UpdatedRotation);
		}
		OnDoorAngleUpdated(EVehicleDoorSide::Right, CurrentRightDoorAngle);
	}

	if (!bStillMoving)
	{
		SetActorTickEnabled(false);
	}
}

void AVehicleShowcaseActor::RegisterDoorPivots(USceneComponent* InLeftDoorPivot, USceneComponent* InRightDoorPivot)
{
	LeftDoorPivot = InLeftDoorPivot;
	RightDoorPivot = InRightDoorPivot;

	if (InLeftDoorPivot)
	{
		LeftDoorBaseRotation = InLeftDoorPivot->GetRelativeRotation();
	}
	if (InRightDoorPivot)
	{
		RightDoorBaseRotation = InRightDoorPivot->GetRelativeRotation();
	}
}

void AVehicleShowcaseActor::RegisterPaintMeshes(const TArray<UMeshComponent*>& InPaintMeshes)
{
	RegisteredPaintMeshes.Reset(InPaintMeshes.Num());
	for (UMeshComponent* Mesh : InPaintMeshes)
	{
		if (Mesh)
		{
			RegisteredPaintMeshes.Add(Mesh);
		}
	}
	RefreshMaterialZoneCaches();
}

void AVehicleShowcaseActor::RefreshMaterialZoneCaches()
{
	PaintSlots.Reset();
	CaliperSlots.Reset();
	RimSlots.Reset();
	InteriorSlots.Reset();
	HeadlightSlots.Reset();

	PaintDynamicMaterials.Reset();
	CaliperDynamicMaterials.Reset();
	RimDynamicMaterials.Reset();
	InteriorDynamicMaterials.Reset();
	HeadlightDynamicMaterials.Reset();

	TArray<UMeshComponent*> MeshComponents;
	GetComponents<UMeshComponent>(MeshComponents);

	auto RegisterDynamicSlot = [](UMeshComponent* Mesh, int32 SlotIndex, TArray<FMaterialSlotBinding>& OutSlots, TArray<TObjectPtr<UMaterialInstanceDynamic>>& OutMIDs)
	{
		OutSlots.Add({ Mesh, SlotIndex });
		if (UMaterialInstanceDynamic* MID = Mesh->CreateDynamicMaterialInstance(SlotIndex))
		{
			OutMIDs.Add(MID);
		}
	};

	for (UMeshComponent* Mesh : MeshComponents)
	{
		if (!Mesh)
		{
			continue;
		}

		const FName MeshName = Mesh->GetFName();
		const bool bIsExplicitPaintMesh = RegisteredPaintMeshes.Contains(Mesh) || PaintMeshComponentNames.Contains(MeshName);
		const int32 NumMaterials = Mesh->GetNumMaterials();
		const TArray<FName> SlotNames = Mesh->GetMaterialSlotNames();

		for (int32 SlotIndex = 0; SlotIndex < NumMaterials; ++SlotIndex)
		{
			const UMaterialInterface* Material = Mesh->GetMaterial(SlotIndex);
			const FString MaterialName = Material ? Material->GetName() : FString();
			const FString SlotName = SlotNames.IsValidIndex(SlotIndex) ? SlotNames[SlotIndex].ToString() : FString();
			const FString MatchKey = MaterialName + TEXT(" ") + SlotName;

			if (bIsExplicitPaintMesh || MatchesAnyKeyword(MatchKey, PaintMaterialSlotKeywords))
			{
				RegisterDynamicSlot(Mesh, SlotIndex, PaintSlots, PaintDynamicMaterials);
			}
			if (MatchesAnyKeyword(MatchKey, CaliperMaterialKeywords))
			{
				RegisterDynamicSlot(Mesh, SlotIndex, CaliperSlots, CaliperDynamicMaterials);
			}
			if (MatchesAnyKeyword(MatchKey, RimMaterialKeywords))
			{
				RegisterDynamicSlot(Mesh, SlotIndex, RimSlots, RimDynamicMaterials);
			}
			if (MatchesAnyKeyword(MatchKey, InteriorMaterialKeywords))
			{
				RegisterDynamicSlot(Mesh, SlotIndex, InteriorSlots, InteriorDynamicMaterials);
			}
			if (MatchesAnyKeyword(MatchKey, HeadlightMaterialKeywords))
			{
				RegisterDynamicSlot(Mesh, SlotIndex, HeadlightSlots, HeadlightDynamicMaterials);
			}
		}
	}

	UE_LOG(LogVehicleConfigurator, Verbose, TEXT("Cached material zones on '%s': Paint=%d Caliper=%d Rim=%d Interior=%d Headlight=%d"),
		*GetName(), PaintSlots.Num(), CaliperSlots.Num(), RimSlots.Num(), InteriorSlots.Num(), HeadlightSlots.Num());
}

void AVehicleShowcaseActor::ApplyPaintOption_Implementation(const FVehiclePaintOption& PaintOption)
{
	if (PaintOption.bUseMaterialOverride && !PaintOption.PaintMaterial.IsNull())
	{
		if (UMaterialInterface* LoadedMaterial = PaintOption.PaintMaterial.LoadSynchronous())
		{
			for (const FMaterialSlotBinding& Slot : PaintSlots)
			{
				if (UMeshComponent* Mesh = Slot.MeshComponent.Get())
				{
					Mesh->SetMaterial(Slot.MaterialIndex, LoadedMaterial);
				}
			}
			return;
		}
	}

	const UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get();
	const UVehicleConfigDataAsset* Catalog = Subsystem ? Subsystem->GetActiveCatalog() : VehicleConfig.Get();
	const FName ColorParam = Catalog ? Catalog->PaintColorParameterName : FName(TEXT("BaseColor"));
	const FName RoughnessParam = Catalog ? Catalog->PaintRoughnessParameterName : FName(TEXT("Roughness"));

	for (UMaterialInstanceDynamic* MID : PaintDynamicMaterials)
	{
		if (!MID)
		{
			continue;
		}
		MID->SetVectorParameterValue(ColorParam, PaintOption.BaseColorTint);
		if (PaintOption.RoughnessOverride >= 0.0f)
		{
			MID->SetScalarParameterValue(RoughnessParam, PaintOption.RoughnessOverride);
		}
	}
}

void AVehicleShowcaseActor::ApplyCaliperOption_Implementation(const FVehicleColorZoneOption& CaliperOption)
{
	const UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get();
	const UVehicleConfigDataAsset* Catalog = Subsystem ? Subsystem->GetActiveCatalog() : VehicleConfig.Get();
	const FName ColorParam = Catalog ? Catalog->CaliperColorParameterName : FName(TEXT("BaseColor"));
	ApplyColorZoneToSlots(CaliperOption, CaliperSlots, CaliperDynamicMaterials, ColorParam);
}

void AVehicleShowcaseActor::ApplyRimOption_Implementation(const FVehicleColorZoneOption& RimOption)
{
	const UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get();
	const UVehicleConfigDataAsset* Catalog = Subsystem ? Subsystem->GetActiveCatalog() : VehicleConfig.Get();
	const FName ColorParam = Catalog ? Catalog->RimColorParameterName : FName(TEXT("BaseColor"));
	ApplyColorZoneToSlots(RimOption, RimSlots, RimDynamicMaterials, ColorParam);
}

void AVehicleShowcaseActor::ApplyInteriorOption_Implementation(const FVehicleColorZoneOption& InteriorOption)
{
	const UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get();
	const UVehicleConfigDataAsset* Catalog = Subsystem ? Subsystem->GetActiveCatalog() : VehicleConfig.Get();
	const FName ColorParam = Catalog ? Catalog->InteriorColorParameterName : FName(TEXT("BaseColor"));
	ApplyColorZoneToSlots(InteriorOption, InteriorSlots, InteriorDynamicMaterials, ColorParam);
}

void AVehicleShowcaseActor::ApplyLightMode_Implementation(EVehicleLightMode NewMode)
{
	const UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get();
	const UVehicleConfigDataAsset* Catalog = Subsystem ? Subsystem->GetActiveCatalog() : VehicleConfig.Get();
	const FName EmissiveParam = Catalog ? Catalog->LightEmissiveParameterName : FName(TEXT("EmissiveIntensity"));
	const float TargetIntensity = GetEmissiveForLightMode(NewMode);

	for (UMaterialInstanceDynamic* MID : HeadlightDynamicMaterials)
	{
		if (MID)
		{
			MID->SetScalarParameterValue(EmissiveParam, TargetIntensity);
		}
	}
}

void AVehicleShowcaseActor::OnDoorAngleUpdated_Implementation(EVehicleDoorSide Side, float CurrentAngleDegrees)
{
}

void AVehicleShowcaseActor::HandlePaintChanged(int32 PaintIndex, const FVehiclePaintOption& PaintOption)
{
	ApplyPaintOption(PaintOption);
}

void AVehicleShowcaseActor::HandleCaliperChanged(int32 CaliperIndex, const FVehicleColorZoneOption& CaliperOption)
{
	ApplyCaliperOption(CaliperOption);
}

void AVehicleShowcaseActor::HandleRimChanged(int32 RimIndex, const FVehicleColorZoneOption& RimOption)
{
	ApplyRimOption(RimOption);
}

void AVehicleShowcaseActor::HandleInteriorChanged(int32 InteriorIndex, const FVehicleColorZoneOption& InteriorOption)
{
	ApplyInteriorOption(InteriorOption);
}

void AVehicleShowcaseActor::HandleDoorStateChanged(EVehicleDoorSide Side, bool bIsOpen)
{
	const float DesiredAngle = bIsOpen ? DoorOpenAngle : 0.0f;
	if (Side == EVehicleDoorSide::Left)
	{
		TargetLeftDoorAngle = DesiredAngle;
	}
	else
	{
		TargetRightDoorAngle = DesiredAngle;
	}
	SetActorTickEnabled(true);
}

void AVehicleShowcaseActor::HandleLightModeChanged(EVehicleLightMode NewMode)
{
	ApplyLightMode(NewMode);
}

void AVehicleShowcaseActor::BindToSubsystem()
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
	Subsystem->OnPaintChanged.AddUniqueDynamic(this, &AVehicleShowcaseActor::HandlePaintChanged);
	Subsystem->OnCaliperChanged.AddUniqueDynamic(this, &AVehicleShowcaseActor::HandleCaliperChanged);
	Subsystem->OnRimChanged.AddUniqueDynamic(this, &AVehicleShowcaseActor::HandleRimChanged);
	Subsystem->OnInteriorChanged.AddUniqueDynamic(this, &AVehicleShowcaseActor::HandleInteriorChanged);
	Subsystem->OnDoorStateChanged.AddUniqueDynamic(this, &AVehicleShowcaseActor::HandleDoorStateChanged);
	Subsystem->OnLightModeChanged.AddUniqueDynamic(this, &AVehicleShowcaseActor::HandleLightModeChanged);
}

void AVehicleShowcaseActor::UnbindFromSubsystem()
{
	if (UVehicleConfiguratorSubsystem* Subsystem = CachedSubsystem.Get())
	{
		Subsystem->OnPaintChanged.RemoveDynamic(this, &AVehicleShowcaseActor::HandlePaintChanged);
		Subsystem->OnCaliperChanged.RemoveDynamic(this, &AVehicleShowcaseActor::HandleCaliperChanged);
		Subsystem->OnRimChanged.RemoveDynamic(this, &AVehicleShowcaseActor::HandleRimChanged);
		Subsystem->OnInteriorChanged.RemoveDynamic(this, &AVehicleShowcaseActor::HandleInteriorChanged);
		Subsystem->OnDoorStateChanged.RemoveDynamic(this, &AVehicleShowcaseActor::HandleDoorStateChanged);
		Subsystem->OnLightModeChanged.RemoveDynamic(this, &AVehicleShowcaseActor::HandleLightModeChanged);
	}
	CachedSubsystem.Reset();
}

void AVehicleShowcaseActor::ApplyColorZoneToSlots(
	const FVehicleColorZoneOption& Option,
	const TArray<FMaterialSlotBinding>& Slots,
	const TArray<TObjectPtr<UMaterialInstanceDynamic>>& DynamicMaterials,
	const FName& ColorParameterName)
{
	if (Option.bUseMaterialOverride && !Option.MaterialOverride.IsNull())
	{
		if (UMaterialInterface* LoadedMaterial = Option.MaterialOverride.LoadSynchronous())
		{
			for (const FMaterialSlotBinding& Slot : Slots)
			{
				if (UMeshComponent* Mesh = Slot.MeshComponent.Get())
				{
					Mesh->SetMaterial(Slot.MaterialIndex, LoadedMaterial);
				}
			}
			return;
		}
	}

	for (UMaterialInstanceDynamic* MID : DynamicMaterials)
	{
		if (MID)
		{
			MID->SetVectorParameterValue(ColorParameterName, Option.ZoneColor);
		}
	}
}

bool AVehicleShowcaseActor::MatchesAnyKeyword(const FString& Candidate, const TArray<FName>& Keywords) const
{
	for (const FName& Keyword : Keywords)
	{
		if (!Keyword.IsNone() && Candidate.Contains(Keyword.ToString(), ESearchCase::IgnoreCase))
		{
			return true;
		}
	}
	return false;
}

float AVehicleShowcaseActor::GetEmissiveForLightMode(EVehicleLightMode Mode) const
{
	switch (Mode)
	{
	case EVehicleLightMode::DaytimeRunning:
		return DaytimeRunningIntensity;
	case EVehicleLightMode::LowBeam:
		return LowBeamIntensity;
	case EVehicleLightMode::HighBeam:
		return HighBeamIntensity;
	case EVehicleLightMode::Off:
	default:
		return 0.0f;
	}
}