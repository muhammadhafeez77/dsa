#include <iostream>
using namespace std;
class LinkedList
{
private:
  // Node represents one element of the linked list
  struct Node
  {
    char data;
    Node *next;
    Node(char character) : data(character), next(nullptr) {}
  };
  int size;   // Stores the number of elements
  Node *head; // Points to the first node
  // Node *tail; // Points to the last node

  bool isEmpty() { return (head == nullptr); }

  bool isValidIndex(int index) { return (index >= 0 && index < size); }

public:
  LinkedList();
  LinkedList(char character);
  ~LinkedList();
  void add(char character);
  void insert(int index, char character);
  void remove(int index);
  char get(int index);
  void set(int index, char character);
  int getSize();
  void display();
  void replace_head();
  // void update_tail()
  // {
  //     *tail = getSize() - 1;
  // }
  // int get_tail()
  // {
  //     update_tail();
  //     return (getSize() - 1);
  // }
};

int main() //          =================================== MAIN
           //          ====================================
{
  LinkedList list;
  list.add('A');
  list.add('B');
  list.add('C');
  list.add('D');
  list.add('E');
  list.display();
  list.insert(1, 'X');
  list.display();
  list.remove(2);
  list.display();
  list.set(1, 'Z');
  list.display();
  cout << "Element at index 1: " << list.get(1) << endl;
  cout << "Size: " << list.getSize() << endl;
  cout << " \n Replacing The Head With Last Node : " << endl;
  list.replace_head();
  list.display();
  // cout << "Tail :  " << list.get_tail();
  // cout << "Element at tail : " << list.get(list.get_tail());

  return 0;
}
void LinkedList::replace_head()
{
  // int index = getSize() - 1;
  // char mehdi = get(index);

  Node *temp = head;
  Node *curr = head;
  // Traverse to the last node
  while (curr->next)
  {
    curr = curr->next;
  }
  for (int i = 0; i < (getSize() - 2); i++)
  {
    temp = temp->next;
  }
  curr->next = head;
  head = curr;
  temp->next = nullptr;

  // insert(0, mehdi);
  // remove(index);
}

// Default Constructor
LinkedList::LinkedList()
{
  head = nullptr;
  //  tail = nullptr;
  size = 0;
}
// Parameterized Constructor
LinkedList::LinkedList(char character)
{
  head = new Node(character);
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
void LinkedList::add(char character)
{
  Node *newNode = new Node(character);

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
  // update_tail();
}

// Insert element at a specific index
void LinkedList::insert(int index, char character)
{
  if (index < 0 || index > size)
  {
    cout << "Invalid index." << endl;
    return;
  }

  Node *newNode = new Node(character);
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
  // update_tail();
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
  // update_tail();
}

// Get element at an index
char LinkedList::get(int index)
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
void LinkedList::set(int index, char character)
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

  curr->data = character;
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
