# CS 300 | Data Structures and Algorithms

## ABCU Course Planner

The ABCU Course Planner is a C++ program that helps academic advisors look up computer science courses and their prerequisites. It reads course information from a CSV file and has a menu for loading courses, printing the course list, and looking up a specific course.

## How it works

The program reads the CSV file twice. On the first pass, it stores course IDs in a hash table that uses separate chaining. On the second pass, it checks each course’s prerequisites against those IDs. If a prerequisite ID is missing from the file, the program reports the problem, skips that course, and continues reading.

Courses that pass validation go into a binary search tree ordered by course ID. An in-order traversal prints the courses in alphanumeric order. The search is case-insensitive, so entering `csci400` works the same as entering `CSCI400`.

## How to use it

1. Build and run `ProjectTwo.cpp` in a C++ environment.
2. Choose **1** and enter the path to your course CSV file.
3. Choose **2** to print the sorted course list or **3** to look up a course.
4. Choose **9** to exit.

## What I learned

This project helped me see why the choice of data structure depends on what the program needs to do. I used a hash table to check course IDs and a binary search tree to keep courses in a structure that could print them in order.

I also learned how to use breakpoints to follow my program one line at a time. Testing the program with a file that had invalid prerequisites helped me verify that it could skip those courses and still load the rest.
