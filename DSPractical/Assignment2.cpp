
#include <iostream>
#include <string>
using namespace std;

struct Product 
{
    int productId;
    string name;
    string manufacturer;
    double price;
    double qualityRating;  // out of 5

    void display() {
        cout << "ID: " << productId 
             << "        | Name: " << name 
             << " | Manufacturer: " << manufacturer 
             << " | Price: " << price 
             << " | Quality: " << qualityRating << endl;
    }
};

//  Sort by productId (Increasing)
void bubbleSortById(Product products[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (products[j].productId > products[j + 1].productId) {
                swap(products[j], products[j + 1]);
            }
        }
    }
}

//  Sort by price (Increasing)
void selectionSortByPrice(Product products[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (products[j].price < products[minIndex].price) {
                minIndex = j;
            }
        }
        swap(products[i], products[minIndex]);
    }
}

//  Sort by qualityRating (Decreasing)
void insertionSortByQuality(Product products[], int n) {
    for (int i = 1; i < n; i++) {
        Product key = products[i];
        int j = i - 1;
        while (j >= 0 && products[j].qualityRating < key.qualityRating) {
            products[j + 1] = products[j];
            j--;
        }
        products[j + 1] = key;
    }
}

// Display products array
void displayProducts(Product products[], int n) {
    for (int i = 0; i < n; i++) {
        products[i].display();
    }
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of products: ";
    while (!(cin >> n) || n <= 0) {
        cout << "Invalid input. Please enter a positive number of products: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore();  // to consume leftover newline

    Product* products = new Product[n];

    for (int i = 0; i < n; i++) {
        cout << "\nEnter details for Product " << (i + 1) << ":\n";

        // Product ID
        while (true) {
            cout << "Product ID (positive number): ";
            if (cin >> products[i].productId && products[i].productId > 0) {
                break;
            } else {
                cout << "Invalid ID. Try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }
        cin.ignore();

        // Product Name
        cout << "Name: ";
        getline(cin, products[i].name);

        // Manufacturer
        cout << "Manufacturer: ";
        getline(cin, products[i].manufacturer);

        // Price
        while (true) {
            cout << "Price (greater than 0): ";
            if (cin >> products[i].price && products[i].price > 0) {
                break;
            } else {
                cout << "Invalid price. Try again.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }

        // Quality Rating
        while (true) {
            cout << "Quality Rating: ";
            if (cin >> products[i].qualityRating &&
                products[i].qualityRating >= 0.0 &&
                products[i].qualityRating <= 5.0) {
                break;
            } else {
                cout << "Invalid rating. Must be between 0.0 and 5.0.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }
        cin.ignore(); 
    }

    cout << "\nOriginal Product List:\n";
    displayProducts(products, n);

    // Bubble Sort
    bubbleSortById(products, n);
    cout << "Sorted by Product ID (Increasing) using Bubble Sort:\n";
    displayProducts(products, n);

    //  Selection Sort
    selectionSortByPrice(products, n);
    cout << "Sorted by Product Price (Increasing) using Selection Sort:\n";
    displayProducts(products, n);

    //  Insertion Sort (Decreasing)
    insertionSortByQuality(products, n);
    cout << "Sorted by Quality Rating (Decreasing) using Insertion Sort:\n";
    displayProducts(products, n);

    delete[] products;
    return 0;
}
