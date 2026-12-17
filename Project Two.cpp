/* Name                     Project Two
   Authur                   Gloria Guidry
   Version                  1
   Description              The program should load, read, and parse course data from a CSV file into a hash table to 
                            validate prerequisite courses, that they are actual courses. The program is required tto search, sort and
                            display all courses in alphanumerical order. It will also search for and disppay a course
                            alonng with its prerequisite.
*/


#include <iostream>
#include<string>
#include<fstream>
#include<sstream>
#include<vector>
#include<cctype>
#include<limits>

using namespace std;

// Stucture Course object to hold course information.
struct Course {
    string cNum;    // Unique identifier
    string cTitle;
    std::vector<std::string>prerequisites;
};

// Structure for the nodes that go in teh buckets of courseIdTable.
struct HashNode {
    string courseId;
    HashNode* next = nullptr;
};

// Struccture for courseIdTable to validate the prerequisites
constexpr int courseIdTableSize = 2000;
HashNode* courseIdTable[courseIdTableSize]{};

// Internal node structure for courseTree
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Node Constructor
    // Initialize the node's left and right pointers to null.
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Initialize with a course
    Node(Course aCourse) : Node() {
        this->course = aCourse;
    }
};

// CourseTree class definition containing data menbers and methods.
    class CourseTree {

    private:

        Node* root;

        void insert(HashNode* courseIdTable[], string courseId, int index);
        bool insertCourse(Course course);
        bool loadCourseIdTable(string filePath, HashNode* courseIdTable[]);
        void printInOrder(Node* current);
        int hashFunction(string courseId, int courseIdTableSize);
        void DestroyCourseTree(Node* node);

    public:

        CourseTree();
        virtual ~CourseTree();
        void loadCourses(std::string filePath, HashNode* courseIdTable[]);
        void printCourses();
        void searchCourse(string courseSelection);
    };

    // Default constructor
    CourseTree::CourseTree() {

        // Assign root to null pointer.
        root = nullptr;
    }

    // Destructor for courseTree
    CourseTree::~CourseTree() {
        DestroyCourseTree(root);
    }

    // Function for destructor for courseTree.
    void CourseTree::DestroyCourseTree(Node* node) {

        // Strart from the root deleting every node
        if (node != nullptr) {
            DestroyCourseTree(node->left);
            DestroyCourseTree(node->right);
            delete node;
        }
    }

    // Function to calculate the index of the bucket. Hash function.
    int CourseTree::hashFunction(string courseId, int courseIdTableSize) {
        unsigned int total = 0;

        // Foumula to calculate the index of the bucket
        for (std::string::size_type i = 0; i < courseId.size(); ++i) {
            total = total * 31 + courseId[i];
        }
        
        // Return the remainder using MOD 
        return total % courseIdTableSize;
    }

    // Function to print courseTree in alphanumerical order
    void CourseTree::printInOrder(Node* current) {

        // Return from this recursive call if the node is null.
        if (current == nullptr) {
           return;
        }

        // Display the whole list of courses in alphanumerical order. Course ID and discription.
        printInOrder(current->left);
        cout << current->course.cNum << ", " << current->course.cTitle << '\n';
        printInOrder(current->right);
    }

        // Function to traverse courseTree in order
        void CourseTree::printCourses() {
            printInOrder(root);
        }

        // Function to seardh courseTree for a course the user selects and display teh course and prerequisites.
        void CourseTree::searchCourse(string courseSelection) {

            // to include lower case for the search option.
            for (unsigned int i = 0; i < courseSelection.length(); ++i) {
                courseSelection[i] = toupper(courseSelection[i]);
            }

            Node* current = (root);

                // Loop to search courseTree for a match
                while (current != nullptr) {
                    if (courseSelection == current->course.cNum) {

                        // Display course ID and description
                        cout << "Course ID: " << current->course.cNum << endl;
                        cout << "Course description: " << current->course.cTitle << endl;
                        cout << "Prerequisites: " << endl;

                        // Print prerequisites with a loop
                        for (unsigned int i = 0; i < current->course.prerequisites.size(); ++i) {
                            cout << current->course.prerequisites[i] << '\n';
                        }

                        return;
                    }
                    // If a match is not found then continue to search the left and right subtrees
                    else if (courseSelection < current->course.cNum) {
                        current = current->left;
                    }
                    else
                        current = current->right;
                }
                // if the course is not found display a message.
                cout << "Course not found. " << '\n';
                return;
        }

            // Function to insert a node in courseIdTable.
            void CourseTree::insert(HashNode * courseIdTable[], string courseId, int index) {

                // Create a node and put it in courseTable.
                HashNode* newNode = new HashNode;
                newNode->courseId = courseId;
                newNode->next = courseIdTable[index];
                courseIdTable[index] = newNode;
            }

            // Function to open, read, parse, and insert the CSV file.
            bool CourseTree::loadCourseIdTable(string filePath, HashNode* courseIdTable[]) {

                // Open the file and check to make sure it opened.
                ifstream  inputFile(filePath);
                if (!inputFile.is_open()) {
                    cout << "Error: Could not open " << filePath << "." << '\n';
                    return false;
                }

                // Declare variables and create a loop to read the lines in the file and put the data in Courses object.
                string line;
                while (getline(inputFile, line)) {
                    stringstream row(line);
                    Course course;

                    // Parse and check the formatting of each line. If either of the two first values are empty sdip that line.
                    if (!getline(row, course.cNum, ',') || !getline(row, course.cTitle, ',') ||
                        course.cNum.empty() || course.cTitle.empty()) {
                        continue;
                    }

                    // Calculate the bucket index and insert the course ID.
                    int index = hashFunction(course.cNum, courseIdTableSize);
                    insert(courseIdTable, course.cNum, index);
                }

                // Close the file and return to loadCourses function.
                inputFile.close();
                return !inputFile.bad();
            }

            // Function to insert a Course into CourseTree.
            bool CourseTree::insertCourse(Course course) {

                // Put the Course into the new node.
                // If the root is null then insert the node as the root.
                // Assign current as the root pointer.
                if (root == nullptr) {
                    root = new Node(course);
                    return true;
                }
                Node* current = root;
          
                // Check if the node is occupied until a spot is found.
                // If the course is a duplicate, return false to the loadCourse function adn don't count it.
                while (true) {

                    // If its a duplicate, return false and don't count that course in numberLoaded.
                    if(course.cNum == current->course.cNum) {
                        return false;
                    }

                    // If the root is occupied, check if the current value is smaller or larger than the course inside the node. 
                    // If its smaller, check if the node is empty. If it is place the new node there with the course in it.
                    if (course.cNum < current->course.cNum) {
                        if (current->left == nullptr) {
                            current->left = new Node(course);
                            return true;
                        }
                        current = current->left;
                    }

                    // If its larger, check if the node on the right is empty. If it is then place the nodw with the course there.
                    else {
                        if (current->right == nullptr) {
                            current->right = new Node(course);
                            return true;
                        }
                        current = current->right;
                    }
                }

            }

            // Function to open, read, parse, and check the formatting in the input file.
            // Validate the prerequisites.
            // Load the valid Courses into the tree.
            void CourseTree::loadCourses(string filePath, HashNode* courseIdTable[]) {

                // Declare variable for boolean to check if loadCourseIdTable was successful.
                // Call loadCourseIdTable
                bool idsLoaded;
                idsLoaded = loadCourseIdTable(filePath, courseIdTable);

                // Check if loadCourseIdTable was successful, if it was then reopen the input file.
                if (idsLoaded == true) {
                    ifstream inputFile(filePath);

                    // Display an error message if the CSV file did not reopen.
                    if (!inputFile.is_open()) {
                        cout << "Error: Could not open " << filePath << '\n';
                    }
                    else {

                        // Clear the old course tree before loading new courses.
                        DestroyCourseTree(root);
                        root = nullptr;

                        // Create an integer named coursesLoaded to count how many courses the program loads.
                        // Declare variables.
                        int coursesLoaded = 0;
                        string line;

                        // Read the input file by line and call the object Course to store courses.
                        while (getline(inputFile, line)) {
                            stringstream row(line);
                            Course course;

                            // Check the formatting of each line. If either of the two first values are empty skip that course.
                            if (!getline(row, course.cNum, ',') || !getline(row, course.cTitle, ',') ||
                                course.cNum.empty() || course.cTitle.empty()) {
                                continue;
                            }

                            // Declare a boolean called found and set it to true to catch the lines with no prerequisites.
                            // Declare a variable called prerequisiteId to temporarily hold the value for validation.
                            bool found = true;
                            string prerequisiteId;

                           // Read the next prerequisite ID, hash it, and set current to the first node in that bucket.
                            while (getline(row, prerequisiteId, ',')) {
                                int index = hashFunction(prerequisiteId, courseIdTableSize);
                                HashNode* current = courseIdTable[index];

                                // Search the bucket for the prerequisite.
                                while (current != nullptr && current->courseId != prerequisiteId) {
                                    current = current->next;
                                }

                                // If the prerequisite is missing, mark the course invalid and stop checking its remaining prerequisites.
                                if (current == nullptr) {
                                    cout << "Skipping " << course.cNum << ":Prerequisite " << prerequisiteId << " was not found.\n";
                                    found = false;
                                    break;
                                }

                                // Add the validated prerequisite ID to the prerequisite vector.
                                course.prerequisites.push_back(prerequisiteId);
                            }

                            // Insert the course if all prerequisites passed validation. Increase the count only if insertion succeeds.
                            if (found == true) {
                                if (insertCourse(course) == true) {
                                    ++coursesLoaded;
                                }
                            }
                        }
                        // Close the input file and display how many courses were loaded.
                        inputFile.close();
                        cout << "Courses loaded: " << coursesLoaded << '\n';
                    }
                }
                // Clear the temporary ID table after loading or after a file error.
                for (int index = 0; index < courseIdTableSize; ++index) {
                    while (courseIdTable[index] != nullptr) {
                        HashNode* current = courseIdTable[index];
                        courseIdTable[index] = current->next;
                        delete current;
                    }
                }
            }
             // Main function
            int main() {
                CourseTree courseTree;
                HashNode* courseIdTable[2000] = {};
                int usersChoice = 0;
                string menuSelection;

                // Display the menu until the user enters nine.
                while (usersChoice != 9) {
                    cout << "\n1. Load Courses.\n"
                        << "2. Print Course List.\n"
                        << "3. Print Course.\n"
                        << "9. Exit\n"
                        << "What would you like to do? ";

                    // Read the menu option into usersChoice.
                    if (!(cin >> usersChoice)) {
                        if (cin.eof()) {
                            break;
                        }

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "That is not a valid option. Please enter a menu number:\n";
                        continue;
                    }
                    //  Switch statement for menu selection.
                    switch (usersChoice) {

                        // Menu selection for option 1
                        case 1: {
                            string filePath;
                            cin.ignore();

                            // Prompt the user for the file path and put it in the variable filePath
                            cout << "What file would you like to load? ";
                            if (getline(cin, filePath)) {
                                courseTree.loadCourses(filePath, courseIdTable);
                            }
                            break;
                        }
                        // Print all courses.
                        case 2: {
                            courseTree.printCourses();
                            break;
                        }

                        // Search for an individual course
                        case 3: {

                            // Prompt the user for the course ID and call the search function.
                            cout << "What course do you want to know about? ";
                            cin.ignore();
                            if (getline(cin, menuSelection)) {
                                courseTree.searchCourse(menuSelection);

                            }
                            break;
                        }
                        // Exit the program.
                        case 9: {
                            cout << "Thank you for using the course planner!" << endl;
                            break;

                        }
                        default:
                            cout << usersChoice << " is not a valid option.\n";
                            break;
                    }
                }
            }






                   