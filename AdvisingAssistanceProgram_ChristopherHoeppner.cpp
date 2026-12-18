//============================================================================
// Name        : AdvisingAssistanceProgram_ChristopherHoeppner.cpp
// Author      : Christopher Hoeppner
// Version     : 1.0
// Description : Advising Assitance Program
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

struct Course {
    string ID;
    string Title;
    vector<string> PreReq;
};

struct Node {
    Course course;
    Node* left = nullptr;
    Node* right = nullptr;
};

struct BST {
    Node* root = nullptr;
};

vector<vector<string>> ParseFile(string filePath);
BST CreateCourse(string filePath);
void addNode(Node* currentNode, Node* newNode);
BST ValidatePrerequisites(vector<vector<string>> target, BST Courses);
Node* Search(BST& Courses, string courseID);
Node* removeNode(Node* current, string target);

vector<vector<string>> ParseFile(string filePath) {
    vector<vector<string>> ParsedData;//CREATE ParsedData 
    ifstream file(filePath);//OPEN filePath AS file
    string line;

    if (file.is_open() && file.peek() != EOF){ // IF file OPEN AND NOT empty
        while (getline(file, line)) {//FOR EVERY line IN file
            stringstream ss(line);
            string value;
            vector<string> values;

            while (getline(ss, value, ',')) { //SEPARATE values BY COMMAS
                if (!value.empty() || values.size() < 2) {
                    values.push_back(value);
                }
            }
            if (values.size() < 2 && !values.empty()){ //IF line.values ammount IS LESS THAN 2
                cerr << "Course Information missing, Omiting Course: " << values[0] << endl; //DISPLAY data Error "line(X) not formated correctly"  
            }
            else if(values.empty()){
                cerr << "Course Information missing, Omitting Course" << endl;//DISPLAY data Error "line(X) not formated correctly"  
            }
            else{
                ParsedData.push_back(values);//ADD line.values to ParsedData.line
                
            }
        }
    }
    else {
        throw runtime_error(string("No Data in File")); //RAISE file error, TERMINATE PROGRAM
    }
    return ParsedData;
}

BST CreateCourse(string filePath) {
    BST Courses; // CREATE tree Courses
    vector<vector<string>> target = ParseFile(filePath); //CREATE target AS CALL ParseFile(filePath)
    for (auto& row : target) { //FOR EVERY row IN target
        int x = 2; // SET x TO 2
        Course course; // CREATE NEW Course OBJECT
        course.ID = row[0]; //CREATE Course.ID AS target[row][0]
        course.Title = row[1];//CREATE Course.Title AS target[row][1]
        while (row.size() > x) { //WHILE target[row][x] EXIST
            course.PreReq.push_back(row[x]); //APPEND target{row][x] TO Course.PreReq
            x++; //INCREMENT X
        }
        Node* newNode = new Node;
        newNode->course = course;

        if (Courses.root == nullptr) { //IF root IS NULL
            Courses.root = newNode; //SET root AS Course
        }
        else {
            addNode(Courses.root, newNode); //CALL addNode(root, Course)
        }
    }
    Courses = ValidatePrerequisites(target, Courses); //SET Courses AS CALL ValidatePrerequisites(target, Courses)
    return Courses;
}

void addNode(Node* currentNode, Node* newNode) {
    if (currentNode->course.ID.compare(newNode->course.ID) > 0){ //IF currentNode GREATER THAN node
        if (currentNode->left == nullptr) { //IF currentNode LEFT CHILD IS NULL
            currentNode->left = newNode; //SET currentNode LEFT CHILD AS node
        }
        else {
            addNode(currentNode->left, newNode); //CALL addNode(currentNode LEFT CHILD, node)
        }
    }
    else {
        if (currentNode->right == nullptr) { //IF currentNode RIGHT CHILD IS NULL
            currentNode->right = newNode; //SET currentNode RIGHT CHILD AS node
        }
        else {
            addNode(currentNode->right, newNode); // CALL addNode(currentNode RIGHT CHILD, node)
        }
    }
}

BST ValidatePrerequisites(vector<vector<string>> target, BST Courses) {
    bool deleted = true; //SET deleted TO TRUE
    while (deleted == true) { // While deleted EQUAL TO TRUE
        deleted = false; // SET deleted TO FALSE
        for (int i = 0; i < target.size(); ++i) { // FOR EVERY row IN target
            auto& row = target[i];
            int x = 2; // SET x TO 2
            while (row.size() > x) { // WHILE target[row][x] EXISTS
                Node* found = Search(Courses, row[x]); // SET found AS CALL Search(Courses, target[row][x])
                if (found == nullptr) { // if found IS NULL
                    deleted = true; // SET deleted TO TRUE
                    break;
                }
                else {
                    ++x; //INCREMENT X
                }
            }
            if (deleted == true) { // IF deleted IS TRUE
                Courses.root = removeNode(Courses.root, row[0]); // SET Courses.Root AS CALL removeNode(Courses, target[row][0])
                target.erase(target.begin() + i); // REMOVE target[row] FROM target
                break;
            }
        }
    }
    return Courses;
}

