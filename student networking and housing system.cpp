#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

const int AREA_COUNT = 12;
string AREAS[AREA_COUNT] = {
    "Haji Camp", "Kawla", "Boishakhi", "Holan",
    "Ashkona", "Dokkhin Khan", "Uttor Khan", "Uttora",
    "Nikunjo", "Kuril", "Badda", "Mirpur"
};

class Student {
public:
    string id;
    string name;
    string password;
    string location;
    string socialMedia;

    Student(string i, string n, string p, string l, string s) {
        id = i;
        name = n;
        password = p;
        location = l;
        socialMedia = s;
    }

    void display() {
        cout << "ID: " << id << " | Name: " << name
             << " | Location: " << location
             << " | Contact/Social: " << socialMedia << endl;
    }

    void displayProfile() {
        cout << "            STUDENT PROFILE             \n";
        cout << "\n";
        cout << "Student ID     : " << id << endl;
        cout << "Full Name      : " << name << endl;
        cout << "Preferred Area : " << location << endl;
        cout << "Contact/Social : " << socialMedia << endl;
        cout << "Status         : Active (Registered)\n";
        cout << "\n";
    }
};

struct Node {
    Student data;
    Node* next;

    Node(Student s) : data(s), next(nullptr) {}
};

class StudentList {
private:
    Node* head;
public:
    StudentList() : head(nullptr) {}

    void addStudent(Student s) {
        Node* newNode = new Node(s);
        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }

    void findNearbyStudents(string myLocation, string myId) {
        Node* temp = head;
        bool found = false;
        cout << "\n--- Students near " << myLocation << " ---\n";
        while (temp != nullptr) {
            if (temp->data.location == myLocation && temp->data.id != myId) {
                temp->data.display();
                found = true;
            }
            temp = temp->next;
        }
        if (!found) {
            cout << "No other students found in this area right now.\n";
        }
    }

    Student* login(string id, string password) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->data.id == id && temp->data.password == password) {
                return &(temp->data);
            }
            temp = temp->next;
        }
        return nullptr;
    }
};

class Post {
public:
    string authorId;
    string authorName;
    string location;
    string type;
    string details;
    string contact;

    Post(string aid, string aname, string loc, string t, string det, string con) {
        authorId = aid;
        authorName = aname;
        location = loc;
        type = t;
        details = det;
        contact = con;
    }

    void display() {
        cout << "----------------------------------------\n";
        cout << "[" << type << "] - Location: " << location << endl;
        cout << "Posted by: " << authorName << " (ID: " << authorId << ")\n";
        cout << "Details: " << details << endl;
        cout << "Contact: " << contact << endl;
    }
};

vector<Post> allPosts;
StudentList students;

void loadStudentsFromFile() {
    ifstream file("students.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string id, name, password, loc, social;
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, password, '|');
        getline(ss, loc, '|');
        getline(ss, social, '|');
        if (!id.empty()) {
            students.addStudent(Student(id, name, password, loc, social));
        }
    }
    file.close();
}

void saveStudentToFile(Student s) {
    ofstream file("students.txt", ios::app);
    file << s.id << "|" << s.name << "|" << s.password << "|"
         << s.location << "|" << s.socialMedia << "\n";
    file.close();
}

void loadPostsFromFile() {
    ifstream file("posts.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string aid, aname, loc, type, det, con;
        getline(ss, aid, '|');
        getline(ss, aname, '|');
        getline(ss, loc, '|');
        getline(ss, type, '|');
        getline(ss, det, '|');
        getline(ss, con, '|');
        if (!aid.empty()) {
            allPosts.push_back(Post(aid, aname, loc, type, det, con));
        }
    }
    file.close();
}

void savePostToFile(Post p) {
    ofstream file("posts.txt", ios::app);
    file << p.authorId << "|" << p.authorName << "|" << p.location << "|"
         << p.type << "|" << p.details << "|" << p.contact << "\n";
    file.close();
}

string chooseLocation() {
    cout << "\nSelect an area:\n";
    for (int i = 0; i < AREA_COUNT; i++) {
        cout << i + 1 << ". " << AREAS[i] << endl;
    }
    int choice;
    cout << "Choice (1-" << AREA_COUNT << "): ";
    cin >> choice;
    cin.ignore();

    if (choice >= 1 && choice <= AREA_COUNT) {
        return AREAS[choice - 1];
    } else {
        cout << "Invalid choice! Defaulting to 'Haji Camp'.\n";
        return AREAS[0];
    }
}

void dashboard(Student* currentUser) {
    int choice;
    do {
        cout << "\n=== Welcome, " << currentUser->name << " (" << currentUser->location << ") ===\n";
        cout << "1. View students in your area\n";
        cout << "2. Create a room or seat post\n";
        cout << "3. View room or seat posts by area\n";
        cout << "4. Logout\n";
        cout << "Select an option: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                students.findNearbyStudents(currentUser->location, currentUser->id);
                break;
            }
            case 2: {
                string postLoc = chooseLocation();
                int typeChoice;
                cout << "Post type:\n1. Room/Seat Available\n2. Room/Seat Needed\nChoice: ";
                cin >> typeChoice;
                cin.ignore();

                string type = (typeChoice == 1) ? "Room Available" : "Room Needed";
                string details;
                cout << "Enter details (rent, room condition, etc.): ";
                getline(cin, details);

                Post newPost(currentUser->id, currentUser->name, postLoc, type, details, currentUser->socialMedia);
                allPosts.push_back(newPost);
                savePostToFile(newPost);
                cout << "\nPost published successfully in " << postLoc << "!\n";
                break;
            }
            case 3: {
                string searchLoc = chooseLocation();
                bool found = false;
                cout << "\n=== Posts in " << searchLoc << " ===\n";
                for (int i = 0; i < allPosts.size(); i++) {
                    if (allPosts[i].location == searchLoc) {
                        allPosts[i].display();
                        found = true;
                    }
                }
                if (!found) {
                    cout << "No posts available in this area.\n";
                }
                break;
            }
            case 4:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Please select a valid option!\n";
        }
    } while (choice != 4);
}

int main() {
    loadStudentsFromFile();
    loadPostsFromFile();

    int choice;
    while (true) {
        cout << "   STUDENT CONNECT & ROOM FINDER PORTAL \n";
        cout << "\n";
        cout << "1. Student Registration (New Account)\n";
        cout << "2. Login (Student ID & Password)\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string id, name, password, social;
                cout << "\n--- Registration ---\n";
                cout << "Student ID: ";
                getline(cin, id);
                cout << "Full Name: ";
                getline(cin, name);
                cout << "Password: ";
                getline(cin, password);
                string loc = chooseLocation();
                cout << "Social Media Link / Phone Number: ";
                getline(cin, social);

                Student s(id, name, password, loc, social);
                students.addStudent(s);
                saveStudentToFile(s);
                cout << "\nRegistration successful! Your profile has been created:\n";
                s.displayProfile();
                cout << "You can now log in with your Student ID and password.\n";
                break;
            }
            case 2: {
                string id, password;
                cout << "\n--- Login ---\n";
                cout << "Enter Student ID: ";
                getline(cin, id);
                cout << "Enter Password: ";
                getline(cin, password);

                Student* user = students.login(id, password);
                if (user != nullptr) {
                    dashboard(user);
                } else {
                    cout << "Invalid Student ID or password! Please try again or register.\n";
                }
                break;
            }
            case 3:
                cout << "Thank you for using Student Connect!\n";
                return 0;
            default:
                cout << "Invalid option! Please try again.\n";
        }
    }
    return 0;
}
