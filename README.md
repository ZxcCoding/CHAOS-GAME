# CHAOS-GAME
CISP 400 proj - Sierpinski triangle - C++ - SFML


Author: Igor Shumskii
Course: CISP 400
Project: Individual project

Description

This program uses C++ and SFML to generate a Sierpinski triangle using the Chaos Game algorithm.

The program randomly selects one of three vertices and calculates the midpoint between that vertex and the previous point. Repeating this process creates a fractal pattern.

Requirements

C++17

SFML 2.6.2

G++ compiler

Make

Build and Run on Linux

Compile the program:

make

Run the program:

make run

Controls

First three left mouse clicks: select the triangle vertices.

Fourth left mouse click: select the starting point.

R: reset the program.

ESC: close the program.

Testing

The program was compiled and tested on Windows and Debian Linux. The triangle generation works on both systems.

Known limitation: R and ESC did not respond during Linux testing

License

GNU GPL v3. See LICENSE for details.
