# GDDASGO_MC02
Group No. 1 (S20A)
Bicera, Xi B.
Lim, Prinz Jakob C.
Dela Chica, Hans Kyan S.

Overview

Slay the Spire is a roguelike game wherein you traverse a randomly generated
map in order to get to the top of the Spire, with the various rooms you
encounter containing either enemies, treasure, rest areas, a merchant, or
something unexpected! Weʼre not interested in the deckbuilder aspect of the
game, but rather the map traversal.

For this project, you are tasked to replicate the traversal mechanics of Slay The
Spire by generating your own random maps and finding specific paths with
given parameters.

The algorithm for generating the gameʼs rooms are available online and may be
used as a reference, but the instructions on this document will supersede any
implementation reference online.

Run from the command line terminal and build with cmake like so:
C:\MCO2>cmake -B build
C:\MCO2>cmake –build build

The program should print out the coordinates in the grid, a visual representation of the map, and the BFS and DFS traversals
for different conditions (e.g. most treasure, most mystery, etc.), along with Dijkstra's lowest-cost route.

Dijkstra runs on a separate weighted graph with total edge cost 18. It uses the bonus transition weights, adds 1 to
an edge spanning two columns, and assigns unspecified transitions cost 1. BFS, DFS, and Dijkstra print their
individual search runtimes in milliseconds.