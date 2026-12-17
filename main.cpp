#include <fstream>
#include <iostream>
#include <string>

using namespace std;

struct Entry {
    string key;
    string value;
};

string toStrip(string s) {
    size_t first = s.find_first_not_of(" \n\t");
    size_t last = s.find_last_not_of(" \n\t");
    if (first == string::npos) {
        return "";
    }
    return s.substr(first, last - first + 1);
}

int findKey(Entry* entries, int count, string key) {
    for (int i = 0; i < count; i++) {
        if (entries[i].key == key) {
            return i;
        }
    }
    return -1;
}

void resize(Entry*& entries, int& capacity, int count) {
    int newCapacity = capacity * 2;
    Entry* newEntries = new Entry[newCapacity];
    for (int i = 0; i < count; i++) {
        newEntries[i] = entries[i];
    }
    delete[] entries;
    entries = newEntries;
    capacity = newCapacity;
}

void loadFromFile(Entry*& entries, int& capacity, int& count) {
    ifstream read("storage.txt");
    if (!read.is_open()) {
        return;
    }
    string line;
    while (getline(read, line)) {
        size_t sep = line.find('\t');
        if (sep == string::npos) {
            continue;
        }
        string key = line.substr(0, sep);
        string value = line.substr(sep + 1);
        if (key == "" || value == "") {
            continue;
        }
        if (count == capacity) {
            resize(entries, capacity, count);
        }
        entries[count].key = key;
        entries[count].value = value;
        count++;
    }
    read.close();
}

void saveToFile(Entry* entries, int count) {
    ofstream write("storage.txt", ios::trunc);
    if (!write.is_open()) {
        cout << "Error saving to disk!\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        write << entries[i].key << "\t" << entries[i].value << "\n";
    }
    write.close();
}

int main() {
    int capacity = 2;
    int count = 0;
    Entry* entries = new Entry[capacity];
    loadFromFile(entries, capacity, count);

    cout << "Key-Value Database (" << count << " entries loaded)\n";
    while (true) {
        string ch;
        cout << "1) Insert\n";
        cout << "2) View\n";
        cout << "3) Update\n";
        cout << "4) Delete\n";
        cout << "5) Display All\n";
        cout << "6) Exit\n";
        cout << "Enter option (1-6): ";
        getline(cin, ch);

        if (ch == "1") {
            string key;
            cout << "Enter key: ";
            getline(cin, key);
            key = toStrip(key);
            if (key == "" || key.find('\t') != string::npos) {
                cout << "Invalid key!\n\n";
                continue;
            }
            if (findKey(entries, count, key) != -1) {
                cout << "Key already exists!\n\n";
                continue;
            }

            string value;
            cout << "Enter value: ";
            getline(cin, value);
            value = toStrip(value);
            if (value == "") {
                cout << "Value can't be empty!\n\n";
                continue;
            }

            if (count == capacity) {
                resize(entries, capacity, count);
            }

            entries[count].key = key;
            entries[count].value = value;
            count++;
            saveToFile(entries, count);
            cout << "Stored.\n\n";
        } else if (ch == "2") {
            string key;
            cout << "Enter key: ";
            getline(cin, key);
            key = toStrip(key);
            if (key == "") {
                cout << "Key can't be empty!\n\n";
                continue;
            }

            int index = findKey(entries, count, key);
            if (index == -1) {
                cout << "Key not found!\n\n";
            } else {
                cout << "Value: " << entries[index].value << "\n\n";
            }
        } else if (ch == "3") {
            string key;
            cout << "Enter key: ";
            getline(cin, key);
            key = toStrip(key);
            if (key == "") {
                cout << "Key can't be empty!\n\n";
                continue;
            }

            int index = findKey(entries, count, key);
            if (index == -1) {
                cout << "Key not found!\n\n";
                continue;
            }

            string value;
            cout << "Enter new value: ";
            getline(cin, value);
            value = toStrip(value);
            if (value == "") {
                cout << "Value can't be empty!\n\n";
                continue;
            }

            entries[index].value = value;
            saveToFile(entries, count);
            cout << "Updated.\n\n";
        } else if (ch == "4") {
            string key;
            cout << "Enter key: ";
            getline(cin, key);
            key = toStrip(key);
            if (key == "") {
                cout << "Key can't be empty!\n\n";
                continue;
            }

            int index = findKey(entries, count, key);
            if (index == -1) {
                cout << "Key not found!\n\n";
            } else {
                entries[index] = entries[count - 1];
                count--;
                saveToFile(entries, count);
                cout << "Deleted.\n\n";
            }
        } else if (ch == "5"){
            if (count == 0) {
                cout << "Database is empty.\n\n";
            } else {
                cout << "Total entries: " << count << "\n";
                cout << "Total heap used: " << capacity * sizeof(Entry) << " bytes (" << capacity << " slots)\n";
                for (int i = 0; i < count; i++) {
                    cout << entries[i].key << " : " << entries[i].value << "\n";
                }
                cout << "\n";
            }
        } else if (ch == "6") {
            delete[] entries;
            cout << "Exiting!\n";
            break;
        } else {
            cout << "Invalid option!\n\n";
        }
    }
    return 0;
}