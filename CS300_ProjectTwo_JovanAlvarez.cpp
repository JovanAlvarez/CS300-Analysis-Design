// Name: Jovan Alvarez
// This is my file submission for Project Two of CS 300

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
};

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }

    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

string toUpperCase(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}

vector<string> splitLine(const string& line) {
    vector<string> tokens;
    string token;
    stringstream ss(line);

    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

void destroyTree(Node* node) {
    if (node == nullptr) {
        return;
    }

    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

void insertCourse(Node*& root, const Course& course) {
    if (root == nullptr) {
        root = new Node(course);
        return;
    }

    Node* current = root;

    while (true) {
        if (course.courseNumber < current->course.courseNumber) {
            if (current->left == nullptr) {
                current->left = new Node(course);
                return;
            }
            current = current->left;
        }
        else if (course.courseNumber > current->course.courseNumber) {
            if (current->right == nullptr) {
                current->right = new Node(course);
                return;
            }
            current = current->right;
        }
        else {
            current->course = course;
            return;
        }
    }
}

Course* searchCourse(Node* root, const string& courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }

        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return nullptr;
}

void printInOrder(Node* node) {
    if (node == nullptr) {
        return;
    }

    printInOrder(node->left);
    cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
    printInOrder(node->right);
}

bool loadCourses(const string& fileName, Node*& root) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: unable to open file." << endl;
        return false;
    }

    destroyTree(root);
    root = nullptr;

    vector<Course> allCourses;
    vector<string> allCourseNumbers;
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        ++lineNumber;
        line = trim(line);

        if (line.empty()) {
            cout << "Error on line " << lineNumber << ": blank line found." << endl;
            continue;
        }

        vector<string> tokens = splitLine(line);

        if (tokens.size() < 2) {
            cout << "Error on line " << lineNumber << ": invalid format." << endl;
            continue;
        }

        string courseNumber = toUpperCase(tokens[0]);
        string courseTitle = trim(tokens[1]);

        if (courseNumber.empty() || courseTitle.empty()) {
            cout << "Error on line " << lineNumber << ": missing required course data." << endl;
            continue;
        }

        Course course;
        course.courseNumber = courseNumber;
        course.courseTitle = courseTitle;

        for (size_t i = 2; i < tokens.size(); ++i) {
            string prerequisite = toUpperCase(trim(tokens[i]));
            if (!prerequisite.empty()) {
                course.prerequisites.push_back(prerequisite);
            }
        }

        allCourses.push_back(course);
        allCourseNumbers.push_back(course.courseNumber);
    }

    file.close();

    for (const Course& course : allCourses) {
        for (const string& prerequisite : course.prerequisites) {
            bool found = false;

            for (const string& validCourseNumber : allCourseNumbers) {
                if (prerequisite == validCourseNumber) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Error: prerequisite " << prerequisite
                    << " for course " << course.courseNumber
                    << " does not exist in file." << endl;
            }
        }
    }

    for (const Course& course : allCourses) {
        insertCourse(root, course);
    }

    cout << "Courses loaded successfully." << endl;
    return true;
}

void printCourseList(Node* root) {
    if (root == nullptr) {
        cout << "No course data is loaded." << endl;
        return;
    }

    cout << "Here is a sample schedule:" << endl << endl;
    printInOrder(root);
}

void printSingleCourse(Node* root, const string& courseNumber) {
    if (root == nullptr) {
        cout << "No course data is loaded." << endl;
        return;
    }

    Course* course = searchCourse(root, courseNumber);

    if (course == nullptr) {
        cout << "Course " << courseNumber << " not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->courseTitle << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites: ";
    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        cout << course->prerequisites[i];
        if (i < course->prerequisites.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

void printMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

bool isInteger(const string& text) {
    if (text.empty()) {
        return false;
    }

    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }

    return true;
}

int main() {
    Node* root = nullptr;
    string input;

    cout << "Welcome to the Course Planner." << endl;

    do {
        printMenu();
        getline(cin, input);
        input = trim(input);

        if (!isInteger(input)) {
            cout << "Invalid input. Please enter a number from the menu." << endl;
            continue;
        }

        int userChoice = stoi(input);

        switch (userChoice) {
        case 1: {
            string fileName;
            cout << "Enter file name: ";
            getline(cin, fileName);
            fileName = trim(fileName);
            loadCourses(fileName, root);
            break;
        }

        case 2:
            printCourseList(root);
            break;

        case 3: {
            string courseNumber;
            cout << "Choose a Course. ";
            getline(cin, courseNumber);
            courseNumber = toUpperCase(trim(courseNumber));
            printSingleCourse(root, courseNumber);
            break;
        }

        case 9:
            cout << "Thank you for using the Course Planner!" << endl;
            destroyTree(root);
            root = nullptr;
            return 0;

        default:
            cout << userChoice << " is not a valid option." << endl;
            break;
        }

    } while (true);
}
