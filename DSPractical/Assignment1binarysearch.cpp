#include <iostream>
#include <string>
using namespace std;

struct Item {
    string name;
    float price;
};


int linearSearch(Item items[], int n, string itemName) {
    for (int i = 0; i < n; i++) {
        if (items[i].name == itemName)
            return i;
    }
    return -1;
}


int binarySearch(Item items[], int n, string itemName) {
    int left = 0, right = n - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (items[mid].name == itemName)
            return mid;
        else if (items[mid].name < itemName)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

void sortItems(Item items[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (items[j].name > items[j + 1].name) {
                Item temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n;
    cout << "Enter number of items: ";
    cin >> n;
    
    Item items[n];
    cout << "Enter item name and price:\n";
    for (int i = 0; i < n; i++) {
        cout << "Item " << i + 1 << ": ";
        cin >> items[i].name >> items[i].price;
    }
    
    string searchItem;
    cout << "\nEnter item to search: ";
    cin >> searchItem;
    
    
    int result = linearSearch(items, n, searchItem);
    if (result != -1)
        cout << "Linear Search: Found at index " << result 
             << " with price: $" << items[result].price << endl;
    else
        cout << "Linear Search: Item not found\n";
    
    
    sortItems(items, n);
    cout << "\nAfter sorting items...\n";
    result = binarySearch(items, n, searchItem);
    if (result != -1)
        cout << "Binary Search: Found at index " << result 
             << " with price: $" << items[result].price << endl;
    else
        cout << "Binary Search: Item not found\n";
    
    return 0;
}

