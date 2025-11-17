#include <iostream>
#include <queue>
#include <stack>
using namespace std;

class BST {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insertRec(Node* root, int val) {
        if (!root) return new Node(val);
        if (val < root->data) root->left = insertRec(root->left, val);
        else if (val > root->data) root->right = insertRec(root->right, val);
        return root;
    }

    void preorderRec(Node* root) {
        if (!root) return;
        cout << root->data << " ";
        preorderRec(root->left);
        preorderRec(root->right);
    }

    void inorderRec(Node* root) {
        if (!root) return;
        inorderRec(root->left);
        cout << root->data << " ";
        inorderRec(root->right);
    }

    void postorderRec(Node* root) {
        if (!root) return;
        postorderRec(root->left);
        postorderRec(root->right);
        cout << root->data << " ";
    }

    int heightRec(Node* root) {
        if (!root) return 0;
        return max(heightRec(root->left), heightRec(root->right)) + 1;
    }

    int minValueRec(Node* root) {
        if (!root) throw runtime_error("Tree is empty");
        Node* curr = root;
        while (curr->left) curr = curr->left;
        return curr->data;
    }

    void swapRec(Node* root) {
        if (!root) return;
        swap(root->left, root->right);
        swapRec(root->left);
        swapRec(root->right);
    }

    bool searchRec(Node* root, int val) {
        if (!root) return false;
        if (root->data == val) return true;
        if (val < root->data) return searchRec(root->left, val);
        else return searchRec(root->right, val);
    }

public:
    BST() : root(nullptr) {}

    void insert(int val) {
        root = insertRec(root, val);
    }

    void preorder() {
        cout << "Preorder: ";
        preorderRec(root);
        cout << "\n";
    }

    void inorder() {
        cout << "Inorder: ";
        inorderRec(root);
        cout << "\n";
    }

    void postorder() {
        cout << "Postorder: ";
        postorderRec(root);
        cout << "\n";
    }

    void bfs() {
        cout << "BFS: ";
        if (!root) return;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* curr = q.front(); q.pop();
            cout << curr->data << " ";
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        cout << "\n";
    }

    void dfs() {
        cout << "DFS: ";
        if (!root) return;
        stack<Node*> s;
        s.push(root);
        while (!s.empty()) {
            Node* curr = s.top(); s.pop();
            cout << curr->data << " ";
            if (curr->right) s.push(curr->right);
            if (curr->left) s.push(curr->left);
        }
        cout << "\n";
    }

    int longestPath() {
        return heightRec(root);
    }

    int minValue() {
        return minValueRec(root);
    }

    void swapLeftRight() {
        swapRec(root);
    }

    bool search(int val) {
        return searchRec(root, val);
    }
};

int main() {
    BST bst;
    int n, val;

    cout << "Enter number of nodes to insert in BST: ";
    cin >> n;
    cout << "Enter " << n << " integer values:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> val;
        bst.insert(val);
    }

    int choice;
    do {
        cout << "\nMenu:\n"
             << "1. Display Preorder\n"
             << "2. Display Inorder\n"
             << "3. Display Postorder\n"
             << "4. Display BFS\n"
             << "5. Display DFS\n"
             << "6. Find number of nodes in longest path from root\n"
             << "7. Find minimum data value\n"
             << "8. Swap left and right pointers (mirror tree)\n"
             << "9. Search for a value\n"
             << "0. Exit\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: bst.preorder(); break;
            case 2: bst.inorder(); break;
            case 3: bst.postorder(); break;
            case 4: bst.bfs(); break;
            case 5: bst.dfs(); break;
            case 6:
                cout << "Number of nodes in longest path: " << bst.longestPath() << "\n";
                break;
            case 7:
                try {
                    cout << "Minimum data value in tree: " << bst.minValue() << "\n";
                } catch (const exception& e) {
                    cout << e.what() << "\n";
                }
                break;
            case 8:
                bst.swapLeftRight();
                cout << "Tree mirrored (left and right pointers swapped).\n";
                break;
            case 9:
                cout << "Enter value to search: ";
                cin >> val;
                if (bst.search(val)) cout << val << " found in the tree.\n";
                else cout << val << " not found in the tree.\n";
                break;
            case 0:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}



