# Clemson CPSC 4190 Project One
By Dylan Kauffman

## Overview
Simulates particles bouncing in a box under gravity. Particles can be spawned, reset, and simulated using Forward Euler, Backward Euler, or Leapfrog solvers.

## Features
- Particle system with position, velocity, and acceleration
- Collision response with restitution and friction
- Multiple solvers and substepping for stability
- Camera controls and wireframe mode
- Shaders for particles and box rendering

## How to Build / Run on SoC Linux Machines
1. Navigate to root folder
2. Create and enter build directory
    mkdir build
    cd build
3. Generate build files with CMake
    cmake ..
4. Compile
    make
5. Run executable
    ./app
NOTE: GLM-related errors may occur during make. Re-running make usually resolves them.

# Third Party
This project uses CMake, GLFW, GLAD, and GLM
The camera.h/.cpp as well as shader.h/.cpp are adapted from the learnopengl.com textbook
