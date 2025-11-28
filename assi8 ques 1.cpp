#include <iostream>
#include <climits>
using namespace std;

struct Node {
    int val;
    Node *left;
    Node *right;

    Node(int v) {
        val = v;
        left = NULL;
        right = NULL;
    }
};

Node* insertNode(Node* root, int key) {
    if (root == NULL)
        return new Node(key);

    if (key < root->val)
        root->left = insertNode(root->left, key);
    else if (key > root->val)
        root->right = insertNode(root->right, key);

    return root;
}

void preorder(Node* r) {
    if (r == NULL) return;
    cout << r->val << " ";
    preorder(r->left);
    preorder(r->right);
}

void inorder(Node* r) {
    if (r == NULL) return;
    inorder(r->left);
    cout << r->val << " ";
    inorder(r->right);
}

void postorder(Node* r) {
    if (r == NULL) return;
    postorder(r->left);
    postorder(r->right);
    cout << r->val << " ";
}

Node* searchRec(Node* root, int key) {
    if (root == NULL || root->val == key) return root;
    if (key < root->val) return searchRec(root->left, key);
    return searchRec(root->right, key);
}

Node* searchIter(Node* root, int key) {
    Node* cur = root;
    while (cur != NULL) {
        if (cur->val == key) return cur;
        if (key < cur->val) cur = cur->left;
        else cur = cur->right;
    }
    return NULL;
}

Node* findMin(Node* root) {
    while (root != NULL && root->left != NULL)
        root = root->left;
    return root;
}

Node* findMax(Node* root) {
    while (root != NULL && root->right != NULL)
        root = root->right;
    return root;
}

Node* inorderSuccessor(Node* root, int key) {
    Node* target = searchIter(root, key);
    if (target == NULL) return NULL;

    if (target->right != NULL)
        return findMin(target->right);

    Node* succ = NULL;
    Node* cur = root;

    while (cur != NULL) {
        if (key < cur->val) { succ = cur; cur = cur->left; }
        else if (key > cur->val) cur = cur->right;
        else break;
    }
    return succ;
}

Node* inorderPredecessor(Node* root, int key) {
    Node* target = searchIter(root, key);
    if (target == NULL) return NULL;

    if (target->left != NULL)
        return findMax(target->left);

    Node* pred = NULL;
    Node* cur = root;

    while (cur != NULL) {
        if (key > cur->val) { pred = cur; cur = cur->right; }
        else if (key < cur->val) cur = cur->left;
        else break;
    }
    return pred;
}

Node* deleteNode(Node* root, int key) {
    if (root == NULL) return root;

    if (key < root->val)
        root->left = deleteNode(root->left, key);
    else if (key > root->val)
        root->right = deleteNode(root->right, key);
    else {
        if (root->left == NULL && root->right == NULL) {
            delete root;
            return NULL;
        }
        else if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* succ = findMin(root->right);
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
    }
    return root;
}

int maxDepth(Node* root) {
    if (root == NULL) return 0;
    int l = maxDepth(root->left);
    int r = maxDepth(root->right);
    return (l > r ? l : r) + 1;
}

int minDepth(Node* root) {
    if (root == NULL) return 0;
    int l = minDepth(root->left);
    int r = minDepth(root->right);
    return (l < r ? l : r) + 1;
}

bool isBSTUtil(Node* root, int minV, int maxV) {
    if (root == NULL) return true;
    if (root->val <= minV || root->val >= maxV) return false;
    return isBSTUtil(root->left, minV, root->val) &&
           isBSTUtil(root->right, root->val, maxV);
}

bool isBST(Node* root) {
    return isBSTUtil(root, INT_MIN, INT_MAX);
}

int main() {
    Node* root = NULL;

    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++)
        root = insertNode(root, values[i]);

    cout << "Inorder: ";
    inorder(root);
    cout << endl;

    cout << "Min: " << findMin(root)->val << endl;
    cout << "Max: " << findMax(root)->val << endl;

    cout << "Is BST? " << (isBST(root) ? "Yes" : "No") << endl;

    return 0;
}

