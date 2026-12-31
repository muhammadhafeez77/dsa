#include <iostream>
using namespace std;

class LinkedList
{
private:
    struct Node
    {
        int data;
        Node *next;
        Node(int value) : data(value), next(nullptr) {}
    };

    Node *head;

public:
    LinkedList()
    {
        head = nullptr;
    }

    ~LinkedList()
    {
        clear();
    }

    // Insert an element at the head of the list without allowing duplicates
    int add(int value)
    {
        Node *temp = head;

        // Check whether the value already exists in the list
        while (temp)
        {
            if (temp->data == value)
            {
                return -1; // Sentinel value to indicate unexpected condition
            }

            temp = temp->next;
        }

        Node *newNode = new Node(value);

        // Prepend the new node to the existing list
        newNode->next = head;
        head = newNode;

        return 0; // Zero to indicate success
    }

    // Remove the node containing the specified value
    int remove(int value)
    {
        if (head == nullptr)
        {
            return -1;
        }

        Node *removalNode = nullptr;

        if (head->data == value)
        {
            removalNode = head;
            head = head->next;
        }
        else
        {
            Node *temp = head;

            while (temp->next)
            {
                if (temp->next->data == value)
                {
                    removalNode = temp->next;
                    temp->next = removalNode->next;
                    break;
                }

                temp = temp->next;
            }
        }

        // If no matching node was found, nothing is removed
        if (removalNode == nullptr)
        {
            return -1;
        }

        // Free the memory occupied by the removed node
        delete removalNode;

        return 0;
    }

    void clear()
    {
        while (head)
        {
            Node *removalNode = head;
            head = head->next;
            delete removalNode;
        }
    }

    void display()
    {
        Node *temp = head;

        cout << "[";

        while (temp)
        {
            cout << temp->data;

            if (temp->next)
            {
                cout << ", ";
            }

            temp = temp->next;
        }

        cout << "]" << endl;
    }
};

class ListGraph
{
private:
    LinkedList *lists; // Dynamic array of adjacency lists
    int totalVertices;
    int capacity;

    bool isEmpty() { return (totalVertices == 0); }
    bool isFull() { return (totalVertices == capacity); }
    bool isValidIndex(int index) { return (index >= 0 && index < totalVertices); }

public:
    ListGraph();
    ~ListGraph();
    void addVertex();
    void removeVertex();
    void addDirectedEdge(int srcVertex, int destVertex);
    void removeDirectedEdge(int srcVertex, int destVertex);
    void printNeighbors(int srcVertex);
    int getTotalVertices();
    void display();
};

int main()
{
    ListGraph graph;

    graph.addVertex(); // Vertex: 0
    graph.addVertex(); // Vertex: 1
    graph.addVertex(); // Vertex: 2
    graph.addVertex(); // Vertex: 3

    graph.addDirectedEdge(0, 1);
    graph.addDirectedEdge(0, 2);
    graph.addDirectedEdge(1, 3);
    graph.addDirectedEdge(1, 2);
    graph.addDirectedEdge(2, 3);
    graph.addDirectedEdge(3, 0);

    cout << "Number of vertices: " << graph.getTotalVertices() << endl;

    cout << "Adjacency List Representation:" << endl;
    graph.display();

    cout << "Neighboring Vertices for Vertex '1':" << endl;
    graph.printNeighbors(1);

    graph.removeVertex(); // Removes the last vertex (Vertex: 3)

    cout << "Number of vertices: " << graph.getTotalVertices() << endl;

    cout << "Adjacency List Representation:" << endl;
    graph.display();

    cout << "Neighboring Vertices for Vertex '1':" << endl;
    graph.printNeighbors(1);
}

// Default constructor
ListGraph::ListGraph()
{
    // Maximum number of vertices the graph can accommodate
    capacity = 10;

    // Allocate an array of linked lists. Each array index represents a vertex and its linked list stores the vertices that it is connected to
    lists = new LinkedList[capacity];

    // Initially, the graph contains no vertices
    totalVertices = 0;
}

// Destructor
ListGraph::~ListGraph()
{
    // Deallocate the array of linked lists
    // Each LinkedList destructor automatically clears its own nodes
    delete[] lists;
}

void ListGraph::addVertex()
{
    if (isFull())
    {
        cout << "Graph is full." << endl;
        return;
    }

    // Vertices are assigned sequential indices from 0 to totalVertices - 1
    totalVertices++;
}

void ListGraph::removeVertex()
{
    if (isEmpty())
    {
        cout << "Graph is empty." << endl;
        return;
    }

    int vertex = totalVertices - 1;

    // Clear the removed vertex's adjacency list to free memory
    (lists + vertex)->clear();

    // Remove references to this vertex from the adjacency lists of all remaining vertices
    for (int i = 0; i < totalVertices - 1; i++)
    {
        (lists + i)->remove(vertex);
    }

    // Remove the last vertex
    totalVertices--;
}

void ListGraph::addDirectedEdge(int srcVertex, int destVertex)
{
    if (!isValidIndex(srcVertex))
    {
        cout << "Given source vertex does not exist." << endl;
        return;
    }

    if (!isValidIndex(destVertex))
    {
        cout << "Given destination vertex does not exist." << endl;
        return;
    }

    // Add the destination vertex to the source vertex's adjacency list
    (lists + srcVertex)->add(destVertex);
}

void ListGraph::removeDirectedEdge(int srcVertex, int destVertex)
{
    if (isEmpty())
    {
        cout << "Graph is empty." << endl;
        return;
    }

    if (!isValidIndex(srcVertex))
    {
        cout << "Given source vertex does not exist." << endl;
        return;
    }

    if (!isValidIndex(destVertex))
    {
        cout << "Given destination vertex does not exist." << endl;
        return;
    }

    // Remove the destination vertex from the source vertex's adjacency list
    (lists + srcVertex)->remove(destVertex);
}

void ListGraph::printNeighbors(int srcVertex)
{
    if (isEmpty())
    {
        cout << "Graph is empty." << endl;
        return;
    }

    if (!isValidIndex(srcVertex))
    {
        cout << "Given source vertex does not exist." << endl;
        return;
    }

    // Display the vertex followed by its outgoing neighbors
    cout << srcVertex << ": ";
    (lists + srcVertex)->display();

    cout << endl;
}

int ListGraph::getTotalVertices()
{
    return totalVertices;
}

void ListGraph::display()
{
    if (isEmpty())
    {
        cout << "Graph is empty." << endl;
        return;
    }

    // Display each vertex followed by its adjacency list
    for (int i = 0; i < totalVertices; i++)
    {
        cout << i << ": ";
        (lists + i)->display();
    }

    cout << endl;
}