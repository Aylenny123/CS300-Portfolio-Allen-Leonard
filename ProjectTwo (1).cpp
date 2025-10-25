// CS 300 Project Two - Advising Assistance Program
// Author: Allen Leonard
// Date: 10/18/2025
// Single-file C++ program implementing menu-driven advising tool using a Hash Table
// Directions satisfied:
//  - Input: read CSV into Course objects
//  - Menu: 1) Load 2) Print All (A→Z) 3) Print One Course + prereqs 9) Exit
//  - Data Structure: Hash Table (separate chaining) keyed by course code
//  - Course List: print all courses alphanumerically
//  - Course Info: print name and prereqs for a given course
//  - Best Practices: error messages, comments, simple modular design
//
// Compile:  g++ -std=c++17 ProjectTwo.cpp -o ProjectTwo
// Run:      ./ProjectTwo
//           (When prompted, provide the path to: "CS 300 ABCU_Advising_Program_Input.csv")
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// ------------------------- Helpers -------------------------------------------
static inline string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

static inline vector<string> splitCSV(const string& line) {
    // Simple CSV split (no quoted fields in provided data)
    vector<string> out;
    string field;
    stringstream ss(line);
    while (getline(ss, field, ',')) out.push_back(trim(field));
    return out;
}

static inline string toUpper(string s) {
    for (char& c : s) c = toupper(static_cast<unsigned char>(c));
    return s;
}

// ------------------------- Model --------------------------------------------
struct Course {
    string code;            // e.g., CSCI200
    string title;           // e.g., Data Structures
    vector<string> prereqs; // 0..n codes
};

// ------------------------- Hash Table ----------------------------------------
class HashTable {
  public:
    explicit HashTable(size_t buckets = 179) : _buckets(buckets), _table(buckets) {}

    void clear() {
        for (auto& bucket : _table) bucket.clear();
    }

    void put(const Course& course) {
        size_t idx = hashKey(course.code);
        // If already exists, overwrite
        for (auto& c : _table[idx]) {
            if (equalKey(c.code, course.code)) {
                c = course;
                return;
            }
        }
        _table[idx].push_back(course);
    }

    bool contains(const string& code) const {
        size_t idx = hashKey(code);
        for (const auto& c : _table[idx]) if (equalKey(c.code, code)) return true;
        return false;
    }

    bool get(const string& code, Course& out) const {
        size_t idx = hashKey(code);
        for (const auto& c : _table[idx]) {
            if (equalKey(c.code, code)) { out = c; return true; }
        }
        return false;
    }

    vector<Course> toVector() const {
        vector<Course> all;
        for (const auto& bucket : _table)
            for (const auto& c : bucket) all.push_back(c);
        return all;
    }

  private:
    size_t _buckets;
    vector<list<Course>> _table;

    // Case-insensitive hash for course code, since data may vary
    size_t hashKey(const string& code) const {
        // djb2 on uppercase
        unsigned long hash = 5381;
        for (char ch : code) {
            char c = toupper(static_cast<unsigned char>(ch));
            hash = ((hash << 5) + hash) + static_cast<unsigned long>(c);
        }
        return static_cast<size_t>(hash % _buckets);
    }

    static bool equalKey(const string& a, const string& b) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i) {
            if (toupper(static_cast<unsigned char>(a[i])) !=
                toupper(static_cast<unsigned char>(b[i]))) return false;
        }
        return true;
    }
};

// ------------------------- Program Logic -------------------------------------
class AdvisingApp {
  public:
    void run() {
        int choice = 0;
        while (choice != 9) {
            showMenu();
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Try again.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush EOL

            switch (choice) {
                case 1: loadDataPrompt(); break;
                case 2: printAllCourses(); break;
                case 3: printCourseInfo(); break;
                case 9: cout << "Good bye.\n"; break;
                default: cout << "Invalid option.\n"; break;
            }
        }
    }

  private:
    HashTable table;
    bool loaded = false;
    string lastFile;

    static void showMenu() {
        cout << "\nMenu:\n"
             << "  1. Load Data\n"
             << "  2. Print All Courses (A->Z)\n"
             << "  3. Print a Course and Its Prerequisites\n"
             << "  9. Exit\n"
             << "Enter choice: ";
    }

    void loadDataPrompt() {
        cout << "Enter path to CSV file (e.g., CS 300 ABCU_Advising_Program_Input.csv): ";
        string path;
        getline(cin, path);
        if (path.empty()) {
            cout << "No file provided. Load cancelled.\n";
            return;
        }
        if (loadData(path)) {
            lastFile = path;
            loaded = true;
            cout << "Load complete from '" << path << "'.\n";
            validatePrereqs();
        } else {
            cout << "Failed to read '" << path << "'.\n";
        }
    }

    bool loadData(const string& path) {
        ifstream in(path);
        if (!in.is_open()) return false;

        table.clear();
        string line;
        size_t lineNo = 0;
        while (getline(in, line)) {
            ++lineNo;
            line = trim(line);
            if (line.empty()) continue;
            auto fields = splitCSV(line);
            if (fields.size() < 2) {
                cerr << "Skipping malformed line " << lineNo << ": " << line << "\n";
                continue;
            }
            Course c;
            c.code = trim(fields[0]);
            c.title = trim(fields[1]);
            for (size_t i = 2; i < fields.size(); ++i) {
                string p = trim(fields[i]);
                if (!p.empty()) c.prereqs.push_back(p);
            }
            table.put(c);
        }
        return true;
    }

    void printAllCourses() const {
        if (!loaded) { cout << "Please load data first (option 1).\n"; return; }
        auto all = table.toVector();
        sort(all.begin(), all.end(), [](const Course& a, const Course& b){
            return toUpper(a.code) < toUpper(b.code);
        });
        cout << "\n--- Course List (A->Z) ---\n";
        for (const auto& c : all) {
            cout << c.code << ", " << c.title << "\n";
        }
    }

    void printCourseInfo() const {
        if (!loaded) { cout << "Please load data first (option 1).\n"; return; }
        cout << "Enter course number (e.g., CSCI200): ";
        string key; getline(cin, key);
        key = trim(key);
        Course c;
        if (table.get(key, c)) {
            cout << c.code << ", " << c.title << "\n";
            cout << "Prerequisites: ";
            if (c.prereqs.empty()) cout << "None\n";
            else {
                for (size_t i = 0; i < c.prereqs.size(); ++i) {
                    cout << c.prereqs[i];
                    if (i + 1 < c.prereqs.size()) cout << ", ";
                }
                cout << "\n";
            }
        } else {
            cout << "Course not found.\n";
        }
    }

    void validatePrereqs() const {
        // Check that every referenced prereq exists
        vector<string> errors;
        auto all = table.toVector();
        for (const auto& c : all) {
            for (const auto& p : c.prereqs) {
                if (!table.contains(p)) {
                    errors.push_back("Missing course for prerequisite '" + p + "' (referenced by " + c.code + ")");
                }
            }
        }
        if (!errors.empty()) {
            cout << "\nPrerequisite validation warnings:\n";
            for (const auto& e : errors) cout << " - " << e << "\n";
        } else {
            cout << "Prerequisite validation passed.\n";
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    AdvisingApp app;
    app.run();
    return 0;
}
