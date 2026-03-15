# Name:
Curtis Edwards

# Student Number:
101346818

# Description:
This program manages a collection of Rooms and Ghosts using custom data structures in C. It demonstrates dynamic memory management, linked lists, and array-based storage. The GhostList module uses a singly linked list to track ghosts, while the RoomArray module uses a fixed-size array to store room data. The program supports initializing, adding, printing, and cleaning up both ghosts and rooms, emphasizing proper pointer handling and memory cleanup practices.


# Files:
* main.c
* ghost.c
* room.c
* building.c
* defs.h

# Compilation and Execution
Assuming all the files are in your current directory, entering  *gcc -Wall main.c ghost.c room.c building.c -o a4* 
into the command line will create an executable file called *a4*. Entering *./a4* into the command line will run the program.
Alternatively, entering *valgrind --leak-check=full ./a4* will run the program aswell as check if there are any memory leaks.