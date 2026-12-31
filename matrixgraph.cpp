#include <iostream>
using namespace std;

class MatrixGraph
{
private:
    int **matrix;
    int totalVertices;
    int capacity;

    bool isEmpty() { return (totalVertices == 0); }
    bool isFull() { return (totalVertices == capacity); }
    bool isValidIndex(int index) { return (index >= 0 && index < totalVertices); }

public:
    MatrixGraph();
    ~MatrixGraph();
    void addVertex();
    void removeVertex();
    void addDirectedEdge(int srcVertex, int destVertex, int weight);
    void addUndirectedEdge(int vertex1, int vertex2, int weight = 1);
    void removeDirectedEdge(int srcVertex, int destVertex);
    void removeUndirectedEdge(int vertex1, int vertex2);
    void printNeighbors(int srcVertex);
    int getTotalVertices();
    void display();
};

int main()
{
    MatrixGraph graph;

    graph.addVertex(); // Vertex: 0
    graph.addVertex(); // Vertex: 1
    graph.addVertex(); // Vertex: 2
    graph.addVertex(); // Vertex: 3

    graph.addDirectedEdge(0, 1, 5);
    graph.addDirectedEdge(0, 2, 7);
    graph.addDirectedEdge(1, 3, 6);
    graph.addDirectedEdge(1, 2, 9);
    graph.addDirectedEdge(2, 3, 5);
    graph.addDirectedEdge(3, 0, 9);

    cout << "Number of vertices: " << graph.getTotalVertices() << endl;

    cout << "Adjacency Matrix Representation:" << endl;
    graph.display();

    cout << "Neighboring Vertices for Vertex '1':" << endl;
    graph.printNeighbors(1);

    graph.removeVertex(); // Removes the last vertex (Vertex: 3)

    cout << "Number of vertices: " << graph.getTotalVertices() << endl;

    cout << "Adjacency Matrix Representation:" << endl;
    graph.display();

    cout << "Neighboring Vertices for Vertex '1':" << endl;
    graph.printNeighbors(1);
}

// Default constructor
MatrixGraph::MatrixGraph()
{
    // Maximum number of vertices the graph can accommodate
    capacity = 10;

    // Allocate a 2D array to represent the adjacency matrix
    matrix = new int *[capacity]{nullptr};

    for (int i = 0; i < capacity; i++)
    {
        // Initially, all entries are zero, meaning no edges exist
        *(matrix + i) = new int[capacity]{0};
    }

    // Initially, the graph contains no vertices
    totalVertices = 0;
}

// Destructor
MatrixGraph::~MatrixGraph()
{
    // Deallocate each dynamically allocated row of the matrix
    for (int i = 0; i < capacity; i++)
    {
        delete[] *(matrix + i);
    }

    // Deallocate the array of row pointers
    delete[] matrix;
}

void MatrixGraph::addVertex()
{
    if (isFull())
    {
        cout << "Graph is full." << endl;
        return;
    }

    // Vertices are assigned sequential indices from 0 to totalVertices - 1
    totalVertices++;
}

void MatrixGraph::removeVertex()
{
    if (isEmpty())
    {
        cout << "Graph is empty" << endl;
        return;
    }

    // Clear the row and column so that the vertex's old edges do not reappear
    int vertex = totalVertices - 1;

    for (int i = 0; i < totalVertices; i++)
    {
        *(*(matrix + vertex) + i) = 0; // Clear the vertex's row
        *(*(matrix + i) + vertex) = 0; // Clear the vertex's column
    }

    // Remove the last vertex
    totalVertices--;
}

void MatrixGraph::addDirectedEdge(int srcVertex, int destVertex, int weight)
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

    // Store the edge weight at the matrix in source row and destination column
    *(*(matrix + srcVertex) + destVertex) = weight;
}

void MatrixGraph::addUndirectedEdge(int vertex1, int vertex2, int weight)
{
    if (!isValidIndex(vertex1) || !isValidIndex(vertex2))
    {
        cout << "One or both of the given vertices do not exist." << endl;
        return;
    }

    // An undirected edge is represented by two symmetric matrix entries
    addDirectedEdge(vertex1, vertex2, weight);
    addDirectedEdge(vertex2, vertex1, weight);
}

void MatrixGraph::removeDirectedEdge(int srcVertex, int destVertex)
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

    // Setting the entry to zero removes the directed edge
    *(*(matrix + srcVertex) + destVertex) = 0;
}

void MatrixGraph::removeUndirectedEdge(int vertex1, int vertex2)
{
    if (isEmpty())
    {
        cout << "Graph is empty." << endl;
        return;
    }

    if (!isValidIndex(vertex1) || !isValidIndex(vertex2))
    {
        cout << "One or both of the given vertices do not exist." << endl;
        return;
    }

    // Remove both symmetric entries to eliminate the undirected edge
    removeDirectedEdge(vertex1, vertex2);
    removeDirectedEdge(vertex2, vertex1);
}

void MatrixGraph::printNeighbors(int srcVertex)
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

    cout << srcVertex << ": [";

    // Scan the source vertex's row to find all vertices connected to it by outgoing edges
    for (int i = 0; i < totalVertices; i++)
    {
        int edge = *(*(matrix + srcVertex) + i);

        // A nonzero matrix entry indicates the presence of an edge
        if (edge != 0)
        {
            cout << i;

            if (i < totalVertices - 1)
            {
                cout << ", ";
            }
        }
    }

    cout << "]\n\n";
}

// Return the current number of vertices
int MatrixGraph::getTotalVertices()
{
    return totalVertices;
}

void MatrixGraph::display()
{
    if (isEmpty())
    {
        cout << "Graph is empty." << endl;
        return;
    }

    // Display column headers
    cout << "____";
    for (int i = 0; i < totalVertices; i++)
    {
        cout << i << "___";
    }
    cout << endl;

    // Display the matrix rows (source vertices)
    for (int i = 0; i < totalVertices; i++)
    {
        cout << i << " | ";

        // Display the matrix columns (destination vertices)
        for (int j = 0; j < totalVertices; j++)
        {
            // The entry at [i][j] represents the weight of the edge from vertex i to vertex j
            cout << *(*(matrix + i) + j) << "   ";
        }

        cout << endl;
    }

    cout << endl;
}