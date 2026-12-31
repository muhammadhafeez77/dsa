#include <iostream>
using namespace std;

class Doubly_Circular_LinkedList
{
private:
    struct Node
    {
        int data;
        Node *next;
        Node *prev;

        Node(int value) : data(value), next(nullptr), prev(nullptr) {}
    };

    Node *head; // Points to the first node
    int size;   // Stores the number of elements

    bool isEmpty() { return (head == nullptr); }

    bool isValidIndex(int index)
    {
        return (index >= 0 && index < size);
    }

public:
    Doubly_Circular_LinkedList();
    Doubly_Circular_LinkedList(int value);
    ~Doubly_Circular_LinkedList();

    void add(int value);
    void insert(int index, int value);
    void remove(int index);
    int get(int index);
    void set(int index, int value);
    int getSize();
    void display(bool reverse = false);
};

int main()
{
    Doubly_Circular_LinkedList list(0);
    list.add(10);
    list.add(20);
    list.add(30);
    list.add(40);
    list.add(50);
    list.display();
    list.insert(1, 15);
    list.display();
    list.remove(2);
    list.display();

    list.set(1, 70);
    list.display(true);

    cout << "Element at index 1: " << list.get(1) << endl;
    cout << "Size: " << list.getSize() << endl;

    return 0;
}

// Default Constructor
Doubly_Circular_LinkedList::Doubly_Circular_LinkedList()
{
    head = nullptr;
    size = 0;
}

// Parameterized Constructor
Doubly_Circular_LinkedList::Doubly_Circular_LinkedList(int value)
{
    head = new Node(value); // next and prev both point to itself.
    head->next = head;
    head->prev = head;
    size = 1;
}

// Destructor
Doubly_Circular_LinkedList::~Doubly_Circular_LinkedList()
{
    if (isEmpty())
    {
        return;
    }

    Node *curr = head->next;

    // Delete every node except head.
    while (curr != head)
    {
        Node *temp = curr;
        curr = curr->next;
        delete temp;
    }

    delete head;

    head = nullptr;
    size = 0;
}

// Add element at the end
void Doubly_Circular_LinkedList::add(int value)
{
    Node *newNode = new Node(value);

    // If the list is empty
    if (isEmpty())
    {
        head = newNode;

        // Single node points to itself in both directions
        head->next = head;
        head->prev = head;
    }
    else
    {
        // In a doubly circular list:
        // head->prev is always the last node.
        Node *last = head->prev;

        // Connect last -> newNode
        last->next = newNode;
        newNode->prev = last;

        // Connect newNode -> head
        newNode->next = head;
        head->prev = newNode;
    }

    size++;
}

// Insert element at a specific index
void Doubly_Circular_LinkedList::insert(int index, int value)
{
    if (index < 0 || index > size)
    {
        cout << "Invalid index." << endl;
        return;
    }

    Node *newNode = new Node(value);

    // Insert into an empty list
    if (size == 0)
    {
        head = newNode;

        head->next = head;
        head->prev = head;

        size++;
        return;
    }

    // Insert at the beginning
    if (index == 0)
    {
        Node *last = head->prev;

        // New node becomes head
        newNode->next = head;
        newNode->prev = last;

        // Connect old last and old head
        last->next = newNode;
        head->prev = newNode;

        head = newNode;
    }
    else
    {
        // Move to the node immediately before insertion position
        Node *curr = head;

        for (int i = 0; i < index - 1; i++)
        {
            curr = curr->next;
        }

        // Node after curr
        Node *nextNode = curr->next;

        // Connect newNode between curr and nextNode
        curr->next = newNode;
        newNode->prev = curr;

        newNode->next = nextNode;
        nextNode->prev = newNode;
    }

    size++;
}

// Remove element at a specific index
void Doubly_Circular_LinkedList::remove(int index)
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

    // Only one node
    if (size == 1)
    {
        delete head;

        head = nullptr;
        size = 0;

        return;
    }

    // Remove first node
    if (index == 0)
    {
        Node *removalNode = head;

        // Last node
        Node *last = head->prev;

        // New head
        head = head->next;

        // Connect last to new head
        last->next = head;
        head->prev = last;

        delete removalNode;
    }
    else
    {
        // Move to the node before the one we want to remove
        Node *curr = head;

        for (int i = 0; i < index - 1; i++)
        {
            curr = curr->next;
        }

        Node *removalNode = curr->next;
        Node *nextNode = removalNode->next;

        // Connect previous node to next node
        curr->next = nextNode;
        nextNode->prev = curr;

        delete removalNode;
    }

    size--;
}

// Get element at an index
int Doubly_Circular_LinkedList::get(int index)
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

    for (int i = 0; i < index; i++)
    {
        curr = curr->next;
    }

    return curr->data;
}

// Modify element at an index
void Doubly_Circular_LinkedList::set(int index, int value)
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

    for (int i = 0; i < index; i++)
    {
        curr = curr->next;
    }

    curr->data = value;
}

// Return current number of elements
int Doubly_Circular_LinkedList::getSize()
{
    return size;
}

// Display the list
void Doubly_Circular_LinkedList::display(bool reverse)
{
    cout << "[";

    if (isEmpty())
    {
        cout << "]" << endl;
        return;
    }

    Node *curr;

    if (!reverse)
    {
        // Start from head and move forward.
        curr = head;

        for (int i = 0; i < size; i++)
        {
            cout << curr->data;

            if (i < size - 1)
            {
                cout << ", ";
            }

            curr = curr->next;
        }
    }
    else
    {
        // Start from last node and move backward.
        curr = head->prev;

        for (int i = 0; i < size; i++)
        {
            cout << curr->data;

            if (i < size - 1)
            {
                cout << ", ";
            }

            curr = curr->prev;
        }
    }

    cout << "]" << endl;
}
