#include <iostream>
#include <string>

using namespace std;

const int MAX_LIMIT = 500;

class Subject {
public:
    string courseId;
    string name;
    int requirements[10];
    int reqCount;
};

class College {
private:
    Subject list[MAX_LIMIT];
    int total;

public:
    void setup() {
        total = 0;
    }

    void addCourse(string courseId, string name) {
        if (total < MAX_LIMIT) {
            list[total].reqCount = 0;
            for (int i = 0; i < 10; i++) {
                list[total].requirements[i] = -1;
            }
            list[total].courseId = courseId;
            list[total].name = name;
            total++;
        }
    }

    void addPrerequisite(string courseId, string prerequisiteId) {
        int target = -1;
        int pre = -1;

        for (int i = 0; i < total; i++) {
            if (list[i].courseId == courseId) target = i;
            if (list[i].courseId == prerequisiteId) pre = i;
        }

        if (target != -1 && pre != -1) {
            int pos = list[target].reqCount;
            list[target].requirements[pos] = pre;
            list[target].reqCount++;
        }
    }

    void removeCourse(string courseId) {
        for (int i = 0; i < total; i++) {
            if (list[i].courseId == courseId) {
                list[i].courseId = "";
            }
        }
    }

    void listPrerequisites(string courseId) {
        for (int i = 0; i < total; i++) {
            if (list[i].courseId == courseId) {
                for (int j = 0; j < list[i].reqCount; j++) {
                    int idx = list[i].requirements[j];
                    cout << list[idx].courseId << " ";
                }
                cout << endl;
            }
        }
    }

    bool canEnroll(string courseId, string completedCourses[], int size) {
        int target = -1;
        for (int i = 0; i < total; i++) {
            if (list[i].courseId == courseId) target = i;
        }

        if (target == -1) return false;

        for (int i = 0; i < list[target].reqCount; i++) {
            int preIdx = list[target].requirements[i];
            string needed = list[preIdx].courseId;
            
            bool found = false;
            for (int j = 0; j < size; j++) {
                if (completedCourses[j] == needed) {
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        return true;
    }
};

/*
int main() {
    
    College myCollege;
    
    myCollege.setup();

    myCollege.addCourse("CS101", "Intro to CS");
    myCollege.addCourse("CS201", "Data Structures");
    myCollege.addCourse("CS301", "Algorithms");

    myCollege.addPrerequisite("CS201", "CS101");
    myCollege.addPrerequisite("CS301", "CS201");

    cout << "Testing listPrerequisites for CS301:" << endl;
    myCollege.listPrerequisites("CS301"); 

    string history1[] = {"CS101", "CS201"};
    cout << "Can Enroll with both? ";
    if (myCollege.canEnroll("CS301", history1, 2)) {
        cout << "true" << endl;
    } else {
        cout << "false" << endl;
    }

    string history2[] = {"CS101"};
    cout << "Can Enroll with only CS101? ";
    if (myCollege.canEnroll("CS301", history2, 1)) {
        cout << "true" << endl;
    } else {
        cout << "false" << endl;
    }

    return 0;
}

*/
int main() {
    College myCollege;
    myCollege.setup();

    int choice;
    string id, name, pre;
    
    string history[10];
    int historyCount = 0;

    while (true) {
        cout << "\n--- COLLEGE SYSTEM MENU ---" << endl;
        cout << "1. Add New Course" << endl;
        cout << "2. Add Prerequisite Rule" << endl;
        cout << "3. List Prerequisites of a Course" << endl;
        cout << "4. Check if I can Enroll" << endl;
        cout << "5. Remove a Course" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 6) break;

        switch (choice) {
            case 1:
                cout << "Enter Course ID (e.g., CS101): ";
                cin >> id;
                cout << "Enter Course Name: ";
                getline(cin, name);
                myCollege.addCourse(id, name);
                cout << "Course Added!" << endl;
                break;

            case 2:
                cout << "Enter Course ID: ";
                cin >> id;
                cout << "Enter the ID of the Prerequisite: ";
                cin >> pre;
                myCollege.addPrerequisite(id, pre);
                cout << "Rule Linked!" << endl;
                break;

            case 3:
                cout << "Enter Course ID to check: ";
                cin >> id;
                myCollege.listPrerequisites(id);
                break;

            case 4:
                cout << "Enter Course you want to take: ";
                cin >> id;
                cout << "How many courses have you finished? ";
                cin >> historyCount;
                for (int i = 0; i < historyCount; i++) {
                    cout << "Enter finished course " << (i + 1) << ": ";
                    cin >> history[i];
                }
                
                if (myCollege.canEnroll(id, history, historyCount)) {
                    cout << "RESULT: True" << endl;
                } else {
                    cout << "RESULT: False (Prerequisites missing)" << endl;
                }
                break;

            case 5:
                cout << "Enter Course ID to remove: ";
                cin >> id;
                myCollege.removeCourse(id);
                cout << "Course removed (if it existed)." << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }

    return 0;
}