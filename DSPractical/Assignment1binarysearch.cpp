
#include<iostream>
using namespace std;

// Function to swap strings and prices
void swap(string &a, string &b, int &x, int &y)
{
    string tempStr = a;
    a = b;
    b = tempStr;

    int tempInt = x;
    x = y;
    y = tempInt;
}

// Bubble Sort for sorting item names and syncing prices
void sortItems(string arr[], int price[], int size)
{
    for (int i = 0; i < size-1; i++) {
        for (int j = 0; j < size-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1], price[j], price[j+1]);
            }
        }
    }
}

// Binary Search for finding item
int binarySearch(string arr[], int size, string target)
{
    int low = 0, high = size - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1; // Not found
}

int main()
{
    string arr[5];
    int price[5];
    string target;
    int i;

    cout << "Enter items in the bill:\n";
    for(i = 0; i < 5; i++)
    {
        cin >> arr[i];
    }

    cout << "Items in the bill are:";
    for(i = 0; i < 5; i++)
    {
        cout << "\n" << arr[i];
    }

    cout << "\nEnter prices of the items:\n";
    for (i = 0; i < 5; i++) {
    do {
        cout << "Enter price of " << arr[i] << ": ";
        cin >> price[i];

        if (price[i] <= 0) {
            cout << "Invalid price. Price must be greater than 0. Please re-enter.\n";
        }
    } while (price[i] <= 0);
}


    cout << "\nPrices of each item are:";
    for(i = 0; i < 5; i++)
    {
        cout << "\n" << price[i];
    }

    // Sort the items before binary search
    sortItems(arr, price, 5);

    cout << "\nEnter item to be searched: ";
    cin >> target;

    int index = binarySearch(arr, 5, target);
    if (index != -1)
    {
        cout << "Required item is found in bill at position: " << index + 1;
        cout << "\nPrice of " << target << " is: " << price[index];
    }
    else
    {
        cout << "Item not found in the bill.";
    }

    return 0;
}
