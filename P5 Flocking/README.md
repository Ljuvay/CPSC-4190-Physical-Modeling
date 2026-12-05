# Clemson CPSC 4190 Project 5
By Dylan Kauffman

# Description
A real-time particle flocking simulation with 1000+ particles using
flocking behavior with a bounding box. Uses the three flocking rules,
collision avoidance, velocity matching, and centering. 
Particles have a range and field of view alterable using controls.

# Building
mkdir build
cd build
cmake ..
make
./app

# Controls
UP/Back Arrow - Move Forward/Backward
Left/Right Arrow - Move Left/Right
Space - Move Up
Left Ctrl - Move down
Mouse - Rotate Camera
T - Reset Camera Rotation

# Simulation
z/Z -/+ Centering (Default 0.8)
x/X -/+ Avoidance (Default 0.3)
v/V -/+ Velocity Matching (Default 0.2)
e/E -/+ Range (Default 1.3)
q/Q -/+ Range Amplitude (Default 0.4)
n/N -/+ FOV Angle (Default 50.0)
m/M -/+ FOV Angle Amplitude (Default 20.0)
w/W -/+ Flock Size (Default 1000)
b/B -/+ Acceleration Budget (Default 5000.0)
c/C -/+ Coefficient of Restitution (Default 1.0)
s/S -/+ Coefficient of Stickiness (Default 0.0)
R - Reset Particles
P - Pause Simulation
Esc - Exit

# What I learned

For this project I learned how to simulate flocking behavior. I thought
this was cool as i've seen it used in games such as, "Powder Game", or
or "Minecraft" and just never realized it till now. This project is easily
one of the most visually satisfying ones done so far, and I think its really
neat. I had to make various changes to my renderer to allow for particle
rendering. I added a command to the resource manager to make an empty container
of particles and every frame all particles are written to the resource managers
particle holder, then placed on the gpu for rendering. I also got to test out
OMP for the first time and that made a huge performance difference. I also learned
not to run the program in debug mode and that made a huge performance boost (wish I
learned that earlier in the semester). Overall very cool!

# Resources Used

https://jtessen.people.clemson.edu/cpsc6190/html/lectures.html
