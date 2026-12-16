# Operating-Systems
These are programs I completed by hand for my Intro to Operating Systems class. Coded completely in C on my own with comments included alongside each method per program

## Program 1 - Process Creation Hierarchy
A process creation hierarchy as a dynamic array of length n that references the process control blocks (pcb) indexed from 0 to n-1. Each pcb is a structure consisting of:
- a parent
- the first child
- the older sibling
- the younger sibling

It creates/destroys child processes based on choosing from a menu of choices, where each choice calls the appropriate procedure, where the choices are:
  1) Enter Parameters
  2) Create a new child process
  3) Destroy all descendants of a process
  4) Quit program and free memory

## Program 2 - Batch Process Scheduling
Creates a table to record the status of different processes based on the process's
- id
- arrival or the point in time when the process enters the ready list
- total CPU time consumed from arrival to departure
- total remaining CPU time for a process
- a 'done' flag indicating whether a process has been completed or not
- the process's start time
- an 'already started' flag
- end or the point in time where the process ended
- turnaround time (difference between end time and arrival time)

This is meant to mimic the execution of different processes under different scheduling algorithms, where the choices during execution are:
  1) Enter Parameters
  2) Schedule Process with FIFO algorithm
  3) Schedule Process with SJF algorithm
  4) Schedule Process with SRT algorithm
  5) Quit Program and free memory

## Program 3 - Banker's Algorithm
Using a resource claim graph that consists of processes, multi-unit resources, request edges, allocation edges, and resource claim edges. The graph itself is represented as:
- a resource vector
- an available vector
- a max claims array (2-dimensional array)
- an allocated array (2-dimensional array)
- a need array (2-dimensional array)

This demonstrates deadlock avoidance with the Banker's Algorithm. As well as simulating resource requests/releases that go to/from processes. The choices during execution consist of:
  1) Enter resource claim graph data
  2) Request resource by a process
  3) Release resource from a process
  4) Determine safe sequence of processes
  5) Quit program and free memory

## Program 4 - Hole-Fitting Algorithm
This is meant to simulate memory allocation with a hole-fitting algorithm with the following methods, First-fit, Best-fit, and Worst-fit. Including deallocation and defragmentation. using an integer, named pm_size, to represent the size of physical memory the program uses structures of allocated blocks contained within a linked list and each block has its own:
- id
- starting address
- ending address
- a link to the next allocated block

Using a menu of choices consisting of:
 1) Enter parameters
 2) Allocate memory for a block using First-fit
 3) Allocate memory for a block using Best-fit
 4) Allocate memory for a block using Worst-fit
 5) Deallocate memory for a block
 6) Defragment memory
 7) Quit program and free memory

Each _allocation_ request prompts for the block id and the size of the new block and the request is rejected if the id is a duplicate or if there is not enough room for the size of the new block.

Each _deallocation_ request prompts for the block id and the request is rejected if the id is invalid

Each _defragmentation_ compacts the blocks to be one directly after another and combines all holes into one at the far right end of physical memory

## Program 5 - Disk Scheduling
Compares the scheduling algorithms: First-in-First-out (FIFO), Shortest-seek-time-first (SSTF), Scan and C-Scan in terms of traversing a set of tracks input by the user, and calculates the total distance of the tracks traversed. For a sequence of size n *input by the user* a disk scheduling algorithm requests a "starting track" and then a sequence of integers based on the size n. Using a menu of choices:
  1) Enter parameter
  2) Calculate distance to traverse tracks using FIFO
  3) Calculate distance to traverse tracks using SSTF
  4) Calculate distance to traverse tracks using Scan
  5) Calculate distance to traverse tracks using C-Scan
  6) Quit program and free memory

