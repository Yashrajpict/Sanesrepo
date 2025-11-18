#include <iostream>
using namespace std;

class Queue {
int arr[20];
int front, rear, size;

public:
Queue(int n) {
size = n;
front = -1;
rear = -1;
}

bool isFull() {
return ((front == 0 && rear == size - 1) || (front == rear + 1));
}

bool isEmpty() {
return (front == -1);
}

void insertFront(int x) {
if (isFull()) {
cout << "Queue Overflow.Cannot add order " << x << endl;
return;
}
if (front == -1) { // first element
front = rear = 0;
} else if (front == 0) {
front = size - 1;
} else {
front--;
}
arr[front] = x;
cout << "Order " << x << " added at FRONT." << endl;
}

void insertRear(int x) {
if (isFull()) {
cout << "Queue Overflow! Cannot add order " << x << endl;
return;
}
if (front == -1) { // first element
front = rear = 0;
} else if (rear == size - 1) {
rear = 0;
} else {
rear++;
}
arr[rear] = x;
cout << "Order " << x << " added at REAR." << endl;
}

void deleteFront() {
if (isEmpty()) {
cout << "Queue Underflow! No orders to process." << endl;
return;
}
cout << "Order " << arr[front] << " processed from FRONT." << endl;

if (front == rear) { // only one element
front = rear = -1;
} else if (front == size - 1) {
front = 0;
} else {
front++;
}
}

void deleteRear() {
if (isEmpty()) {
cout << "Queue Underflow! No orders to process." << endl;
return;
}
cout << "Order " << arr[rear] << " processed from REAR." << endl;

if (front == rear) { // only one element
front = rear = -1;
} else if (rear == 0) {
rear = size - 1;
} else {
rear--;
}
}

void display() {
if (isEmpty()) {
cout << "No orders pending." << endl;
return;
}
cout << "Pending Orders: ";
int i = front;
while (true) {
cout << arr[i] << " ";
if (i == rear) break;
i = (i + 1) % size;
}
cout << endl;
}
};

int main() {
int n, choice, order;
cout << "Enter maximum number of orders the system can handle: ";
cin >> n;

Queue dq(n);

while (true) {
cout << "\n--- Pizza Parlor Order System ---\n";
cout << "1. Add Order at Front\n";
cout << "2. Add Order at Rear\n";
cout << "3. Process Order from Front\n";
cout << "4. Process Order from Rear\n";
cout << "5. Display Orders\n";
cout << "6. Exit\n";
cout << "Enter choice: ";
cin >> choice;

switch (choice) {
case 1:
cout << "Enter order number: ";
cin >> order;
dq.insertFront(order);
break;
case 2:
cout << "Enter order number: ";
cin >> order;
dq.insertRear(order);
break;
case 3:
dq.deleteFront();
break;
case 4:
dq.deleteRear();
break;
case 5:
dq.display();
break;
case 6:
return 0;
default:
cout << "Invalid choice. Try again." << endl;
}
}
}