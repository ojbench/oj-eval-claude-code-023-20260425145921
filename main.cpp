#include "deque.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

void print_menu() {
    cout << "\nDeque Operations Menu:\n";
    cout << "1. push_front <value>\n";
    cout << "2. push_back <value>\n";
    cout << "3. pop_front\n";
    cout << "4. pop_back\n";
    cout << "5. front\n";
    cout << "6. back\n";
    cout << "7. at <index>\n";
    cout << "8. size\n";
    cout << "9. empty\n";
    cout << "10. clear\n";
    cout << "11. print\n";
    cout << "12. insert <index> <value>\n";
    cout << "13. erase <index>\n";
    cout << "14. resize <size> [value]\n";
    cout << "15. exit\n";
    cout << "Enter your choice: ";
}

int main() {
    deque<int> dq;
    string line;

    cout << "STL-like Deque Implementation\n";

    while (true) {
        print_menu();
        getline(cin, line);

        // Remove leading/trailing whitespace
        auto first_non_space = line.find_first_not_of(" \t");
        if (first_non_space != string::npos) {
            line = line.substr(first_non_space);
            auto last_non_space = line.find_last_not_of(" \t");
            if (last_non_space != string::npos) {
                line = line.substr(0, last_non_space + 1);
            }
        }

        if (line.empty()) continue;

        // Parse the command
        string command;
        istringstream iss(line);
        iss >> command;

        if (command == "1" || command == "push_front") {
            int value;
            if (iss >> value) {
                dq.push_front(value);
                cout << "Pushed " << value << " to front\n";
            } else if (command == "1") {
                cout << "Usage: 1 <value> or push_front <value>\n";
            } else {
                cout << "Usage: push_front <value>\n";
            }
        }
        else if (command == "2" || command == "push_back") {
            int value;
            if (iss >> value) {
                dq.push_back(value);
                cout << "Pushed " << value << " to back\n";
            } else if (command == "2") {
                cout << "Usage: 2 <value> or push_back <value>\n";
            } else {
                cout << "Usage: push_back <value>\n";
            }
        }
        else if (command == "3" || command == "pop_front") {
            if (!dq.empty()) {
                dq.pop_front();
                cout << "Popped from front\n";
            } else {
                cout << "Deque is empty\n";
            }
        }
        else if (command == "4" || command == "pop_back") {
            if (!dq.empty()) {
                dq.pop_back();
                cout << "Popped from back\n";
            } else {
                cout << "Deque is empty\n";
            }
        }
        else if (command == "5" || command == "front") {
            if (!dq.empty()) {
                cout << "Front element: " << dq.front() << "\n";
            } else {
                cout << "Deque is empty\n";
            }
        }
        else if (command == "6" || command == "back") {
            if (!dq.empty()) {
                cout << "Back element: " << dq.back() << "\n";
            } else {
                cout << "Deque is empty\n";
            }
        }
        else if (command == "7" || command == "at") {
            size_t index;
            if (iss >> index) {
                try {
                    cout << "Element at index " << index << ": " << dq.at(index) << "\n";
                } catch (const out_of_range&) {
                    cout << "Index out of range\n";
                }
            } else {
                cout << "Usage: at <index>\n";
            }
        }
        else if (command == "8" || command == "size") {
            cout << "Deque size: " << dq.size() << "\n";
        }
        else if (command == "9" || command == "empty") {
            cout << "Deque is " << (dq.empty() ? "empty" : "not empty") << "\n";
        }
        else if (command == "10" || command == "clear") {
            dq.clear();
            cout << "Deque cleared\n";
        }
        else if (command == "11" || command == "print") {
            cout << "Deque elements: [";
            for (size_t i = 0; i < dq.size(); ++i) {
                if (i > 0) cout << ", ";
                cout << dq[i];
            }
            cout << "]\n";
        }
        else if (command == "12" || command == "insert") {
            size_t index;
            int value;
            if (iss >> index >> value) {
                if (index <= dq.size()) {
                    dq.insert(dq.begin() + index, value);
                    cout << "Inserted " << value << " at index " << index << "\n";
                } else {
                    cout << "Index out of range\n";
                }
            } else {
                cout << "Usage: insert <index> <value>\n";
            }
        }
        else if (command == "13" || command == "erase") {
            size_t index;
            if (iss >> index) {
                if (index < dq.size()) {
                    dq.erase(dq.begin() + index);
                    cout << "Erased element at index " << index << "\n";
                } else {
                    cout << "Index out of range\n";
                }
            } else {
                cout << "Usage: erase <index>\n";
            }
        }
        else if (command == "14" || command == "resize") {
            size_t new_size;
            int value = 0;  // default value
            if (iss >> new_size) {
                // Check if an optional value is provided
                string remaining;
                if (iss >> value) {
                    dq.resize(new_size, value);
                } else {
                    dq.resize(new_size);
                }
                cout << "Resized deque to " << new_size << "\n";
            } else {
                cout << "Usage: resize <size> [value]\n";
            }
        }
        else if (command == "15" || command == "exit") {
            break;
        }
        else {
            cout << "Invalid command. Please try again.\n";
        }
    }

    return 0;
}