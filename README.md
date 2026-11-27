Chaos Game – Sierpinski Triangle
For Project CISP 400



How to Play
Click three points on the screen to create the triangle vertices.
Click a fourth point to choose the starting position.
Watch the Sierpinski Triangle form using randomly selected vertices and midpoint calculations.
Press R to restart the game.
Press Escape to close the game.
Stuff used for this:
C++
SFML 2.6.2
Visual Studio C++ Compiler
Algorithm

The program randomly selects one of the three triangle vertices and calculates the midpoint between that vertex and the current point.

The newly calculated point is stored in a vector and becomes the starting point for the next iteration.

Repeating this process creates the Sierpinski Triangle fractal.

Files
main.cpp – Where all the code goes
arial.ttf – Font I used to show instructions.
Author

Matthew Kozlov

Build Requirements
C++17 compatible compiler
SFML 2.6.2