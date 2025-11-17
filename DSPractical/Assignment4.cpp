#include <iostream>
#include <string>
using namespace std;

struct Music {
int music_id;
string title;
float time_duration; // in minutes
Music* next;
Music* prev;
};

class Playlist {
Music* head;

public:
Playlist() : head(NULL) {}

// Insert song at given position
void insertSong(int id, string title, float duration, int position) {
Music* newNode = new Music{id, title, duration, NULL, NULL};

if (!head) { // first node
head = newNode;
head->next = head;
head->prev = head;
return;
}

Music* temp = head;
int count = 1;

// Traverse till position-1 or end
while (count < position && temp->next != head) {
temp = temp->next;
count++;
}

newNode->next = temp->next;
newNode->prev = temp;
temp->next->prev = newNode;
temp->next = newNode;

// If inserted at position 1
if (position == 1)
head = newNode;
}

// Delete a song by music_id
void deleteSong(int id) {
if (!head) return;

Music* temp = head;
do {
if (temp->music_id == id) {
if (temp->next == temp) { // only one node
delete temp;
head = NULL;
return;
}
temp->prev->next = temp->next;
temp->next->prev = temp->prev;
if (temp == head) head = temp->next;
delete temp;
return;
}
temp = temp->next;
} while (temp != head);

cout << "Song ID " << id << " not found!\n";
}

// Sort by field
void sortBy(string field) {
if (!head || head->next == head) return;

int swapped;
do {
swapped = 0;
Music* curr = head;
do {
Music* nxt = curr->next;
if (nxt == head) break;

int condition = 0;
if (field == "id") condition = curr->music_id > nxt->music_id;
else if (field == "title") condition = curr->title > nxt->title;
else if (field == "duration") condition = curr->time_duration > nxt->time_duration;

if (condition) {
// Swap data
int tempId = curr->music_id;
string tempTitle = curr->title;
float tempDur = curr->time_duration;

curr->music_id = nxt->music_id;
curr->title = nxt->title;
curr->time_duration = nxt->time_duration;

nxt->music_id = tempId;
nxt->title = tempTitle;
nxt->time_duration = tempDur;

swapped = 1;
}
curr = curr->next;
} while (curr->next != head);
} while (swapped == 1);
}

// Play in looping fashion
void playLoop(int rounds) {
if (!head) {
cout << "Playlist empty.\n";
return;
}

for (int r = 0; r < rounds; r++) {
Music* temp = head;
do {
cout << "Playing: " << temp->music_id << " | "
<< temp->title << " | " << temp->time_duration << " mins\n";
temp = temp->next;
} while (temp != head);
cout << "---- Loop " << (r+1) << " finished ----\n";
}
}

// Display playlist
void display() {
if (!head) {
cout << "Playlist empty.\n";
return;
}
Music* temp = head;
do {
cout << temp->music_id << " | " << temp->title
<< " | " << temp->time_duration << " mins\n";
temp = temp->next;
} while (temp != head);
}
};

int main() {
Playlist pl;
int choice;

do {
cout << "\n====== PLAYLIST MENU ======\n";
cout << "1. Insert Song\n";
cout << "2. Delete Song\n";
cout << "3. Sort Playlist\n";
cout << "4. Display Playlist\n";
cout << "5. Play in Loop\n";
cout << "0. Exit\n";
cout << "Enter choice: ";
cin >> choice;

if (choice == 1) {
int id, pos;
string title;
float duration;
cout << "Enter Song ID: ";
cin >> id;
cout << "Enter Title: ";
cin.ignore(); // to handle newline
getline(cin, title);
cout << "Enter Duration (mins): ";
cin >> duration;
cout << "Enter Position: ";
cin >> pos;
pl.insertSong(id, title, duration, pos);
}
else if (choice == 2) {
int id;
cout << "Enter Song ID to delete: ";
cin >> id;
pl.deleteSong(id);
}
else if (choice == 3) {
string field;
cout << "Sort by (id/title/duration): ";
cin >> field;
pl.sortBy(field);
}
else if (choice == 4) {
pl.display();
}
else if (choice == 5) {
int rounds;
cout << "Enter number of loops: ";
cin >> rounds;
pl.playLoop(rounds);
}
else if (choice == 0) {
cout << "Exiting...\n";
}
else {
cout << "Invalid choice!\n";
}

} while (choice != 0);

return 0;
}