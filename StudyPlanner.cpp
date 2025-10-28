#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <limits>
using namespace std;

// =================================================================
// 1. PRIORITY QUEUE COMPONENTS (Task Management)
// =================================================================

struct Task {
    string topic;
    int priority;

    bool operator<(const Task& other) const {
        return priority < other.priority;
    }
};

// =================================================================
// 2. GRAPH CLASS (Dependency Management)
// =================================================================

class TopicGraph {
    unordered_map<string, vector<string>> adjList;
    unordered_set<string> allTopics;

public:
    void addDependency(const string& topic, const string& prerequisite) {
        adjList[prerequisite].push_back(topic);
        allTopics.insert(topic);
        allTopics.insert(prerequisite);
        cout << "✅ Dependency added: '" << topic << "' requires '" << prerequisite << "'.\n";
    }

    void displayDependencies() const {
        cout << "\nTopic Dependencies (Prerequisite -> Dependent Topics):\n";
        for (const string& topic : allTopics) {
            if (adjList.count(topic)) {
                 cout << "  '" << topic << "' is prerequisite for: ";
                 for (const string& dependent : adjList.at(topic)) {
                     cout << dependent << " | ";
                 }
                 cout << "\n";
            }
        }
    }
};

// =================================================================
// 3. HASH TABLE STRUCT (Material Storage)
// =================================================================

struct StudyMaterial {
    string topic;
    string notes;
    string resourceLink;
};

// =================================================================
// MAIN APPLICATION LOGIC
// =================================================================

int main() {
    priority_queue<Task> studyQueue;
    TopicGraph topicGraph;
    unordered_map<string, StudyMaterial> materialDB;

    int choice;
    do {
        cout << "\n===== Personalized Study Planner =====";
        cout << "\n1. Add Study Material";
        cout << "\n2. Add Topic Dependency";
        cout << "\n3. Add Study Task with Priority";
        cout << "\n4. Display All Dependencies";
        cout << "\n5. Generate Study Plan";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            cout << "\n❌ Invalid input! Please enter a number.\n";
            continue;
        }
        cin.ignore();

        if (choice == 1) {
            StudyMaterial mat;
            cout << "\nEnter topic name: ";
            getline(cin, mat.topic);
            cout << "Enter short notes: ";
            getline(cin, mat.notes);
            cout << "Enter resource link: ";
            getline(cin, mat.resourceLink);

            materialDB[mat.topic] = mat;
            cout << "✅ Study material added successfully for topic: " << mat.topic << "\n";
        }

        else if (choice == 2) {
            string topic, prerequisite;
            cout << "\nEnter topic name: ";
            getline(cin, topic);
            cout << "Enter its prerequisite topic: ";
            getline(cin, prerequisite);
            topicGraph.addDependency(topic, prerequisite);
        }

        else if (choice == 3) {
            string topic;
            int priority;
            cout << "\nEnter topic name: ";
            getline(cin, topic);
            cout << "Enter priority (1-10, 10 = highest): ";
            if (!(cin >> priority)) {
                 cout << "\n❌ Invalid priority input. Task not added.\n";
                 cin.clear();
                 cin.ignore(numeric_limits<streamsize>::max(), '\n');
                 continue;
            }
            cin.ignore();
            studyQueue.push({topic, priority});
            cout << "✅ Task added to planner!\n";
        }

        else if (choice == 4) {
            topicGraph.displayDependencies();
        }

        else if (choice == 5) {
            if (studyQueue.empty()) {
                cout << "\n⚠ No tasks in planner!\n";
                continue;
            }

            cout << "\n📚 Study Plan (Highest Priority First):\n";
            priority_queue<Task> tempQueue = studyQueue;

            while (!tempQueue.empty()) {
                Task current = tempQueue.top();
                tempQueue.pop();

                cout << "\n🔹 Topic: " << current.topic
                     << "  (Priority: " << current.priority << ")\n";
                
                if (materialDB.count(current.topic)) {
                    cout << "   Notes: " << materialDB.at(current.topic).notes << endl;
                    cout << "   Resource: " << materialDB.at(current.topic).resourceLink << endl;
                } else {
                    cout << "   Notes: [No notes found in Hash Table]\n";
                    cout << "   Resource: [No link available]\n";
                }
                cout << "----------------------------------";
            }
            cout << endl;
        }

        else if (choice == 6) {
            cout << "\n👋 Exiting... Good luck with your studies!\n";
        }

        else {
            cout << "\n❌ Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
