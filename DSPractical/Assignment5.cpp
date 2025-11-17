#include <iostream>
using namespace std;

class Page {
private:
    int page_id;
    Page* prev;
    Page* next;

public:
    Page(int id) : page_id(id), prev(nullptr), next(nullptr) {}

    int getPageId() const { return page_id; }
    Page* getPrev() const { return prev; }
    Page* getNext() const { return next; }
    void setPrev(Page* p) { prev = p; }
    void setNext(Page* n) { next = n; }
};

class BrowserHistory {
private:
    Page* head;
    Page* tail;
    Page* current;

public:
    BrowserHistory() : head(nullptr), tail(nullptr), current(nullptr) {}

    ~BrowserHistory() {
        Page* temp = head;
        while (temp) {
            Page* next = temp->getNext();
            delete temp;
            temp = next;
        }
    }

    void visitPage(int page_id) {
        if (current && current != tail) {
            Page* temp = current->getNext();
            while (temp) {
                Page* next = temp->getNext();
                delete temp;
                temp = next;
            }
            current->setNext(nullptr);
            tail = current;
        }

        Page* newPage = new Page(page_id);

        if (!head) {
            head = tail = current = newPage;
        } else {
            tail->setNext(newPage);
            newPage->setPrev(tail);
            tail = newPage;
            current = newPage;
        }
        cout << "Visited page: " << page_id << endl;
    }

    void back() {
        if (!current || !current->getPrev()) {
            cout << "No previous page." << endl;
            return;
        }
        current = current->getPrev();
        cout << "Moved back to page: " << current->getPageId() << endl;
    }

    void forward() {
        if (!current || !current->getNext()) {
            cout << "No forward page." << endl;
            return;
        }
        current = current->getNext();
        cout << "Moved forward to page: " << current->getPageId() << endl;
    }

    void addPage(int page_id) {
        visitPage(page_id);
    }

    void deletePage(int page_id) {
        Page* temp = head;
        while (temp) {
            if (temp->getPageId() == page_id) {
                if (temp->getPrev()) temp->getPrev()->setNext(temp->getNext());
                else head = temp->getNext();

                if (temp->getNext()) temp->getNext()->setPrev(temp->getPrev());
                else tail = temp->getPrev();

                if (temp == current) {
                    if (temp->getNext()) current = temp->getNext();
                    else if (temp->getPrev()) current = temp->getPrev();
                    else current = nullptr;
                }

                delete temp;
                cout << "Deleted page: " << page_id << endl;
                return;
            }
            temp = temp->getNext();
        }
        cout << "Page " << page_id << " not found." << endl;
    }

    void currentPage() {
        if (!current) {
            cout << "No current page." << endl;
        } else {
            cout << "Current page: " << current->getPageId() << endl;
        }
    }

    void showHistory() {
        if (!head) {
            cout << "No history available." << endl;
            return;
        }
        cout << "Browser History:\n";
        Page* temp = head;
        while (temp) {
            cout << "Page ID: " << temp->getPageId() << endl;
            temp = temp->getNext();
        }
    }
};

void printMenu() {
    cout << "\n--- Browser History Menu ---\n"
         << "1. Visit a page\n"
         << "2. Go back\n"
         << "3. Go forward\n"
         << "4. Add a new page\n"
         << "5. Delete a page\n"
         << "6. Show current page\n"
         << "7. Show full history\n"
         << "8. Exit\n"
         << "Enter your choice: ";
}

int main() {
    BrowserHistory browser;
    int choice, page_id;

    while (true) {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter page ID to visit: ";
                cin >> page_id;
                browser.visitPage(page_id);
                break;
            case 2:
                browser.back();
                break;
            case 3:
                browser.forward();
                break;
            case 4:
                cout << "Enter page ID to add: ";
                cin >> page_id;
                browser.addPage(page_id);
                break;
            case 5:
                cout << "Enter page ID to delete: ";
                cin >> page_id;
                browser.deletePage(page_id);
                break;
            case 6:
                browser.currentPage();
                break;
            case 7:
                browser.showHistory();
                break;
            case 8:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Try again." << endl;
        }
    }
}

