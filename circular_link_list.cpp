#include <iostream>
using namespace std;
class CircularLinkedList
{
private:
    struct Node
    {
        int data;
        Node *next;
        Node(int value) : data(value), next(nullptr) {}
    };
    Node *head; // Points to the first node
    int size;   // Stores the number of elements
    bool isEmpty() { return (head == nullptr); }
    bool isValidIndex(int index)
    {
        return (index >= 0 && index < size);
    }

public:
    CircularLinkedList();
    CircularLinkedList(int value);
    ~CircularLinkedList();
    void add(int value);
    void insert(int index, int value);
    void remove(int index);
    int get(int index);
    void set(int index, int value);
    int getSize();
    void display();
};
int main()
{
    CircularLinkedList list;
    list.add(10);
    list.add(20);
    list.add(30);
    list.display();
    list.insert(1, 15);
    list.display();
    list.remove(2);
    list.display();
    list.set(1, 70);
    list.display();
    cout << "Element at index 1: " << list.get(1) << endl;
    cout << "Size: " << list.getSize() << endl;
}
// Default Constructor
CircularLinkedList::CircularLinkedList()
{
    head = nullptr;
    size = 0;
}
// Parameterized Constructor
CircularLinkedList::CircularLinkedList(int value)
{
    head = new Node(value);
    head->next = head;
    size = 1;
}
// Destructor
CircularLinkedList::~CircularLinkedList()
{
    if (isEmpty())
    {
        return;
    }
    Node *curr = head->next;
    // Delete every node except head. The traversal stops when we reach head again
    while (curr != head)
    {
        Node *temp = curr;
        curr = curr->next;
        delete temp;
    }
    // Delete the head node separately
    delete head;
}
// Add element at the end
void CircularLinkedList::add(int value)
{
    Node *newNode = new Node(value);
    // If the list is empty, the new node becomes the first node andpoints back to itself
    if (isEmpty())
    {
        head = newNode;
        head->next = head;
    }
    else
    {
        Node *curr = head;
        // Traverse to the last node which points back to head
        while (curr->next != head)
        {
            curr = curr->next;
        }
        // Link the last node to the new node
        curr->next = newNode;
        // The new last node points back to head
        newNode->next = head;
    }
    size++;
}
// Insert element at a specific index
void CircularLinkedList::insert(int index, int value)
{
    if (index < 0 || index > size)
    {
        cout << "Invalid index." << endl;
        return;
    }
    Node *newNode = new Node(value);
    if (index == 0)
    {
        // Insert into an empty list
        if (size == 0)
        {
            head = newNode;
            head->next = head;
        }
        // Insert at the beginning of a non-empty list
        else
        {
            Node *last = head;
            // Find the last node because it must point to the new head after insertion
            while (last->next != head)
            {
                last = last->next;
            }
            newNode->next = head;
            head = newNode;
            last->next = head;
        }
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
void CircularLinkedList::remove(int index)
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
        // Remove the only node in the list
        if (size == 1)
        {
            delete head;
            head = nullptr;
        }
        // Remove the first node from a multiple-node list
        else
        {
            // Find the last node because it must point to the new head  after the old head is removed
            Node *last = head;
            while (last->next != head)
            {
                last = last->next;
            }
            Node *removalNode = head;
            head = head->next;
            last->next = head; // Connect the last node to the new head
            delete removalNode;
        }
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
        curr->next = removalNode->next; // Skip the node being removed delete remo
    }
    size--;
}
// Get element at an index
int CircularLinkedList::get(int index)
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
void CircularLinkedList::set(int index, int value)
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
int CircularLinkedList::getSize()
{
    return size;
}
// Display the list
void CircularLinkedList::display()
{
    Node *curr = head;
    cout << "[";
    if (!isEmpty())
    {
        // Traverse the list until we reach head again
        do
        {
            cout << curr->data;
            curr = curr->next;
            if (curr != head)
            {
                cout << ", ";
            }
        } while (curr != head);
    }
    cout << "]" << endl;
}
