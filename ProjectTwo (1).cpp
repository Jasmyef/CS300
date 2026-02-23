//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Jasmyne Fisher
// Version     :
// Copyright   : Your copyright notice
// Description : Hello World in C++, Ansi-style
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// course structure
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// BST node
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course c) : course(c), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    Node* root;

    // recursive insert
    Node* insert(Node* node, Course course) {
        if (node == nullptr) {
            return new Node(course);
        }
        if (course.courseNumber < node->course.courseNumber) {
            node->left = insert(node->left, course);
        } else if (course.courseNumber > node->course.courseNumber) {
            node->right = insert(node->right, course);
        }
        return node;
    }

    // alphabetical traversal
    void inOrder(Node* node) {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseName << endl;
        inOrder(node->right);
    }

    // recursive search
    Node* search(Node* node, string courseNumber) {
        if (node == nullptr) return nullptr;
        if (courseNumber == node->course.courseNumber) return node;
        if (courseNumber < node->course.courseNumber) {
            return search(node->left, courseNumber);
        } else {
            return search(node->right, courseNumber);
        }
    }

    // free memory
    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        destroy(root);
    }

    void Insert(Course course) {
        root = insert(root, course);
    }

    void PrintAll() {
        inOrder(root);
    }

    Course Search(string courseNumber) {
        Node* result = search(root, courseNumber);
        if (result != nullptr) {
            return result->course;
        }
        Course empty;
        return empty;
    }

    bool IsEmpty() {
        return root == nullptr;
    }
};

// case-insensitive input
string toUpper(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

// parse CSV file
void loadCourses(string fileName, BinarySearchTree& bst) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Could not open file '" << fileName << "'. Please check the file and try again." << endl;
        return;
    }

    string line;
    int count = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        vector<string> fields;

        // split by comma
        while (getline(ss, token, ',')) {
            if (!token.empty() && token.back() == '\r') {
                token.pop_back();
            }
            if (!token.empty()) {
                fields.push_back(token);
            }
        }

        // skip malformed lines
        if (fields.size() < 2) {
            cout << "Invalid line: " << line << endl;
            continue;
        }

        Course course;
        course.courseNumber = fields[0];
        course.courseName   = fields[1];

        // remaining fields are prerequisites
        for (size_t i = 2; i < fields.size(); i++) {
            course.prerequisites.push_back(fields[i]);
        }

        bst.Insert(course);
        count++;
    }

    file.close();
    cout << count << " courses loaded." << endl;
}

// print sorted list
void printCourseList(BinarySearchTree& bst) {
    if (bst.IsEmpty()) {
        cout << "No courses loaded. Please load the data file first (Option 1)." << endl;
        return;
    }
    cout << "\nHere is a sample schedule:\n" << endl;
    bst.PrintAll();
    cout << endl;
}

// print single course
void printCourse(BinarySearchTree& bst) {
    if (bst.IsEmpty()) {
        cout << "No courses loaded. Please load the data file first (Option 1)." << endl;
        return;
    }

    cout << "What course do you want to know more information about? ";
    string input;
    cin >> input;

    string courseNumber = toUpper(input);
    Course course = bst.Search(courseNumber);

    if (course.courseNumber.empty()) {
        cout << "Course '" << courseNumber << "' not found." << endl;
    } else {
        cout << course.courseNumber << ", " << course.courseName << endl;

        if (course.prerequisites.empty()) {
            cout << "Prerequisites: None" << endl;
        } else {
            cout << "Prerequisites: ";
            for (size_t i = 0; i < course.prerequisites.size(); i++) {
                if (i > 0) cout << ", ";
                cout << course.prerequisites[i];
            }
            cout << endl;
        }
    }
    cout << endl;
}

void displayMenu() {
    cout << "   1. Load Data Structure." << endl;
    cout << "   2. Print Course List." << endl;
    cout << "   3. Print Course." << endl;
    cout << "   9. Exit" << endl;
    cout << "\nWhat would you like to do? ";
}

int main() {
    BinarySearchTree bst;
    int choice = 0;

    cout << "Welcome to the course planner.\n" << endl;

    // main loop
    while (choice != 9) {
        displayMenu();

        // handle bad input
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                string fileName;
                cout << "Enter the file name: ";
                cin >> fileName;
                loadCourses(fileName, bst);
                cout << endl;
                break;
            }
            case 2:
                printCourseList(bst);
                break;

            case 3:
                printCourse(bst);
                break;

            case 9:
                cout << "Thank you for using the course planner!" << endl;
                break;

            default:
                cout << choice << " is not a valid option.\n" << endl;
                break;
        }
    }

    return 0;
}
