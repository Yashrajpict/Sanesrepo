#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    string manufacturer;
    float price;
    float rating;
};

void displayProducts(Product products[], int n) {
    cout << "\nID\tName\t\tManufacturer\tPrice\tRating\n";
    cout << "--------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << products[i].id << "\t" 
             << products[i].name << "\t\t" 
             << products[i].manufacturer << "\t\t"
             << products[i].price << "\t" 
             << products[i].rating << endl;
    }
}


void bubbleSortById(Product products[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (products[j].id > products[j + 1].id) {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}


void selectionSortByPrice(Product products[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (products[j].price < products[minIdx].price) {
                minIdx = j;
            }
        }
        Product temp = products[i];
        products[i] = products[minIdx];
        products[minIdx] = temp;
    }
}


void insertionSortByRating(Product products[], int n) {
    for (int i = 1; i < n; i++) {
        Product key = products[i];
        int j = i - 1;
        
        
        while (j >= 0 && products[j].rating < key.rating) {
            products[j + 1] = products[j];
            j--;
        }
        products[j + 1] = key;
    }
}

int main() {
    int n;
    cout << "Enter number of products: ";
    cin >> n;
    
    Product products[n];
    cout << "Enter product details (id, name, manufacturer, price, rating):\n";
    for (int i = 0; i < n; i++) {
        cin >> products[i].id >> products[i].name 
            >> products[i].manufacturer >> products[i].price 
            >> products[i].rating;
    }
    
    int choice;
    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Sort by Product ID (Bubble Sort)\n";
        cout << "2. Sort by Price (Selection Sort)\n";
        cout << "3. Sort by Rating (Insertion Sort)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                bubbleSortById(products, n);
                cout << "\nSorted by Product ID:";
                displayProducts(products, n);
                break;
            case 2:
                selectionSortByPrice(products, n);
                cout << "\nSorted by Price:";
                displayProducts(products, n);
                break;
            case 3:
                insertionSortByRating(products, n);
                cout << "\nSorted by Rating (Descending):";
                displayProducts(products, n);
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while(choice != 4);
    
    return 0;
}