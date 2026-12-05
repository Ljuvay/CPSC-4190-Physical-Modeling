# Clemson CPSC 4190 Project 3
By Dylan Kauffman

# Description
A real-time soft body dynamics simulation
default fixed dt is 0.004, but may need to be
lower or higher depending on the system to avoid
explosion and tunneling. Physics code will be found
in softBodySystem.cpp, and settings will be found
in softBodySystem.h.

# Building
mkdir build
cd build
cmake ..
make (may need to be run a few times if errors occur)
./app

# Controls
UP/Back Arrow - Move Forward/Backward
Left/Right Arrow - Move Left/Right
Space - Move Up
Left Ctrl - Move down
Mouse - Rotate Camera
C - Reset Camera Rotation

# Simulation
s/S -/+ Strut Force
v/V -/+ Strut Friction
R - Reset Mesh
P - Pause Simulation Updates

# What I learned
I got to learn about handling soft body dynamics. For this
system I used fully connected particles which means each particle
has a connection with each other particle. This caused some
serious computing power, so simulation runs fairly slow. I
also got to further experiment with the engine by building a
obj mesh loader. This works by having a resource manager that
loads in and holds meshes in an unordered map which can be
recieved by the name they were given. This as well as working
on abstracting the scene.h/.cpp class was really great for making
the engine more simple to use. I also got to experiment with a
noise function for the mesh shaders color, but it didn't make
it into the final cut because it struggled to run properly on linux.
Lastly I got to reorganize the file structure for cleanliness, but
I may try a new layout for the future.

# Resources Used

https://jtessen.people.clemson.edu/cpsc6190/html/lectures.html

https://graphics.stanford.edu/~mdfisher/cloth.html

https://thebookofshaders.com/01/
