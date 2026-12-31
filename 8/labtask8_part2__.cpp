
#include <iostream>
using namespace std;
class LinkedList
{
private:
  // Node represents one element of the linked list
  struct Node
  {
    int data;
    Node *next;
    Node(int value) : data(value), next(nullptr) {}
  };
  Node *head; // Points to the first node
  int size;   // Stores the number of elements
  bool isEmpty() { return (head == nullptr); }

  bool isValidIndex(int index) { return (index >= 0 && index < size); }

public:
  LinkedList();
  LinkedList(int value);
  ~LinkedList();
  void add(int value);
  void insert(int index, int value);
  void remove(int index);
  int get(int index);
  void set(int index, int value);
  int getSize();
  void display();
  int odd_value(int condition, int odd);
  bool search(int condition, int value);
  float mean_function(float condition, float mean)
  {
    if (condition == -1)
    {
      cout << mean / getSize() << endl;
      return mean;
    }
    mean = mean + get(condition);
    return mean_function(condition - 1, mean);
  }
};

int main() //          =================================== MAIN
           //          ====================================
{
  LinkedList list;
  list.add(2);
  list.add(3);
  list.add(4);
  list.add(5);
  list.add(7);

  int number_of_odd = list.odd_value(list.getSize() - 1, 0);
  cout << "\n\nODD =  " << number_of_odd << endl;

  cout << "Value Exists == " << list.search(list.getSize() - 1, 10) << endl;

  cout << "Mean of Linked List = ";
  float mean = list.mean_function(list.getSize() - 1, 0);

  list.display();

  return 0;
}

// ODD VALUES
int LinkedList::odd_value(int condition, int odd)
{

  if (condition == -1)
  {
    return odd;
  }

  if (get(condition) % 2 != 0)
  {
    odd++;
  }
  return odd_value(condition - 1, odd);
}
// SEARCH FUNCTION
bool LinkedList::search(int condition, int value)
{
  if (condition == -1)
  {
    return false;
  }
  if (get(condition) == value)
  {
    return true;
  }
  return search(condition - 1, value);
}
//  ============================================================= DEFAULT
//  FUNCTIONS
// Default Constructor
LinkedList::LinkedList()
{
  head = nullptr;
  size = 0;
}
// Parameterized Constructor
LinkedList::LinkedList(int value)
{
  head = new Node(value);
  size = 1;
}

// Destructor
LinkedList::~LinkedList()
{
  // Delete each node one by one
  while (head)
  {
    Node *curr = head; // Save the current node
    head = head->next; // Move to the next node before deleting
    delete curr;
  }
}

// Add element at the end
void LinkedList::add(int value)
{
  Node *newNode = new Node(value);

  if (isEmpty())
  {
    head = newNode;
  }

  else
  {
    Node *curr = head;
    // Traverse to the last node
    while (curr->next)
    {
      curr = curr->next;
    }
    // Link the last node to the new node
    curr->next = newNode;
  }

  size++;
}

// Insert element at a specific index
void LinkedList::insert(int index, int value)
{
  if (index < 0 || index > size)
  {
    cout << "Invalid index." << endl;
    return;
  }

  Node *newNode = new Node(value);
  if (index == 0)
  {
    // New node becomes the first node
    newNode->next = head;
    head = newNode;
  }

  else
  {
    Node *curr = head;
    // Move to the node immediately before the insertion position
    for (int i = 0; i < index - 1; i++)
    {
      curr = curr->next;
    }
    // Connect the new node between curr and the next node
    newNode->next = curr->next;
    curr->next = newNode;
  }

  size++;
}

// Remove element at a specific index
void LinkedList::remove(int index)
{
  if (isEmpty())
  {
    cout << "List is empty." << endl;
    return;
  }

  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return;
  }

  if (index == 0)
  {
    Node *removalNode = head;
    head = head->next;  // Move head to the second node
    delete removalNode; // Delete the old first node
  }

  else
  {
    Node *curr = head;
    // Move to the node immediately before the removal position
    for (int i = 0; i < index - 1; i++)
    {
      curr = curr->next;
    }
    Node *removalNode = curr->next;
    curr->next = removalNode->next; // Skip the node being removed
    delete removalNode;             // Delete the removed node
  }

  size--;
}

// Get element at an index
int LinkedList::get(int index)
{
  if (isEmpty())
  {
    cout << "List is empty." << endl;
    return -1;
  }

  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return -1;
  }

  Node *curr = head;
  // Traverse to the node at the requested index
  for (int i = 0; i < index; i++)
  {
    curr = curr->next;
  }

  return curr->data;
}

// Modify element at an index
void LinkedList::set(int index, int value)
{
  if (isEmpty())
  {
    cout << "List is empty." << endl;
    return;
  }

  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return;
  }

  Node *curr = head;
  // Traverse to the node at the requested index
  for (int i = 0; i < index; i++)
  {
    curr = curr->next;
  }

  curr->data = value;
}

// Return current number of elements
int LinkedList::getSize() { return size; }

// Display the list
void LinkedList::display()
{
  Node *curr = head;
  cout << "[";

  while (curr)
  {
    cout << curr->data;
    if (curr->next)
    {
      cout << ", ";
    }
    curr = curr->next;
  }

  cout << "]" << endl;
}
