# CPSC 4190: Physical Modeling and Animation

Six C++/OpenGL simulation projects written for Clemson's CPSC 4190, Physical Modeling and Animation (Spring 2026).

Course projects, shared for reference. They aren't packaged to run on other machines, and I don't plan to support or maintain them.

## Overview

I wrote my own engine and supporting infrastructure for these projects instead of using the provided starter framework. The simulations run on a fixed-timestep loop and share the engine's rendering and input code.

I wrote these early in my CS coursework. Where a simulation is known to be inaccurate, the project's section below says so.

## Projects

| Project | What it simulates | Method |
|---|---|---|
| Particle Motion | TODO: forces and collisions | TODO: integrator |
| SPH Dynamics | Fluid as particles | TODO: kernel, pressure and viscosity model |
| Soft-Body Dynamics | Deformable bodies | TODO: spring-mass, FEM, or other |
| Rigid-Body Dynamics | Rigid bodies and their interactions | TODO: collision detection and response |
| Flocking | Emergent group motion | TODO: rules (separation, alignment, cohesion, other) |
| Rigid-Soft Body Coupling | Rigid and deformable bodies interacting (extra credit) | TODO: how the two are coupled |

### Known limitations

- TODO: one line per project on what is inaccurate or unfinished (for example "SPH is unstable at high particle counts")

## Screenshots

### Particle Motion

![Particle Motion](Screenshots/ParticleMotion.png)

### SPH Dynamics

![SPH Dynamics](Screenshots/SPHDynamics.png)

### Soft-Body Dynamics

![Soft-Body Dynamics](Screenshots/SoftBodyDynamics.png)

### Rigid-Body Dynamics

![Rigid-Body Dynamics](Screenshots/RigidBodyDynamics.png)

### Flocking

![Flocking](Screenshots/Flocking.png)

### Rigid-Soft Body Coupling

![Rigid-Soft Body Coupling](Screenshots/RigidAndSoftBodyDynamics.png)
