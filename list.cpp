#include <iostream>
using namespace std;

class List
{
private:
  int *arr;
  int size;
  int current;

public:
  // Create an empty list
  List()
  {
    arr = nullptr;
    size = 0;
    current = 0;
  }

  // Copy one list into another
  void copy(const List &other)
  {
    clear();

    if (other.size == 0)
    {
      return;
    }

    arr = new int[other.size];

    for (int i = 0; i < other.size; i++)
    {
      arr[i] = other.arr[i];
    }

    size = other.size;
    current = other.current;
  }

  // Clear the list
  void clear()
  {
    delete[] arr;

    arr = nullptr;
    size = 0;
    current = 0;
  }

  // Insert X at a particular position
  void insert(int X, int position)
  {
    // Positions start from 1
    if (position < 1 || position > size + 1)
    {
      cout << "Invalid position!" << endl;
      return;
    }

    int *newArr = new int[size + 1];

    // Copy elements before position
    for (int i = 0; i < position - 1; i++)
    {
      newArr[i] = arr[i];
    }

    // Insert new element
    newArr[position - 1] = X;

    // Copy remaining elements
    for (int i = position - 1; i < size; i++)
    {
      newArr[i + 1] = arr[i];
    }

    delete[] arr;

    arr = newArr;
    size++;
  }

  // Remove element at a particular position
  void remove(int position)
  {
    if (position < 1 || position > size)
    {
      cout << "Invalid position!" << endl;
      return;
    }

    int *newArr = nullptr;

    if (size - 1 > 0)
    {
      newArr = new int[size - 1];

      for (int i = 0; i < position - 1; i++)
      {
        newArr[i] = arr[i];
      }

      for (int i = position - 1; i < size - 1; i++)
      {
        newArr[i] = arr[i + 1];
      }
    }

    delete[] arr;

    arr = newArr;
    size--;

    // Adjust current position
    if (size == 0)
    {
      current = 0;
    }
    else if (current > size)
    {
      current = size;
    }
  }

  // Get element at a given position
  int get(int position)
  {
    if (position < 1 || position > size)
    {
      cout << "Invalid position!" << endl;
      return -1;
    }

    return arr[position - 1];
  }

  // Replace element at a given position with X
  void update(int X, int position)
  {
    if (position < 1 || position > size)
    {
      cout << "Invalid position!" << endl;
      return;
    }

    arr[position - 1] = X;
  }

  // Find X in the list
  bool find(int X)
  {
    for (int i = 0; i < size; i++)
    {
      if (arr[i] == X)
      {
        return true;
      }
    }

    return false;
  }

  // Return length of list
  int length() { return size; }

  // Move current to first element
  void start()
  {
    if (size > 0)
    {
      current = 1;
    }
  }

  // Move current to last element
  void tail()
  {
    if (size > 0)
    {
      current = size;
    }
  }

  // Move current one position forward
  void next()
  {
    if (current < size)
    {
      current++;
    }
  }

  // Move current one position backward
  void back()
  {
    if (current > 1)
    {
      current--;
    }
  }

  // Display list
  void display()
  {
    cout << "\nList: ";

    for (int i = 0; i < size; i++)
    {
      cout << arr[i] << " ";
    }

    cout << endl;

    if (current != 0)
    {
      cout << "Current position: " << current << endl;
      cout << "Current element: " << arr[current - 1] << endl;
    }
    else
    {
      cout << "Current position: None" << endl;
    }
  }

  // Destructor
  ~List() { delete[] arr; }
};
