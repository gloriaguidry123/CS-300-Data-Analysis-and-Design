# CS 300 | Data Structures and Algorithms

## ABCU Course Planner

The ABCU Course Planner is a C++ program that allows you to look up courses and their prerequisites. It reads course information from a CSV file. It has a menu for loading courses, printing all the courses, and looking up a specific course.

## How it works

The program reads the CSV file twice. The first time it opens the input file, it stores the course IDs in a hash table. The hash table uses a separate chaining. Once the program reopens the input file, it checks each course’s prerequisites against those IDs. If a prerequisite ID is not a course, the program skips that course and then continues reading from the CSV file.

If all of the courses prerequisites are valid courses, they go into a binary search tree and are sorted by their course ID. An in-order traversal prints the courses in alphanumeric order. The search is case-insensitive, so entering csci400 works the same as entering CSCI400.

## How to use it

1. Build and run ProjectTwo.cpp in a C++ environment.
2. Choose option 1 and enter the path to your course CSV file when prompted.
3. Choose option 2 to print the sorted course list or 3 to look up a course.
4. Choose 9 to exit.

## What I learned

This project taught me about C++ vectors, linked lists, hash tables, and binary trees. I see how my choice of data structure really depends on what the program needs to do. I used a hash table to check course IDs and a binary search tree to keep courses in a structure that could print them in order.

I also learned how to use breakpoints to follow my program one line at a time, which I thought will be very helpful for debugging a program. Testing the program with an actual file that had invalid prerequisites helped me verify that the program behaved as it should.