Node* Search(BST& Courses, string courseID) {
    Node* current = Courses.root; // SET current AS Courses.root

    while (current != nullptr) { //WHILE current IS NOT NULL
        if (current->course.ID.compare(courseID) == 0) { // IF current MATCHES node
            return current;
        }
        if (current->course.ID.compare(courseID) < 0) { // IF current LESS THAN NODE
            current = current->right; // SET current AS RIGHT CHILD OF current
        }
        else {
            current = current->left; // SET current AS LEFT CHILD OF current
        }
    }
    return nullptr;
}

void printSearch(BST& Courses, string courseID) {
   Node* course = Search(Courses, courseID); // CREATE course AS CALL search(courses, courseID)

    if (course != nullptr) { //IF course NOT NULL

        cout << course->course.ID << ": " << course->course.Title << " | "; //PRINT "courseID | CourseTilte"
        
        for (auto& PreReq : course->course.PreReq) {//IF cousesPreReq EXISTS, FOR EACH PreReq in CoursePreReq
            cout << PreReq << " | "; //PRINT " | PreReq"
            }
        cout << endl;
    }
}
void printAll(Node* node) {
    if (node != nullptr) { //IF node NOT NULL

        printAll(node->left); //CALL printAll(node Left Child)
        cout << node->course.ID << ": " << node->course.Title << endl; // PRINT "node.ID, node.Title"
        printAll(node->right); // CALL printAll(node RIGHT CHILD)
    }

}

Node* removeNode(Node* current, string target) {
    if (current == nullptr) { // IF current IS NULL
        return current;
    }
    if (target.compare(current->course.ID) < 0) { // IF target LESS THAN current
        current->left = removeNode(current->left, target); //SET current LEFT CHILD AS CALL removeNode(current LEFT CHILD, target)
    }
    else if (target.compare(current->course.ID) > 0) { //ELSE IF target GREATER THAN current
        current->right = removeNode(current->right, target); //SET current RIGHT CHILD AS CALL removeNode(current RIGHT CHILD, target)
    }
    else {
        if (current->left == nullptr && current->right == nullptr) { //IF current LEFT CHILD AND current RIGHT CHILD ARE NULL
            delete current; 
            current = nullptr; // SET current AS NULL
        }
        else if (current->left != nullptr && current->right == nullptr) { // ELSE IF current LEFT CHILD NOT NULL AND current RIGHT CHILD NULL
            Node* temp = current; // SET temp AS current
            current = current->left; // SET current AS current LEFT CHILD
            delete temp;
        }
        else if (current->right != nullptr && current->left == nullptr) { // ELSE IF current LEFT CHILD NULL AND current RIGHT CHILD NOT NULL
            Node* temp = current; // SET temp AS current
            current = current->right; // SET current AS current RIGHT CHILD
            delete temp;
        }
        else {
            Node* temp = current->right; // SET temp AS current RIGHT CHILD
            while (temp->left != nullptr) { //WHILE temp LEFT CHILD NOT NULL
                temp = temp->left; //SET temp AS temp LEFT CHILD
            }
            current->course = temp->course; //SET current DATA AS temp DATA
            current->right = removeNode(current->right, temp->course.ID); // SET current RIGHT CHILD AS CALL removeNode(current RIGHT CHILD, temp ID
        }
    }
    return current;
}

int main() {
    BST Courses; //SET courses AS NULL
    string filePath;
    string courseID;
    int choice = 0;

    while (choice != 9) {
        cout << "Menu:" << endl;
        cout << "  1. Load Courses" << endl;
        cout << "  2. Print Full Course List in Alphanumeric Order" << endl;
        cout << "  3. Print individual Course Information" << endl;
        cout << "  9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Where is the file locatied? Copy and past the full file Path ** REMOVE QUOTATION MARKS AT BEGINNING AND END" << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, filePath); // SET filePath AS userInput
            Courses = CreateCourse(filePath);// SET courses AS CALL CreateCourse(filePath)
            break;

        case 2:
            if (Courses.root == nullptr) { //IF course IS NULL
                cout << "No Courses Loaded, Select Option 1 First" << endl;
                break;
            }
            else {
                printAll(Courses.root); // CALL printALL(courses)
                break;
            }
        case 3:
            if (Courses.root == nullptr) { //IF courses IS NULL
                cout << "No Courses Loaded, Select Option 1 First" << endl;
                break;
            }
            else {
                cout << "What course do you want to search and print?" << endl;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, courseID); //SET courseID as userInput

                for (char& c : courseID) {
                    c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
                }
                printSearch(Courses, courseID); // CALL printSearch(courses, courseID)
                break;
            }
        case 9:
            cout << "GoodBye" << endl;
            break;

        default:
            cout << "Invalid Menu Option, Try Again" << endl;
        }
    }

    return 0;

}

