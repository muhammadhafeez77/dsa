#include "TreePrinter.hpp"
#include <iostream>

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

  Node *clear(Node *tree);
  void preOrderTraversal(Node *tree);
  void inOrderTraversal(Node *tree);
  void postOrderTraversal(Node *tree);
  void insert();
  int max(Node *tree);
  int min(Node *tree);
  int search(Node *tree, int val);

public:
  BinarySearchTree() { root = nullptr; }
  ~BinarySearchTree() { root = clear(root); }
  void clear() { root = clear(root); }
  void preOrderTraversal() { preOrderTraversal(root); }
  void inOrderTraversal() { inOrderTraversal(root); }
  void postOrderTraversal() { postOrderTraversal(root); }
  void display() { TreePrinter<Node>::print(root); }
  void insert(int count) { insert(); }
  int max()
  {
    int temp = max(root);
    return temp;
  }
  int min()
  {
    int temp = min(root);
    return temp;
  }
  int search(int val)
  {

    int temp = search(root, val);
    return temp;
  }
};

int main()
{
  BinarySearchTree tree;
  tree.insert(2);
  tree.display();
  cout << "\nPre-Order  :  \n";
  tree.preOrderTraversal();
  cout << "\n\nIn-Order  : \n";
  tree.inOrderTraversal();
  cout << "\n\nPost-Order  : \n";
  tree.postOrderTraversal();
  cout << "\n\nMaximum  :" << tree.max() << endl;
  cout << "Minimum  :" << tree.min() << endl;
  cout << "\n IF value ( 60 )  exists " << tree.search(60);
}
// bool BinarySearchTree::search(Node *tree, int val)
// {

// }

int BinarySearchTree::max(Node *tree)
{
  if (tree->right == nullptr)
  {
    return tree->data;
  }
  return max(tree->right);
}

int BinarySearchTree::min(Node *tree)

{
  if (tree->right == nullptr && tree->left == nullptr)
  {
    return tree->data;
  }
  return min(tree->left);
}

BinarySearchTree::Node *BinarySearchTree::clear(Node *tree)
{
  if (tree == nullptr)
  {
    return tree;
  }

  clear(tree->left);
  clear(tree->right);

  delete tree;
  tree = nullptr;
  return tree;
}

void BinarySearchTree::preOrderTraversal(Node *tree)
{
  if (tree == nullptr)
  {
    return;
  }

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

  postOrderTraversal(tree->left);
  postOrderTraversal(tree->right);
  cout << tree->data << " ";
}

void BinarySearchTree::insert()
{
  int val[] = {50, 30, 70, 20, 40, 60, 80};
  // smaller = left , bigger = right

  root = new Node(val[0]);
  root->left = new Node(val[1]);
  root->right = new Node(val[2]);
  root->left->left = new Node(val[3]);
  root->left->right = new Node(val[4]);
  root->right->left = new Node(val[5]);
  root->right->right = new Node(val[6]);
  root->right->right->left = new Node(75);
}
int BinarySearchTree::search(Node *tree, int val)
{
  int holder = tree->data;
  cout << tree->data;
  if (tree == nullptr)
  {
    return -1;
  }
  if (holder == val)
  {
    cout << "Found value";
    return 1;
  }

  else if (holder < val)
  {
    return search(tree->right, val);
  }

  else if (holder > val)
  {
    return search(tree->left, val);
  }

  return -1;
}
