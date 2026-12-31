#include <iostream>
using namespace std;

// /*  //77
class ArrayList
{
private:
  int *arr;
  int size;
  int capacity;

  bool isEmpty() { return (size == 0); }
  bool isFull() { return (size == capacity); }
  bool isValidIndex(int index) { return (index >= 0 && index < size); }

public:
  ArrayList();
  ArrayList(int capacity);
  ~ArrayList();
  void add(int value);
  void insert(int index, int value);
  void remove(int index);
  int get(int index);
  int getSize();
  void display();
};

int main()
{
  cout << "\n\t\t\t------Task-3------\n\n";
  ArrayList list;
  list.add(10);
  list.add(20);
  list.add(30);
  list.insert(1, 15);
  list.remove(2);
  list.display();
  cout << "Element at index 1: " << list.get(1) << endl;
  cout << "Size: " << list.getSize() << endl;
}

// Default Constructor
ArrayList::ArrayList()
{
  int capacity = 0;
  size = 0;
  arr = new int[capacity];
}
// Parameterized Constructor
ArrayList::ArrayList(int capacity)
{
  if (capacity <= 0)
  {
    capacity = 10;
  }
  this->capacity = capacity;
  size = 0;
  arr = new int[capacity];
}
// Default Constructor
ArrayList::~ArrayList() { delete[] arr; }
// Add element at the end
void ArrayList::add(int value)
{
  if (isFull())
  {
    cout << "List is full." << endl;
    return;
  }
  *(arr + size) = value;
  size++;
}
// Insert element at a specific index
void ArrayList::insert(int index, int value)
{
  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return;
  }
  if (isFull())
  {
    cout << "List is full." << endl;
    return;
  }
  for (int i = size; i > index; i--)
  {
    *(arr + i) = *(arr + i - 1);
  }
  *(arr + index) = value;
  size++;
}

// Remove element at a specific index
void ArrayList::remove(int index)
{
  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return;
  }
  for (int i = index; i < size - 1; i++)
  {
    *(arr + i) = *(arr + i + 1);
  }
  size--;
}
// Get element at an index
int ArrayList::get(int index)
{
  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return -1;
  }
  return *(arr + index);
}
// Return current number of elements
int ArrayList::getSize() { return size; }
// Display the list
void ArrayList::display()
{
  for (int i = 0; i < size; i++)
  {
    cout << *(arr + i) << " ";
  }
  cout << endl;
}
