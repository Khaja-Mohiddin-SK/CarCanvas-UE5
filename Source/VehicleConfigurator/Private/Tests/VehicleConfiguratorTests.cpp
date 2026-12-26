#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "Data/VehicleConfigDataAsset.h"
#include "Engine/GameInstance.h"
#include "Subsystems/VehicleConfiguratorSubsystem.h"
#include "UObject/Package.h"


IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FVehicleConfiguratorSubsystemTest,
	"VehicleConfigurator.Subsystem.StateAndDelegates",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FVehicleConfiguratorSubsystemTest::RunTest(const FString& Parameters)
{
	UVehicleConfigDataAsset* Catalog = NewObject<UVehicleConfigDataAsset>(GetTransientPackage());
	TestNotNull(TEXT("Catalog created"), Catalog);

	FVehiclePaintOption RedPaint;
	RedPaint.OptionId = FName(TEXT("CrimsonRed"));
	RedPaint.DisplayName = FText::FromString(TEXT("Crimson Red"));
	Catalog->PaintOptions.Add(RedPaint);

	FVehiclePaintOption BluePaint;
	BluePaint.OptionId = FName(TEXT("MarinaBlue"));
	BluePaint.DisplayName = FText::FromString(TEXT("Marina Blue"));
	Catalog->PaintOptions.Add(BluePaint);

	Catalog->CaliperOptions.Add(FVehicleColorZoneOption{ FName(TEXT("Gold")), FText::FromString(TEXT("Gold")), FLinearColor::Yellow });
	Catalog->CaliperOptions.Add(FVehicleColorZoneOption{ FName(TEXT("Red")), FText::FromString(TEXT("Red")), FLinearColor::Red });

	Catalog->RimOptions.Add(FVehicleColorZoneOption{ FName(TEXT("Machined")), FText::FromString(TEXT("Machined")), FLinearColor::White });
	Catalog->RimOptions.Add(FVehicleColorZoneOption{ FName(TEXT("GlossBlack")), FText::FromString(TEXT("Gloss Black")), FLinearColor::Black });

	Catalog->InteriorOptions.Add(FVehicleColorZoneOption{ FName(TEXT("Black")), FText::FromString(TEXT("Black")), FLinearColor::Black });
	Catalog->InteriorOptions.Add(FVehicleColorZoneOption{ FName(TEXT("Cognac")), FText::FromString(TEXT("Cognac")), FLinearColor(0.6f, 0.3f, 0.1f) });

	FVehicleCameraPresetConfig HeroPreset;
	HeroPreset.Preset = EVehicleCameraPreset::HeroExterior;
	HeroPreset.TargetArmLength = 520.0f;
	Catalog->CameraPresets.Add(HeroPreset);

	FVehicleCameraPresetConfig WheelPreset;
	WheelPreset.Preset = EVehicleCameraPreset::WheelCaliper;
	WheelPreset.TargetArmLength = 260.0f;
	Catalog->CameraPresets.Add(WheelPreset);

	UGameInstance* TempGameInstance = NewObject<UGameInstance>(GetTransientPackage());
	TestNotNull(TEXT("TempGameInstance created"), TempGameInstance);

	UVehicleConfiguratorSubsystem* Subsystem = NewObject<UVehicleConfiguratorSubsystem>(TempGameInstance);
	TestNotNull(TEXT("Subsystem created"), Subsystem);

	TestFalse(TEXT("Null catalog rejected"), Subsystem->InitializeCatalog(nullptr));
	TestTrue(TEXT("Valid catalog initialized"), Subsystem->InitializeCatalog(Catalog, false));

	// Paint selection, lookup by ID, redundant guard, and bounds checks
	TestFalse(TEXT("Redundant paint index 0 returns false"), Subsystem->SelectPaint(0));
	TestTrue(TEXT("Select paint index 1 succeeds"), Subsystem->SelectPaint(1));
	TestEqual(TEXT("Current paint index updated"), Subsystem->GetCurrentState().PaintIndex, 1);
	TestFalse(TEXT("Out-of-bounds paint index rejected"), Subsystem->SelectPaint(99));
	TestTrue(TEXT("SelectPaintById switches back"), Subsystem->SelectPaintById(FName(TEXT("CrimsonRed"))));
	TestEqual(TEXT("Paint index reverted to 0"), Subsystem->GetCurrentState().PaintIndex, 0);
	TestFalse(TEXT("Unknown paint ID rejected"), Subsystem->SelectPaintById(FName(TEXT("DoesNotExist"))));

	// Caliper, rim, interior selection
	TestTrue(TEXT("Select caliper 1 succeeds"), Subsystem->SelectCaliper(1));
	TestFalse(TEXT("Invalid caliper index rejected"), Subsystem->SelectCaliper(-1));
	TestTrue(TEXT("Select rim 1 succeeds"), Subsystem->SelectRim(1));
	TestFalse(TEXT("Invalid rim index rejected"), Subsystem->SelectRim(5));
	TestTrue(TEXT("Select interior 1 succeeds"), Subsystem->SelectInterior(1));
	TestFalse(TEXT("Invalid interior index rejected"), Subsystem->SelectInterior(5));

	// Door states
	TestFalse(TEXT("Left door starts closed"), Subsystem->IsDoorOpen(EVehicleDoorSide::Left));
	TestTrue(TEXT("Toggle left door opens it"), Subsystem->ToggleDoor(EVehicleDoorSide::Left));
	TestTrue(TEXT("Left door is now open"), Subsystem->IsDoorOpen(EVehicleDoorSide::Left));
	TestFalse(TEXT("Setting already-open door returns false"), Subsystem->SetDoorOpen(EVehicleDoorSide::Left, true));
	TestTrue(TEXT("Open right door"), Subsystem->SetDoorOpen(EVehicleDoorSide::Right, true));

	// Light modes
	TestEqual(TEXT("Lights start off"), Subsystem->GetLightMode(), EVehicleLightMode::Off);
	TestTrue(TEXT("ToggleHeadlights turns on LowBeam"), Subsystem->ToggleHeadlights());
	TestEqual(TEXT("Light mode is LowBeam"), Subsystem->GetLightMode(), EVehicleLightMode::LowBeam);
	TestTrue(TEXT("SetLightMode to HighBeam"), Subsystem->SetLightMode(EVehicleLightMode::HighBeam));
	TestFalse(TEXT("Redundant HighBeam returns false"), Subsystem->SetLightMode(EVehicleLightMode::HighBeam));
	TestTrue(TEXT("ToggleHeadlights from HighBeam turns off"), Subsystem->ToggleHeadlights());
	TestEqual(TEXT("Light mode is Off"), Subsystem->GetLightMode(), EVehicleLightMode::Off);

	// Camera presets
	TestTrue(TEXT("Select WheelCaliper preset"), Subsystem->SelectCameraPreset(EVehicleCameraPreset::WheelCaliper));
	TestEqual(TEXT("Active preset updated"), Subsystem->GetActiveCameraPreset(), EVehicleCameraPreset::WheelCaliper);
	TestFalse(TEXT("Missing TopDown preset rejected"), Subsystem->SelectCameraPreset(EVehicleCameraPreset::TopDown));

	// Reset
	Subsystem->ResetConfiguration();
	const FVehicleConfiguratorState& ResetState = Subsystem->GetCurrentState();
	TestEqual(TEXT("Reset paint index"), ResetState.PaintIndex, 0);
	TestEqual(TEXT("Reset caliper index"), ResetState.CaliperIndex, 0);
	TestEqual(TEXT("Reset rim index"), ResetState.RimIndex, 0);
	TestEqual(TEXT("Reset interior index"), ResetState.InteriorIndex, 0);
	TestFalse(TEXT("Reset left door closed"), ResetState.bLeftDoorOpen);
	TestFalse(TEXT("Reset right door closed"), ResetState.bRightDoorOpen);
	TestEqual(TEXT("Reset lights off"), ResetState.LightMode, EVehicleLightMode::Off);
	TestEqual(TEXT("Reset camera preset"), ResetState.ActiveCameraPreset, EVehicleCameraPreset::HeroExterior);

	return true;
}

#endif