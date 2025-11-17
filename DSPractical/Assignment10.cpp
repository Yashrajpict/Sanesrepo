#include <iostream>
#include <string>
using namespace std;

class FileSystem {
public:
    struct Node {
        string name;
        bool isFile;
        Node* left;  // first child
        Node* right; // next sibling
        Node(string n, bool file) : name(n), isFile(file), left(nullptr), right(nullptr) {}
    };

    Node* root;

    void displayRec(Node* node, int indent) {
        if (!node) return;
        for (int i = 0; i < indent; i++) cout << "    ";
        cout << (node->isFile ? "File: " : "Folder: ") << node->name << endl;
        displayRec(node->left, indent + 1);
        displayRec(node->right, indent);
    }

    Node* addChild(Node* folderNode, string name, bool isFile) {
        if (!folderNode || folderNode->isFile) {
            cout << "Cannot add child to a file or null node." << endl;
            return nullptr;
        }
        Node* newNode = new Node(name, isFile);
        if (!folderNode->left) {
            folderNode->left = newNode;
        } else {
            Node* temp = folderNode->left;
            while (temp->right) temp = temp->right;
            temp->right = newNode;
        }
        return newNode;
    }

    Node* findFolder(Node* node, const string& folderName) {
        if (!node) return nullptr;
        if (!node->isFile && node->name == folderName)
            return node;
        Node* found = findFolder(node->left, folderName);
        if (found) return found;
        return findFolder(node->right, folderName);
    }

public:
    FileSystem() {
        root = new Node("root", false);
    }

    Node* getRoot() {
        return root;
    }

    void display() {
        displayRec(root, 0);
    }

    Node* addFile(Node* folder, string filename) {
        return addChild(folder, filename, true);
    }

    Node* addFolder(Node* folder, string foldername) {
        return addChild(folder, foldername, false);
    }

    Node* findFolderByName(const string& folderName) {
        return findFolder(root, folderName);
    }
};

int main() {
    FileSystem fs;
    string command;

    cout << "File system initialized with root folder.\n";

    while (true) {
        cout << "\nOptions:\n"
             << "1. Add Folder\n"
             << "2. Add File\n"
             << "3. Display File System\n"
             << "4. Exit\n"
             << "Enter your choice: ";
        int choice; cin >> choice;

        if (choice == 1 || choice == 2) {
            string parentFolder, name;
            cout << "Enter parent folder name (case sensitive): ";
            cin >> parentFolder;
            FileSystem::Node* parentNode = fs.findFolderByName(parentFolder);
            if (!parentNode) {
                cout << "Folder not found!\n";
                continue;
            }

            cout << "Enter " << (choice == 1 ? "folder" : "file") << " name: ";
            cin >> name;

            if (choice == 1)
                fs.addFolder(parentNode, name);
            else
                fs.addFile(parentNode, name);

            cout << (choice == 1 ? "Folder" : "File") << " added.\n";
        }
        else if (choice == 3) {
            cout << "File System Hierarchy:\n";
            fs.display();
        }
        else if (choice == 4) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}

