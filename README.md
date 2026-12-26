# Car Canvas

Car Canvas is an interactive vehicle customization project built in Unreal Engine 5.

The project demonstrates vehicle customization, Blueprint-based interaction, UI development, camera controls, lighting, and 3D asset integration.

## Features

- Real-time vehicle paint customization
- Animated left and right doors
- Headlight controls with emissive lighting
- Multiple vehicle inspection camera views
- UMG-based user interface
- Showroom environment and vehicle-focused lighting
- Blender-based vehicle asset preparation
- Mesh separation and pivot correction for interactive components

## Technologies

- Unreal Engine 5
- Blueprints
- UMG
- Blender
- Unreal Material System
- Git / Git LFS

## Project Overview

The project was created as an interactive automotive visualization application.

Vehicle components and assets were prepared in Blender and Unreal Engine, including mesh cleanup, separation, pivot adjustment, and material configuration.

Blueprints are used to control user interactions such as vehicle color changes, door animations, headlights, and camera switching.

The user interface was created using Unreal Motion Graphics (UMG).

## Controls / Interaction

The UI allows the user to:

- Change the vehicle paint
- Open and close the left door
- Open and close the right door
- Turn headlights on and off
- Switch between different vehicle camera views

## Screenshots

The screenshots below demonstrate the current Car Canvas project, including the showroom environment, interactive controls, vehicle customization, animated components, headlights, and multiple inspection views.

<table>
  <tr>
    <td align="center">
      <img src="screenshots/Front%20View.png" width="420"><br>
      <b>Front View</b>
    </td>
    <td align="center">
      <img src="screenshots/Front%20View%20-%20Interactions.png" width="420"><br>
      <b>Front View Interaction UI</b>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="screenshots/Right%20View%20-%20door%20open.png" width="420"><br>
      <b>Door Interaction</b>
    </td>
    <td align="center">
      <img src="screenshots/Headlights.png" width="420"><br>
      <b>Headlight</b>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="screenshots/Right%20View.png" width="420"><br>
      <b>Right View</b>
    </td>
    <td align="center">
      <img src="screenshots/Back%20View.png" width="420"><br>
      <b>Back View</b>
    </td>
  </tr>
</table>

<!-- Example:
![Vehicle Configurator](Screenshots/showroom.png)
-->

## Demo

A downloadable Windows demo will be available on itch.io.

**itch.io:** Coming soon

## Project Structure

```text
VehicleConfigurator/
├── Config/
├── Content/
├── VehicleConfigurator.uproject
├── .gitignore
├── .gitattributes
└── README.md

## Model Attribution

The [BMW M8 F92 Coupé Competition model](https://sketchfab.com/3d-models/bmw-m8-f92-coupe-competition-25d5b4f6d13e4217afa09bbf89f8d993) by kevin (ケビン) is licensed under Creative Commons Attribution, as listed on the model page. Car Canvas adapts the model with separate paint and interior meshes, door hinge pivots, a selected set of trim parts, and Unreal Engine materials.
