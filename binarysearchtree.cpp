#include <iostream>
#include "TreePrinter.hpp"

using namespace std;

class BinarySearchTree
{
private:
    struct Node
    {
        int data;
        Node *left;
        Node *right;

        Node(int val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node *root;

    Node *insert(Node *tree, int val);
    Node *remove(Node *tree, int val);
    int findMin(Node *tree);
    Node *clear(Node *tree);
    void preOrderTraversal(Node *tree);
    void inOrderTraversal(Node *tree);
    void postOrderTraversal(Node *tree);

public:
    BinarySearchTree() { root = nullptr; }
    ~BinarySearchTree() { root = clear(root); }

    // Update the root because insertion or deletion may change the subtree's root
    void insert(int val) { root = insert(root, val); }
    void remove(int val) { root = remove(root, val); }
    void clear() { root = clear(root); }

    void preOrderTraversal() { preOrderTraversal(root); }
    void inOrderTraversal() { inOrderTraversal(root); }
    void postOrderTraversal() { postOrderTraversal(root); }
    void display() { TreePrinter<Node>::print(root); }
};

int main()
{
    BinarySearchTree bst;

    for (int v : {100, -50, 250, -75, 0, 12, 1000, 300, -1, 7})
    {
        bst.insert(v);
    }

    bst.display();

    bst.remove(12);
    bst.remove(-50);

    bst.display();
}

BinarySearchTree::Node *BinarySearchTree::insert(Node *tree, int val)
{
    if (tree == nullptr)
    {
        // An empty subtree is the insertion point for a new node
        return new Node(val);
    }

    // Duplicate values are not allowed
    if (val == tree->data)
    {
        cout << "Duplicates not allowed" << endl;
        return tree;
    }

    // Values smaller than a node belong in its left subtree
    if (val < tree->data)
    {
        tree->left = insert(tree->left, val);
    }
    // Larger values belong in its right subtree.
    else
    {
        tree->right = insert(tree->right, val);
    }

    return tree;
}

BinarySearchTree::Node *BinarySearchTree::remove(Node *tree, int val)
{
    if (tree == nullptr)
    {
        // The value was not found in this subtree
        return tree;
    }

    // Use the BST property to search for the value
    if (val < tree->data)
    {
        tree->left = remove(tree->left, val);
    }
    else if (val > tree->data)
    {
        tree->right = remove(tree->right, val);
    }
    else
    {
        // Case 1: The node is a leaf
        if (!tree->left && !tree->right)
        {
            delete tree;
            return nullptr;
        }

        // Case 2: The node has only a right child
        if (!tree->left)
        {
            Node *removalNode = tree;
            tree = tree->right;

            delete removalNode;
        }
        // Case 2: The node has only a left child
        else if (!tree->right)
        {
            Node *removalNode = tree;
            tree = tree->left;

            delete removalNode;
        }
        // Case 3: The node has two children.
        else
        {
            // Replace the node's value with its inorder successor
            int successor = findMin(tree->right);
            tree->data = successor;

            // Remove the original successor node from the right subtree
            tree->right = remove(tree->right, successor);
        }
    }

    return tree;
}

int BinarySearchTree::findMin(Node *tree)
{
    // The leftmost node contains the minimum value in a BST
    while (tree->left)
    {
        tree = tree->left;
    }

    return tree->data;
}

BinarySearchTree::Node *BinarySearchTree::clear(Node *tree)
{
    if (tree == nullptr)
    {
        return nullptr;
    }

    // Delete children before their parent to safely release the entire tree
    clear(tree->left);
    clear(tree->right);

    delete tree;
    return nullptr;
}

void BinarySearchTree::preOrderTraversal(Node *tree)
{
    if (tree == nullptr)
    {
        return;
    }

    // Preorder: Root -> Left -> Right
    cout << tree->data << " ";
    preOrderTraversal(tree->left);
    preOrderTraversal(tree->right);
}

void BinarySearchTree::inOrderTraversal(Node *tree)
{
    if (tree == nullptr)
    {
        return;
    }

    // Inorder: Left -> Root -> Right
    inOrderTraversal(tree->left);
    cout << tree->data << " ";
    inOrderTraversal(tree->right);
}

void BinarySearchTree::postOrderTraversal(Node *tree)
{
    if (tree == nullptr)
    {
        return;
    }

    // Postorder: Left -> Right -> Root
    postOrderTraversal(tree->left);
    postOrderTraversal(tree->right);
    cout << tree->data << " ";
}