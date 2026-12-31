#include <iostream>
#include "HeapTreePrinter.hpp"
using namespace std;

class MinBinaryHeap
{
private:
    int *arr;
    int size;
    int capacity;

    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }
    bool isValidIndex(int index) { return (index >= 0 && index < size); }

    int getParentIndex(int index)
    {
        if (!isValidIndex(index) || index == 0)
        {
            return -1;
        }

        return (index - 1) / 2;
    }

    int getLeftChildIndex(int index)
    {
        int leftChildIndex = (2 * index) + 1;

        if (!isValidIndex(index) || !isValidIndex(leftChildIndex))
        {
            return -1;
        }

        return leftChildIndex;
    }

    int getRightChildIndex(int index)
    {
        int rightChildIndex = (2 * index) + 2;

        if (!isValidIndex(index) || !isValidIndex(rightChildIndex))
        {
            return -1;
        }

        return rightChildIndex;
    }

    int getLargerChildIndex(int leftChildIndex, int rightChildIndex)
    {
        // Only right child exists
        if (!isValidIndex(leftChildIndex))
        {
            return rightChildIndex;
        }

        // Only left child exists
        if (!isValidIndex(rightChildIndex))
        {
            return leftChildIndex;
        }

        int *leftChild = arr + leftChildIndex;
        int *rightChild = arr + rightChildIndex;

        return (*leftChild > *rightChild) ? leftChildIndex : rightChildIndex;
    }

    void swapValues(int *val1, int *val2)
    {
        int temp = *val1;
        *val1 = *val2;
        *val2 = temp;
    }

    void heapifyUp(int index)
    {
        int parentIndex = getParentIndex(index);

        if (!isValidIndex(index) || !isValidIndex(parentIndex))
        {
            return;
        }

        int *parent = arr + parentIndex;
        int *child = arr + index;

        if (*child < *parent)
        {

            swapValues(child, parent);
            heapifyUp(parentIndex);
        }
    }

    void heapifyDown(int index)
    {
        int leftChildIndex = getLeftChildIndex(index);
        int rightChildIndex = getRightChildIndex(index);

        if (!isValidIndex(index) || (!isValidIndex(leftChildIndex) && !isValidIndex(rightChildIndex)))
        {
            return;
        }

        int *parent = arr + index;

        int largerChildIndex = getLargerChildIndex(leftChildIndex, rightChildIndex);
        int *largerChild = arr + largerChildIndex;

        // cout << *parent << "    " << *largerChild;
        if (*parent > *largerChild)
        {

            swapValues(parent, largerChild);
            heapifyDown(largerChildIndex);
        }
    }

    void preOrderTraversal(int *index)
    {
        if (index == nullptr)
        {
            return;
        }

        cout << *index << " ";

        int leftChildIndex = (2 * (*index)) + 1;
        if (!isValidIndex(leftChildIndex))
        {
            return;
        }

        preOrderTraversal(&leftChildIndex);

        int rightChildIndex = (2 * (*index)) + 2;
        if (!isValidIndex(rightChildIndex))
        {
            return;
        }
        preOrderTraversal(&rightChildIndex);
    }

    // Inorder: Left -> Root -> Right
    void inOrderTraversal(int *index)
    {
        if (index == nullptr)
        {
            return;
        }
        int leftChildIndex = (2 * (*index)) + 1;
        if (!isValidIndex(leftChildIndex))
        {
            return;
        }

        preOrderTraversal(&leftChildIndex);

        cout << *index << " ";

        int rightChildIndex = (2 * (*index)) + 2;
        if (!isValidIndex(rightChildIndex))
        {
            return;
        }
        preOrderTraversal(&rightChildIndex);
    }

    // Postorder: Left -> Right -> Root
    void postOrderTraversal(int *index)
    {
        if (index == nullptr)
        {
            return;
        }

        int leftChildIndex = (2 * (*index)) + 1;
        if (!isValidIndex(leftChildIndex))
        {
            return;
        }

        preOrderTraversal(&leftChildIndex);

        int rightChildIndex = (2 * (*index)) + 2;
        if (!isValidIndex(rightChildIndex))
        {
            return;
        }
        preOrderTraversal(&rightChildIndex);
        cout << *index << " ";
    }

public:
    MinBinaryHeap();
    ~MinBinaryHeap();
    void insert(int value);
    void removeMax();
    int getMax();
    int getSize();
    void display2();
    void display() { TreePrinter<int>::print(arr, size); }

    void preOrderTraversal() { preOrderTraversal(arr); }
    void inOrderTraversal() { inOrderTraversal(arr); }
    void postOrderTraversal() { postOrderTraversal(arr); }
};

int main()
{
    MinBinaryHeap pq;

    for (int v : {4, 3, 2, 1})
    {
        pq.insert(v);
    }

    cout << endl;
    pq.preOrderTraversal();
    cout << endl;
    pq.postOrderTraversal();
    cout << endl;
    pq.inOrderTraversal();
    cout << endl;

    cout << endl;

    pq.display();
    cout << endl;
    pq.display2();
}

// Display the heap array
void MinBinaryHeap::display2()
{
    cout << "[";
    for (int i = 0; i < size; i++)
    {
        cout << *(arr + i);
        if (i < size - 1)
        {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}

// Default constructor
MinBinaryHeap::MinBinaryHeap()
{
    capacity = 10;
    arr = new int[capacity];
    size = 0;
}

// Destructor
MinBinaryHeap::~MinBinaryHeap()
{
    delete[] arr;
}

// Insert an element at the end of the array and restore heap order
void MinBinaryHeap::insert(int value)
{
    if (isFull())
    {
        cout << "Heap is full." << endl;
        return;
    }

    *(arr + size) = value;
    size++;

    heapifyUp(size - 1);
}

// Remove the root (maximum element) and restore heap order
void MinBinaryHeap::removeMax()
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return;
    }

    swapValues(arr, arr + size - 1);

    size--;

    heapifyDown(0);
}

// Return the maximum element at the root
int MinBinaryHeap::getMax()
{
    if (isEmpty())
    {
        cout << "Heap is empty." << endl;
        return -1;
    }

    return *arr;
}

// Return the current number of elements
int MinBinaryHeap::getSize()
{
    return size;
}
