# 3D Bedroom Visualization (OpenGL GLUT)

A 3D computer graphics project built with C++ and OpenGL (GLUT/FreeGLUT) featuring a furnished bedroom scene (bed, nightstand, lamp, and rug) with multi-source lighting and interactive camera projections.

## Key Features
* **3D Modeling & Lighting:** Constructed using basic 3D primitives with material properties (`ambient`, `diffuse`, `specular`, and `emission` for the lamp).
* **Interactive Camera Projections (Keys `0` - `9`):**
  * `0`: Default Perspective View
  * `1`: Plan View (Top)
  * `2`: Front View
  * `3`: Side View
  * `4`: Isometric Projection
  * `5`: Dimetric Projection
  * `6`: Trimetric Projection
  * `7`: 1-Point Perspective
  * `8`: 2-Point Perspective
  * `9`: 3-Point Perspective

## How to Run
1. Ensure you have **Dev-C++** configured with **FreeGLUT / OpenGL** libraries.
2. Download `3d_bedroom_projection.cpp`.
3. Open the file in Dev-C++ (or include it in a configured OpenGL project).
4. Press **F11** (*Compile & Run*) to launch the application, then press keys `0`–`9` to switch camera views.

