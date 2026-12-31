#include <iostream>
using namespace std;

class LinkedQueue
{
private:
    // Each node stores one queue element and a link to the next node
    struct Node
    {
        int data;
        Node *next;
        Node(int value) : data(value), next(nullptr) {}
    };
    Node *front; // Points to the front node which is maintained at the head of the list
    Node *rear;  // Points to the rear node which is maintained at the tail of the list
    int size;
    bool isEmpty() { return (front == nullptr); }

public:
    LinkedQueue();
    LinkedQueue(int value);
    ~LinkedQueue();
    void enqueue(int value);
    int dequeue();
    int peek();
    int getSize();
    void display();

    bool empty();
    int top();        // top == rear
    int pop();        // last element is removed , so rear elemnt the last pushed element is removed
    void push(int x); // put elemnt to the first of queue
};

int main()
{
    LinkedQueue queue;

    bool result = queue.empty();
    cout << "Before Enqueueing (EMPTY)  : " << result << endl;

    queue.enqueue(100);
    queue.enqueue(20);
    queue.enqueue(30);
    queue.enqueue(1234);
    cout << endl;

    queue.display();
    result = queue.empty();
    cout << "\nAfter Enqueueing (EMPTY)  : " << result << endl;

    int lastelement = queue.top();
    cout << "\nTOP : " << lastelement << endl;
    queue.display();

    lastelement = queue.pop();
    cout << "\nAfter POP ( 1 )  : " << lastelement << endl;
    lastelement = queue.pop();
    cout << "\nAfter POP ( 2 )  : " << lastelement << endl;
    queue.display();

    queue.push(999999);
    queue.push(888888);
    cout << "\nAfter PUSH : ";
    queue.display();

    // cout << "Size: " << queue.getSize() << endl;
    // cout << "******************************\n";
    // int removed1 = queue.dequeue();
    // int removed2 = queue.dequeue();
    // queue.display();
    // cout << "Size: " << queue.getSize() << endl;
    // cout << "Removed : " << removed1 << "  " << removed2 << endl;
    return 0;
}

int LinkedQueue::top()
{
    Node *curr = rear;
    return (curr->data);
}

int LinkedQueue::pop()
{
    if (isEmpty())
    {
        cout << "Queue is empty." << endl;
        return -1;
    }
    Node *to_be_removed = rear;
    Node *curr = front;

    for (int i = 0; i < size - 2; i++)
    {
        curr = curr->next;
        // cout << i << endl;
    }

    rear = curr;
    // cout << "inside :  " << curr->data << endl;
    // cout << "inside :  " << rear->data << endl;
    rear->next = nullptr;
    size--;

    return to_be_removed->data;
}

void LinkedQueue::push(int x)
{
    Node *newNode = new Node(x);
    newNode->next = front;
    front = newNode;
}

bool LinkedQueue::empty()
{
    return ((isEmpty()) ? true : false);
}

// Default Constructor
LinkedQueue::LinkedQueue()
{
    front = rear = nullptr;
    size = 0;
}

// Parameterized Constructor
LinkedQueue::LinkedQueue(int value)
{
    // Create the first node and make it the front of the queue
    front = rear = new Node(value);
    size = 1;
}

// Destructor
LinkedQueue::~LinkedQueue()
{
    // Delete each node one by one
    while (front)
    {
        Node *curr = front;  // Save the current node
        front = front->next; // Move to the next node before deleting
        delete curr;
    }
}

// Add an element to the rear of the queue
void LinkedQueue::enqueue(int value)
{
    // Create a new node to be added at the rear
    Node *newNode = new Node(value);
    if (isEmpty())
    {
        front = rear = newNode;
    }
    else
    {
        // Make the new node the new rear of the queue
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

// Remove and return the front element of the queue
int LinkedQueue::dequeue()
{
    if (isEmpty())
    {
        cout << "Queue is empty." << endl;
        return -1;
    }

    // Save the front node and its data before removing it
    Node *dequeued_Node = front;
    int dequeued_Data = dequeued_Node->data;
    front = front->next; // Move front to the next node

    if (front == nullptr)
    {
        rear = nullptr;
    }
    delete dequeued_Node; // Delete the old front node
    size--;
    return dequeued_Data;
}

// Return the front element without removing it
int LinkedQueue::peek()
{
    if (isEmpty())
    {
        cout << "Queue is empty." << endl;
        return -1;
    }
    return front->data;
}

// Return the current number of elements
int LinkedQueue::getSize() { return size; }

// Display the queue from front to rear
void LinkedQueue::display()
{
    Node *curr = front;
    cout << "[ ";
    while (curr)
    {
        cout << curr->data;
        if (curr->next)
        {
            cout << " | ";
        }
        curr = curr->next;
    }
    cout << " ]" << endl;
}