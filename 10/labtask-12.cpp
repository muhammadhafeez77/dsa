#include <iostream>
#include "TreePrinter.hpp"
using namespace std;

int array[20];

class AVLTree
{
private:
    struct Node
    {
        int data;
        int height;
        Node *left;
        Node *right;

        // A newly created node is a leaf, so its height is 0
        Node(int val) : data(val), height(0), left(nullptr), right(nullptr) {}
    };

    Node *root;

    Node *insert(Node *tree, int val);
    Node *remove(Node *tree, int val);
    int findMin(Node *tree);
    Node *clear(Node *tree);

    int getHeight(Node *tree);
    int calcHeight(Node *tree);
    void updateHeight(Node *tree);
    int calcBalanceFactor(Node *tree);
    Node *balanceTree(Node *tree);
    Node *rotateRight(Node *tree);
    Node *rotateLeft(Node *tree);
    int ifbalanced(Node *tree)
    {

        if (tree == nullptr)
        {
            return -1;
        }

        ifbalanced(tree->left);

        static int balanceFactor_left = calcBalanceFactor(tree);

        if (balanceFactor_left >= -2 || balanceFactor_left <= 2)
        {
            return (tree->data);
        }

        ifbalanced(tree->right);
        static int balanceFactor_right = calcBalanceFactor(tree);
        if (balanceFactor_right >= -2 || balanceFactor_right <= 2)
        {
            return (tree->data);
        }

        return 1;
    };

    int height(Node *tree, int q, int w)
    {
        // Base case: Empty subtree has height 0
        if (tree == nullptr)
        {
            return 0;
        }

        // Calculate left and right subtree heights
        int leftHeight = height(tree->left, 0, 0);
        int rightHeight = height(tree->right, 0, 0);

        // Return the greater height + 1 for current node
        return 1 + max(leftHeight, rightHeight);
    };

public:
    AVLTree() { root = nullptr; }
    ~AVLTree() { root = clear(root); }
    void insert(int val) { root = insert(root, val); }
    void remove(int val) { root = remove(root, val); }
    void clear() { root = clear(root); }
    void display() { TreePrinter<Node>::print(root); }
    void preOrderTraversal(Node *tree)
    {
        if (tree == nullptr)
        {
            return;
        }

        cout << tree->data << " ";
        preOrderTraversal(tree->left);
        height(root, 0, 0);
        preOrderTraversal(tree->right);
        height(root, 0, 0);
    }
    int ifbalanced()
    {
        Node *checker = root;
        TreePrinter<Node>::print(checker);
        return (ifbalanced(checker));
    };

    int height()
    {
        preOrderTraversal(root);
    };
};
//=============================================================================================================
int main()
{

    AVLTree avl1;

    for (int v : {50, 30, 20, 10, 5, 60, 70, 80, 90, 100})
    {
        avl1.insert(v);
    }

    avl1.display();
    cout << "\n\n\n";

    int balanced = avl1.ifbalanced();
    cout << " \n\nThe tree is (-1 = empty / 1 = balanced / value = unbalanced ) = " << balanced << endl;
    cout << "\nHeight: " << avl1.height() << "\n";

    // // Test AVL rebalancing after deletion
    // avl1.remove(100);
    // avl1.remove(90);
    // avl1.remove(30);
    // avl1.display();
}

AVLTree::Node *AVLTree::insert(Node *tree, int val)
{
    if (tree == nullptr)
    {
        return new Node(val);
    }

    if (val == tree->data)
    {
        cout << "Duplicates not allowed" << endl;
        return tree;
    }

    // Perform ordinary BST insertion
    if (val < tree->data)
    {
        tree->left = insert(tree->left, val);
    }
    else
    {
        tree->right = insert(tree->right, val);
    }

    // // Update the height because the subtree may have grown
    // updateHeight(tree);

    // // Restore the AVL balance property. The returned pointer may refer to a new subtree root after rotation
    // tree = balanceTree(tree);

    return tree;
}

