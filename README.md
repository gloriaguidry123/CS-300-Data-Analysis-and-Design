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

## Course Reflection

### What problem was I solving?

The goal was to build a C++ course planner for ABCU academic advisors. The program needed to read course information from a CSV file, display courses in alphanumeric order by course ID, and let an advisor look up a course and see its prerequisites. It also needed to check that every prerequisite listed for a course appeared in the file.

### How did I approach the problem?

I wrote pseudocode and compared vectors, hash tables, and binary search trees based on how much time and memory they would use for the operations the planner needed. In my final program, I read the CSV file twice. The first pass stored course IDs in a hash table with separate chaining. The second pass used that table to check prerequisites and added valid courses to a binary search tree. An in-order traversal printed the courses in order. This helped me understand why the choice of data structure depends on what the program needs to do with the data.

### How did I overcome roadblocks?

One of my roadblocks was getting the program to open the CSV file. I saved a plain CSV copy in my project folder and tested the file path from there. I also learned to use breakpoints to follow the code one line at a time. In one test, the program loaded six courses and skipped two with invalid prerequisites. That showed me the validation worked and the program could continue reading after encountering an invalid course.

### How did this project expand my approach to designing software?

I learned to think through what the program needs to do before deciding how to store the data. Breaking the program into steps for loading, validating, storing, and displaying courses made it easier to turn my pseudocode into C++. I also learned to test inputs that might cause problems, such as an invalid prerequisite or a course ID typed in lowercase, alongside the usual menu choices.

### How did this project change the way I write programs?

I used names like `loadCourseIdTable`, `loadCourses`, and `searchCourse` so I could tell what each function does. Separating the loading, searching, and printing logic made the code easier to read and helped me find where a change belonged. For example, I could make the course search accept lowercase input while keeping the sorted course list working the same way.
