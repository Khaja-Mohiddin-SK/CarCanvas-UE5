#include "Data/VehicleConfigDataAsset.h"

bool UVehicleConfigDataAsset::GetPaintOption(int32 Index, FVehiclePaintOption& OutOption) const
{
	if (!PaintOptions.IsValidIndex(Index))
	{
		return false;
	}
	OutOption = PaintOptions[Index];
	return true;
}

bool UVehicleConfigDataAsset::GetCaliperOption(int32 Index, FVehicleColorZoneOption& OutOption) const
{
	if (!CaliperOptions.IsValidIndex(Index))
	{
		return false;
	}
	OutOption = CaliperOptions[Index];
	return true;
}

bool UVehicleConfigDataAsset::GetRimOption(int32 Index, FVehicleColorZoneOption& OutOption) const
{
	if (!RimOptions.IsValidIndex(Index))
	{
		return false;
	}
	OutOption = RimOptions[Index];
	return true;
}

bool UVehicleConfigDataAsset::GetInteriorOption(int32 Index, FVehicleColorZoneOption& OutOption) const
{
	if (!InteriorOptions.IsValidIndex(Index))
	{
		return false;
	}
	OutOption = InteriorOptions[Index];
	return true;
}

bool UVehicleConfigDataAsset::FindCameraPreset(EVehicleCameraPreset Preset, FVehicleCameraPresetConfig& OutConfig) const
{
	for (const FVehicleCameraPresetConfig& Config : CameraPresets)
	{
		if (Config.Preset == Preset)
		{
			OutConfig = Config;
			return true;
		}
	}
	return false;
}

int32 UVehicleConfigDataAsset::FindPaintIndexById(FName OptionId) const
{
	if (OptionId.IsNone())
	{
		return INDEX_NONE;
	}
	for (int32 Index = 0; Index < PaintOptions.Num(); ++Index)
	{
		if (PaintOptions[Index].OptionId == OptionId)
		{
			return Index;
		}
	}
	return INDEX_NONE;
}

FPrimaryAssetId UVehicleConfigDataAsset::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(FPrimaryAssetType(TEXT("VehicleConfig")), GetFName());
}