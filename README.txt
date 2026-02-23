---Mochi's Bamboo Hunt---
By Seth McKenzie

-Overview-

This program helps Mochi the Panda search for specific types of bamboo in a randomly generated forest grid. The program creates an N×N grid filled with random digits (0-9), where each number represents a different type of bamboo. Mochi can then search for specific bamboo types and see where they are located in the forest.


-How to Compile and Run-

gcc MochiBambooHunt.c -o MochiBambooHunt
.\MochiBambooHunt <grid_size>

-Search Algorithm Used-
I implemented a linear search algorithm to find bamboo types in the 2D grid:

-Algorithm Steps:-

Grid Initialization: The makeGrid() function fills an N×N matrix with random integers (0-9) using rand() % 10
Search Process in count() function:

Use nested loops to traverse each element: outer loop for rows (i = 0 to size-1), inner loop for columns (j = 0 to size-1)
Compare each element arr[i][j] with the target bamboo type
When a match is found: store row coordinate in xcoor[counter], store column coordinate in ycoor[counter], increment counter
Continue until entire grid is searched

Return Results: Return total count of matches and filled coordinate arrays

-Example Search-

Sample 3×3 Grid:
Mochi's Bamboo Hunt Log

Forest Grid:
Forest Grid (3x3):
4 0 3 
8 4 9 
0 0 5 
Search Results:

Search for 1: not found

Target 4 appears 2 times
Target appears at the following coordinates:
(0,0) (1,1) 
Percentage: 22.22%


The algorithm found bamboo type 4 at 2 different locations, covering 22.22% of the total forest area (2 out of 9 squares).

Seth McKenzie
CPSC 355 - Assignment 1