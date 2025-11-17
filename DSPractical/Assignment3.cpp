#include<iostream>
#include <string>
using namespace std;

const int SIZE = 10; // Hash table size

struct Client {
string name;
string phone;
bool occupied;
Client() : name(""), phone(""), occupied(false) {}
};

class TelephoneBook {
Client table[SIZE];

int hashFunction(const string &key) {
int hash = 0;
for (char c : key)
hash = (hash + c) % SIZE;
return hash;
}

public:
void insert(string name, string phone) {
if (name.empty() || phone.empty()) {
cout << " Invalid input! Name/Phone cannot be empty.\n";
return;
}

int index = hashFunction(name);
int start = index;

while (table[index].occupied) {
// Update if already exists
if (table[index].name == name) {
cout << "Client already exists! Updating phone number.\n";
table[index].phone = phone;
return;
}
index = (index + 1) % SIZE;
if (index == start) {
cout << " Hash table is full!\n";
return;
}
}

table[index].name = name;
table[index].phone = phone;
table[index].occupied = true;
cout << "Entry added successfully!\n";
}

void search(string name) {
if (name.empty()) {
cout << "Invalid input! Name cannot be empty.\n";
return;
}

int index = hashFunction(name);
int start = index;

while (table[index].occupied) {
if (table[index].name == name) {
cout << "📞 Phone number of " << name << " is: " << table[index].phone << endl;
return;
}
index = (index + 1) % SIZE;
if (index == start) break;
}
cout << " Client not found in database.\n";
}
};

int main() {
TelephoneBook tb;
int choice;
string name, phone;

do {
cout << "\n--- Telephone Book Menu ---\n";
cout << "1. Insert client\n";
cout << "2. Search client\n";
cout << "3. Exit\n";
cout << "Enter choice: ";
cin >> choice;

switch (choice) {
case 1:
cout << "Enter client name: ";
cin >> name;
cout << "Enter phone number: ";
cin >> phone;
tb.insert(name, phone);
break;

case 2:
cout << "Enter client name to search: ";
cin >> name;
tb.search(name);
break;

case 3:
cout << "Exiting program...\n";
break;

default:
cout << " Invalid choice! Please try again.\n";
}
} while (choice != 3);

return 0;
}



