# CarCanvas-UE5

**Real-Time Automotive Configurator · Unreal Engine 5.8 · C++20 · Windows**

<p align="center">
  <img src="docs/media/hero-light.png" alt="CarCanvas-UE5 Light Studio, Crimson Red with Bicolor Alloy wheels" width="100%">
</p>

<p align="center">
  <strong><a href="https://github.com/Khaja-Mohiddin-SK/CarCanvas-UE5/releases">Download Windows Build (GitHub Releases)</a></strong>
  &nbsp;<em>(No Unreal Engine required)</em>
</p>

---

## Key Features & Controls

- **Exterior Paint Finishes (4):** `Carbon Black`, `Mineral White`, `Sapphire Blue`, and `Crimson Red` with metallic clearcoat and studio reflections.
- **Wheel Finishes (3):** `Bicolor Alloy`, `Gunmetal`, and `Gloss Black` with real-time material switching.
- **Brake Calipers & Interior Themes:** Customizable brake caliper colors and leather seats (`Saddle Cognac`, `Obsidian Black`, `Crimson Leather`).
- **Interactive Doors & Headlights:** Independently animated left and right doors with detailed door frames, plus toggleable headlights.
- **360° Camera Controls:** Smooth click-and-drag 360° rotation around the vehicle.
- **Light & Dark Studio Modes:** Instant switching between a bright limestone studio (default) and a dark showroom studio.

<details>
<summary><strong>More Screenshots</strong> (Dark Studio, Open Door &amp; Wheel Finishes)</summary>

#### Studio Modes & Paint Finishes
| Carbon Black · Light Limestone Studio | Crimson Red · Dark Showroom Studio |
| :---: | :---: |
| <img src="docs/media/hero-black-light.png" alt="Carbon Black in light limestone studio"> | <img src="docs/media/hero-dark.png" alt="Crimson Red in dark showroom studio"> |

#### Proportions & Interactive Detail
| Sapphire Blue · Side Profile | Crimson Red · Open Door, Door Frame & Headlights |
| :---: | :---: |
| <img src="docs/media/side-sapphire-blue.png" alt="Sapphire Blue side profile"> | <img src="docs/media/door-interior-red.png" alt="Crimson Red with open door and headlights on"> |

#### Wheel Finishes
| Bicolor Alloy | Gunmetal | Gloss Black |
| :---: | :---: | :---: |
| <img src="docs/media/wheel-bicolor.png" alt="Bicolor Alloy wheel on Sapphire Blue"> | <img src="docs/media/wheel-gunmetal.png" alt="Gunmetal wheel finish on Sapphire Blue"> | <img src="docs/media/wheel-black.png" alt="Gloss Black wheel finish on Sapphire Blue"> |

</details>

---

## Engineering Highlights

- **C++20 Architecture & Automated Tests:** Built the core configurator logic in C++20 (`UGameInstanceSubsystem`, `UPrimaryDataAsset` catalogs, multicast delegates, and event-driven idle-zero `Tick` controllers) backed by a headless automated C++ test suite, replacing fragile Blueprint wiring with clean, testable code. See the [C++ Architecture Guide](Source/README.md) for the class diagram and source map.
- **Interactive Studio UI & Camera System:** Designed a clean UMG interface with Light & Dark studio modes, smooth click-and-drag 360° orbit controls (`Enhanced Input`), multiple camera views, and independently animated doors and headlights.
- **Custom Real-Time Shaders (HLSL) & Studio Craft:** Authored procedural GPU shaders for UHP tires, world-space 4-wheel finish masking (`Bicolor Alloy`, `Gunmetal`, `Gloss Black`), metallic clearcoat paint, Fresnel glass, seamless infinity-floor contact shadows, and modeled A-pillar door-jamb interiors.
- **Root-Cause Shadow Optimization:** Eliminated Unreal's real-time `[VSM] Non-Nanite Marking Job Queue overflow` warning at the source by trimming vehicle shadow casters from **157 → 5**, disabling redundant local headlight shadows, and tightening studio light bounds (**0 warnings**).
- **Production Packaging & High-DPI Delivery:** Stripped **137 unused legacy meshes** from the vehicle Blueprint (`157 → 20`), scoped asset cooking (`MapsToCook` / `DirectoriesToAlwaysCook`), isolated editor-only plugins (`"TargetAllowList": ["Editor"]`), and fixed Windows 125% scaling blur (`bAllowHighDPIInGameMode=True`, `r.ScreenPercentage=100`) to ship a sharp **507.33 MB** standalone Windows build.

---

## Performance

Measured at native **1920×1080** (DirectX 12 · Lumen + Virtual Shadow Maps) on an **NVIDIA RTX 4050 Laptop GPU (6 GB)**:

| Metric | Result |
| :--- | :--- |
| **Frame Rate** | **56 FPS** median *(14.4 ms GPU · 4.3 ms Game Thread)* |
| **Draw Calls** | **372** median |
| **Memory** | **3.5 GB VRAM** · **2.6 GB RAM** |
| **Standalone Build** | **507 MB** *(0 VSM shadow warnings)* |

---

## Quick Start

### Option A: Run Standalone on Windows (No Unreal Engine Required)
1. Download **`CarCanvas-UE5-Win64-Shipping.zip`** from [GitHub Releases](https://github.com/Khaja-Mohiddin-SK/CarCanvas-UE5/releases).
2. Extract the archive.
3. Double-click **`VehicleConfigurator.exe`**.

### Option B: Build from Source (Unreal Engine 5.8)
```bash
git lfs install
git clone https://github.com/Khaja-Mohiddin-SK/CarCanvas-UE5.git
cd CarCanvas-UE5
git lfs pull
```
Open `VehicleConfigurator.uproject` in **Unreal Engine 5.8** (Visual Studio 2022/2026 C++ toolchain required).

### Run Automated C++ Tests
Runs the headless C++ test suite against `UVehicleConfiguratorSubsystem` (paint/rim/caliper/interior switching, door & headlight toggles, invalid-input guards, and full reset) without opening the editor UI:
```powershell
& "C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\VehicleConfigurator.uproject" -ExecCmds="Automation RunTests VehicleConfigurator; Quit" -Unattended -NullRHI -NoSound -stdout
```

---

## Attribution

The base 3D vehicle body mesh and selected studio geometry are third-party assets used solely for non-commercial portfolio demonstration and remain subject to their original licenses.
