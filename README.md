Movie Theater Management System
Project Overview
The Movie Theater Management System is an application developed using the C programming language. It manages customers, movies, ticket bookings, and booking cancellations using different data structures.
Features
Add Customer
Delete Customer
Display Customers
Add Movie
Search Movie
Display Movies
Book Ticket
Process Booking
Undo Last Booking
Data Structures Used
1. Linked List
Used for storing, displaying, adding, and deleting customer information.
2. Binary Search Tree 
Used for storing movie information and searching movies efficiently using Movie ID.
3. Queue (FIFO)
Used to manage ticket bookings. Bookings are processed in the order they are received.
4. Stack (LIFO)
Used to undo the most recently processed booking and restore the available seats.
Programming Language
C++
Header Files / Dependencies
stdio.h
stdlib.h
string.h
Requirements
Code editor (CodeBlocks)
How to Compile and Run

Using GCC

Download or clone this repository.

Open a terminal in the project folder.

Compile the source code using:

gcc main.c -o movie_theater

Run the program.

