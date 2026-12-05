## Clemson CPSC 4190 Project 2
By Dylan Kauffman

## Description
A real-time Smoothed Particle Hydrodynamics (SPH) fluid simulation.

## Building
mkdir build
cd build
cmake ..
make (may need to rerun this a few times on linux sorry)
./app

## Controls
UP/Back Arrow - Move Forward/Backward
Left/Right Arrow - Move Left/Right
Space - Move Up
Left Ctrl - Move down
Mouse - Rotate Camera

## Simulation
E - Emit 100 Particles
R - Reset Particles
Esc - Exit

g/G - Decrease/Increase Gravity
v/V - Decrease/Increase Viscosity
p/P - Decrease/Increase Pressure
d/D - Decrease/Increase Rest Density
b/B - Decrease/Increase Pressure Exponent
s/S - Decrease/Increase Max Velocity
a/A - Decrease/Increase Max Acceleration

## What I learned
I worked to implement my own rendering engine for this physics problem, my
main goal with this engine was to improve upon my abstraction and
organization, although it got a bit sloppy near the end. I got to learn
the basic of SPH which was cool. Also I experimented with using billboards for particles
and using fragment discard, I think it made it look much better.

## References

Smooth Particle Hydrodynamics - Tessendorf
https://jtessen.people.clemson.edu/cpsc6190/html/lectures/sph/sph_slides.pdf

Smooth Particle Hydrodynamics - Nasreldeen, Fan, Liu
https://personal.ems.psu.edu/~fkd/courses/EGEE520/2017Deliverables/SPH_2017.pdf

Weakly Compressible SPH for free surface flow - Becker, Teschner
https://cg.informatik.uni-freiburg.de/publications/2007_SCA_SPH.pdf

Billboard reference - ogldev.org
https://ogldev.org/www/tutorial27/tutorial27.html