AVLTree::Node *AVLTree::remove(Node *tree, int val)
{
    if (tree == nullptr)
    {
        return tree;
    }

    // Perform ordinary BST deletion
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
        if (!tree->left && !tree->right)
        {
            delete tree;
            return nullptr;
        }

        if (!tree->left)
        {
            Node *removalNode = tree;
            tree = tree->right;

            delete removalNode;
        }

        else if (!tree->right)
        {
            Node *removalNode = tree;
            tree = tree->left;

            delete removalNode;
        }

        else
        {
            int successor = findMin(tree->right);
            tree->data = successor;

            tree->right = remove(tree->right, successor);
        }
    }

    // Update the height because deletion may have reduced a subtree's height
    updateHeight(tree);

    // Restore AVL balance. Deletion can require rebalancing at multiple ancestors
    tree = balanceTree(tree);

    return tree;
}

int AVLTree::findMin(Node *tree)
{
    while (tree->left)
    {
        tree = tree->left;
    }

    return tree->data;
}

void AVLTree::updateHeight(Node *tree)
{
    if (tree == nullptr)
    {
        return;
    }

    // Recalculate the height using the stored heights of the children
    tree->height = calcHeight(tree);
}

int AVLTree::calcHeight(Node *tree)
{
    if (tree == nullptr)
    {
        // An empty subtree has height -1
        return -1;
    }

    int leftHeight = getHeight(tree->left);
    int rightHeight = getHeight(tree->right);

    // Height = 1 + the greater of the two child heights.
    int maxChildHeight = (leftHeight > rightHeight) ? leftHeight : rightHeight;

    return 1 + maxChildHeight;
}

AVLTree::Node *AVLTree::balanceTree(Node *tree)
{
    if (tree == nullptr)
    {
        return tree;
    }

    // A node is unbalanced when its balance factor is +2 or -2
    int balanceFactor = calcBalanceFactor(tree);

    if (balanceFactor == 2) // Left-heavy subtree
    {
        int leftChildBalanceFactor = calcBalanceFactor(tree->left);

        // A child balance factor of 0 can occur during deletion only
        if (leftChildBalanceFactor == 1 || leftChildBalanceFactor == 0)
        {
            // Left-Left case: a single right rotation
            tree = rotateRight(tree);
        }
        else if (leftChildBalanceFactor == -1)
        {
            // Left-Right case: rotate the left child left then rotate the unbalanced node right
            tree->left = rotateLeft(tree->left);
            tree = rotateRight(tree);
        }
    }
    else if (balanceFactor == -2) // Right-heavy subtree
    {
        int rightChildBalanceFactor = calcBalanceFactor(tree->right);

        // A child balance factor of 0 can occur during deletion only
        if (rightChildBalanceFactor == -1 || rightChildBalanceFactor == 0)
        {
            // Right-Right case: a single left rotation
            tree = rotateLeft(tree);
        }
        else if (rightChildBalanceFactor == 1)
        {
            // Right-Left case: rotate the right child right then rotate the unbalanced node left
            tree->right = rotateRight(tree->right);
            tree = rotateLeft(tree);
        }
    }

    return tree;
}

int AVLTree::calcBalanceFactor(Node *tree)
{
    if (tree == nullptr)
    {
        return 0;
    }

    // Balance factor = left subtree height - right subtree height
    return getHeight(tree->left) - getHeight(tree->right);
}

int AVLTree::getHeight(Node *tree)
{
    // Treat an empty subtree as having height -1
    if (tree == nullptr)
    {
        return -1;
    }

    return tree->height;
}

AVLTree::Node *AVLTree::rotateRight(Node *tree)
{
    Node *parent = tree;

    // Promote the left child and move its right subtree to become the old root's left subtree
    tree = parent->left;
    parent->left = tree->right;
    tree->right = parent;

    // Update the old root first because the new root depends on its height
    updateHeight(parent);
    updateHeight(tree);

    return tree;
}

AVLTree::Node *AVLTree::rotateLeft(Node *tree)
{
    Node *parent = tree;

    // Promote the right child and move its left subtree to become the old root's right subtree
    tree = parent->right;
    parent->right = tree->left;
    tree->left = parent;

    // Update the old root first because the new root depends on its height
    updateHeight(parent);
    updateHeight(tree);

    return tree;
}

AVLTree::Node *AVLTree::clear(Node *tree)
{
    if (tree == nullptr)
    {
        return tree;
    }

    clear(tree->left);
    clear(tree->right);

    delete tree;
    return nullptr;
}