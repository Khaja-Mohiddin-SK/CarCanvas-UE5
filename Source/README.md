# C++ Architecture

Keeping app state, vehicle data, and UI updates separated in C++ instead of mixed together inside Blueprints makes it easy to add new vehicles, options, or UI screens without breaking existing features.

```mermaid
flowchart TD
    UI["UI (UMG Widget)"] <-->|"Actions & updates"| Sub["UVehicleConfiguratorSubsystem"]
    DA["UVehicleConfigDataAsset"] -->|"Vehicle catalog"| Sub
    Sub -->|"Events"| Actor["AVehicleShowcaseActor"]
    Sub -->|"Events"| Pawn["AVehicleOrbitPawn"]
```

## Core Modules

| Component | What It Does |
| :--- | :--- |
| [`UVehicleConfiguratorSubsystem`](VehicleConfigurator/Private/Subsystems/VehicleConfiguratorSubsystem.cpp) | Central state manager: tracks the active vehicle options, blocks invalid inputs, and notifies the vehicle and UI whenever anything changes. |
| [`UVehicleConfigDataAsset`](VehicleConfigurator/Public/Data/VehicleConfigDataAsset.h) | Vehicle catalog: stores paint materials, color presets, and camera angles as data so new cars or options can be added without changing code. |
| [`AVehicleShowcaseActor`](VehicleConfigurator/Private/Vehicle/VehicleShowcaseActor.cpp) | Vehicle controller: applies material changes and animates the doors, turning off per-frame updates (`Tick`) when idle to save CPU. |
| [`AVehicleOrbitPawn`](VehicleConfigurator/Private/Camera/VehicleOrbitPawn.cpp) | Camera controller: handles smooth 360° mouse rotation and camera angle transitions. |
| [`UVehicleConfiguratorWidgetBase`](VehicleConfigurator/Private/UI/VehicleConfiguratorWidgetBase.cpp) | UI bridge: connects on-screen buttons to C++ actions and keeps the UI in sync with the current selection. |

**Automated Tests:** [`VehicleConfiguratorTests.cpp`](VehicleConfigurator/Private/Tests/VehicleConfiguratorTests.cpp) (headless C++ test suite covering state switching, invalid-input guards, toggles, and full reset).
