# Clemson CPSC 4190 Project 4
By Dylan Kauffman

# Description
A real-time rigid body dynamics simulation with a loaded mesh
bouncing around within a bounding box. THe simulation applies
linear and angular velocity to the mesh from the start, with
collision handling interaction with the bounding box walls.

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
C - Reset Camera Rotation

# Simulation
s/S - decrease/increase coefficient of stickness
c/C - decrease/increase coefficient of restitution
R - Reset Mesh
P - Pause Simulation Updates

# What I learned

This project I learned rigid body dynamics. I implemented
linear and angular velocity, inertia, and torque. My physics is definetly
rusty especially angular momentum and moment of inertial, so it was
very challenging at times, especially with collision handling. I tried to take
a bit more pride with my collision handling by implmenting bisection method,
and that was my biggest challenge. I also got to try a new file organization method,
and overall I liked it a lot more because it kept things more organized and easier
to find.

# Resources Used

https://jtessen.people.clemson.edu/cpsc6190/html/lectures.html

https://ocw.mit.edu/courses/8-09-classical-mechanics-iii-fall-2014/6fe39e8d5ce4ce746ca256dfea665eda_MIT8_09F14_Chapter_2.pdf
