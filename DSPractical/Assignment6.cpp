#include <iostream>
using namespace std;

struct Seat {
    int seatNo;
    bool booked;
    Seat* next;
    Seat* prev;
};

class Theater {
    int rows, seats;
    Seat** head; // array of head pointers

public:
    Theater(int m, int n) {
        rows = m;
        seats = n;
        head = new Seat*[rows];
        for (int i = 0; i < rows; i++)
            head[i] = nullptr;
        createTheater();
    }

    void createTheater() {
        for (int i = 0; i < rows; i++) {
            Seat* prevSeat = nullptr;
            for (int j = 1; j <= seats; j++) {
                Seat* newSeat = new Seat{j, false, nullptr, nullptr};
                if (!head[i]) {
                    head[i] = newSeat;
                    prevSeat = newSeat;
                } else {
                    prevSeat->next = newSeat;
                    newSeat->prev = prevSeat;
                    prevSeat = newSeat;
                }
            }
            // make it circular
            prevSeat->next = head[i];
            head[i]->prev = prevSeat;
        }
    }

    void initialBooking() {
        int count;
        cout << "Enter number of seats to mark as initially booked: ";
        cin >> count;
        for (int k = 0; k < count; k++) {
            int r, s;
            cout << "Enter row and seat number to book: ";
            cin >> r >> s;
            bookSeat(r, s, true);
        }
    }

    void displayAvailable() {
        cout << "\nAvailable Seats:\n";
        for (int i = 0; i < rows; i++) {
            cout << "Row " << (i + 1) << ": ";
            Seat* temp = head[i];
            for (int j = 0; j < seats; j++) {
                if (!temp->booked)
                    cout << temp->seatNo << " ";
                temp = temp->next;
            }
            cout << endl;
        }
    }

    void bookSeat(int row, int seatNo, bool initial = false) {
        if (row < 1 || row > rows) {
            cout << "Invalid row!\n";
            return;
        }
        Seat* temp = head[row - 1];
        for (int i = 1; i <= seats; i++) {
            if (temp->seatNo == seatNo) {
                if (temp->booked) {
                    if (!initial) cout << "Seat already booked!\n";
                } else {
                    temp->booked = true;
                    if (!initial)
                        cout << "Seat " << seatNo << " in Row " << row << " booked successfully!\n";
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Invalid seat number!\n";
    }

    void cancelSeat(int row, int seatNo) {
        if (row < 1 || row > rows) {
            cout << "Invalid row!\n";
            return;
        }
        Seat* temp = head[row - 1];
        for (int i = 1; i <= seats; i++) {
            if (temp->seatNo == seatNo) {
                if (!temp->booked) {
                    cout << "Seat is not booked!\n";
                } else {
                    temp->booked = false;
                    cout << "Booking of Seat " << seatNo << " in Row " << row << " cancelled.\n";
                }
                return;
            }
            temp = temp->next;
        }
        cout << "Invalid seat number!\n";
    }
};

int main() {
    int M, N;
    cout << "Enter number of rows: ";
    cin >> M;
    cout << "Enter number of seats per row: ";
    cin >> N;

    Theater t(M, N);
    t.initialBooking();  // user-defined initial booking

    int choice;
    do {
        cout << "\n--- Theater Ticket Booking ---\n";
        cout << "1. Show Available Seats\n";
        cout << "2. Book a Seat\n";
        cout << "3. Cancel a Seat\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            t.displayAvailable();
        } else if (choice == 2) {
            int r, s;
            cout << "Enter row and seat number to book: ";
            cin >> r >> s;
            t.bookSeat(r, s);
        } else if (choice == 3) {
            int r, s;
            cout << "Enter row and seat number to cancel: ";
            cin >> r >> s;
            t.cancelSeat(r, s);
        }
    } while (choice != 0);

    return 0;
}
