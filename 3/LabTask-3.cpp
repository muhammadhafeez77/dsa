#include <iostream>
#include <string>
using namespace std;

// /*  //77//Task-1 */
class ArrayList
{
private:
  string *arr;
  int size;
  int capacity;

  bool isEmpty() { return (size == 0); }
  bool isFull() { return (size == capacity); }
  bool isValidIndex(int index) { return (index >= 0 && index < size); }

public:
  ArrayList();
  ArrayList(int capacity);
  ~ArrayList();
  void add(string value);
  void insert(int index, string value);
  void remove(int index);
  void clear() { size = 0; }
  int retrieve(ArrayList &list, string name);
  string get(int index);
  void replace(string old_value, string new_value);
  int getSize();
  void display();
};

int main()
{
  cout << "\n\t\t\t------Task-1------\n\n";
  ArrayList list(10);
  list.add("Mehdi");
  list.add("Mujtaba");
  list.add("Data");
  cout << "\n\n === Initial List === \n" << endl;
  list.display();
  list.insert(1, "Teacher");
  cout << "\n === After Insertion === \n" << endl;
  list.display();
  cout << "\n=== Value 2 is removed === \n" << endl;
  list.remove(2);
  list.display();
  cout << "\n=== Adding Mehdi Again to check replace Function ===\n" << endl;
  list.add("Mehdi");
  list.display();
  cout << "\nReplaced Mehdi ===>>> Muhammad____Mehdi\n" << endl;
  list.replace("Mehdi", "Muhammad____Mehdi");
  list.display();
  cout << "\n\nElement at index 1: " << list.get(1) << endl;
  cout << "Size: " << list.getSize() << endl;
  cout << "Index of string ( Data ) : " << list.retrieve(list, "Data") << endl;
  list.clear();
  cout << "\n === List is cleared ===";
  list.display();
}

void ArrayList::replace(string old_value, string new_value)
{
  for (int i = 0; i < size; i++)
  {
    // string temp = list.get(i);
    if (*(arr + i) == old_value)
    {
      *(arr + i) = new_value;
    }
  }
}

int ArrayList::retrieve(ArrayList &list, string name)
{
  for (int i = 0; i < list.getSize(); i++)
  {
    string temp = list.get(i);
    if (temp == name)
    {
      return i;
    }
  }
  return -1;
}
// Default Constructor
ArrayList::ArrayList()
{
  int capacity = 1;
  size = 0;
  arr = new string[capacity];
}

// Parameterized Constructor
ArrayList::ArrayList(int capacity)
{
  if (capacity <= 1)
  {
    capacity = 10;
  }
  this->capacity = capacity;
  size = 0;
  arr = new string[capacity];
}

// Default Constructor
ArrayList::~ArrayList() { delete[] arr; }

// Add element at the end
void ArrayList::add(string value)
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
void ArrayList::insert(int index, string value)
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
string ArrayList::get(int index)
{
  if (!isValidIndex(index))
  {
    cout << "Invalid index." << endl;
    return "-1";
  }
  return *(arr + index);
}

// Return current number of elements
int ArrayList::getSize() { return size; }

// Display the list
void ArrayList::display()
{
  if (size == 0)
  {
    cerr << "\n ERROR : LIST IS EMPTY ";
    return;
  }
  for (int i = 0; i < size; i++)
  {
    cout << *(arr + i) << " ";
  }
  cout << endl;
}
