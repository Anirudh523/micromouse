Micromouse Flood Fill Solver

A maze solver in C for Micromouse, the competition where a small robot has to find its way to the center of a maze it has never seen. It uses the flood fill algorithm and runs in the mms simulator.

Status: the solver works in simulation and drives the mouse from the start corner to the center. The next step is moving it to an STM32 on a real robot.

Try the browser demo, which uses the same logic.

How it works

The maze is 16 by 16 cells and the goal is the 2 by 2 square in the center. The mouse starts in the bottom left corner facing north, with no knowledge of the walls inside the maze.

At every cell, the mouse:

Senses walls in front, to the left and to the right.
Saves each wall to its map, on both cells that share it.
Floods the maze again. A breadth first search starts at the center and gives every cell its distance to the goal, treating walls it hasn't seen yet as open.
Turns toward the open neighbor with the smallest distance.
Moves forward one cell.

It repeats this until it reaches a cell with distance 0. Dead ends need no special handling: once the mouse finds the walls around one, the distances inside go up and it backs out on its own.

Design choices
Walls are stored as bits. Each cell uses one bit per direction, so checking or adding a wall is a single bitwise operation.
No dynamic memory. The search uses a fixed queue of 256 cells, one for each cell in the maze. This suits a microcontroller, where malloc is usually avoided.
Turning is modular arithmetic. Directions are numbered 0 to 3, so the turn needed is (target - current + 4) % 4.
Run it

You need gcc and the mms simulator.

Clone this repository:
git clone https://github.com/Anirudh523/micromouse.git
Open mms, click the + button and enter:
Field	Value
Name	Floodfill
Directory	the full path to this folder
Build command	gcc API.c Main.c -o main
Run command	./main
Click Build, then Run. Walls appear on the map as the mouse finds them.

Run it from mms and not directly in a terminal. The program talks to the simulator over stdin and stdout, so on its own it will sit waiting for a reply.

Files
File	What it does
Main.c	The solver: map, flood fill, turning and the main loop
API.c, API.h	Sends commands to the simulator and reads its replies
Next steps
Flood again only when a new wall blocks the planned path
Explore on the way back to the start, then do a speed run through known cells
Prefer going straight when two neighbors tie, since turns are slow on a real robot
Replace the simulator calls with motor and sensor code on the STM32
Credits

The simulator and the API.c and API.h interface come from mackorone/mms and mackorone/mms-c.