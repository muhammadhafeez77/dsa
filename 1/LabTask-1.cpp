#include <iostream>
using namespace std;

// /*  //77//Task-1 */

int removeDuplicates(int *arr, int n)
{
  int value_holder, value_checker;

  for (int i = 0; i < n; i++)
  {
    value_holder = *(arr + i);

    for (int j = i + 1; j < n; j++)
    {
      value_checker = *(arr + j);
      if (value_checker == value_holder)

      {
        for (int k = j; k < n - 1; k++)
        {
          *(arr + k) = *(arr + (k + 1));
        }
        n--;
        j--;
      }
    }
  }

  return n;
}

int main()
{
  cout << "\t\t\t------Task-1------\n\n";

  int size;
  int array[] = {4, 2, 4, 7, 2, 9, 4};
  int length = sizeof(array) / sizeof(array[0]);

  cout << " Original Array  : ";
  for (int i = 0; i < length; i++)
  {
    cout << "  " << *(array + i);
  }
  size = removeDuplicates(&(array[0]), length);

  cout << "\n\n Result : ";
  for (int i = 0; i < size; i++)
  {
    cout << " " << *(array + i);
  }

  return 0;
}

// /*  //77//Task-2 */
// int main()
//{
//  cout << "\t\t\t------Task-2------\n\n";
//
//  int array[] = {10, 8, 5, 10, 3, 5};
//  int *ptr = &array[0];
//  int length = sizeof(array) / sizeof(array[0]);
//  int smallest = *ptr, second_smallest;
//
//  cout << " Original Array  : ";
//  for (int i = 0; i < length; i++)
//  {
//    cout << "  " << *(array + i);
//  }
//  for (int i = 0; i < length; i++)
//  {
//    int current = *(ptr + i);
//
//    if (current < second_smallest && current != smallest)
//    {
//      second_smallest = current;
//    }
//    if (smallest > second_smallest)
//    {
//      int temp = smallest;
//      smallest = second_smallest;
//      second_smallest = temp;
//    }
//    current = 0;
//  }
//  cout << " \n Smallest : " << smallest;
//  cout << " \n Second Smallest : " << second_smallest;
//
//  ptr = nullptr;
//  return 0;
//}

// /*  //77//Task-3 */
//
// void rearrangeArray(int *arr, int size)
//{
//  bool flag = true;
//  int value1, value2, value3;
//
//  while (flag)
//  {
//    for (int i = 0; i < size; i++)
//    {
//      value1 = *(arr + i);
//
//      for (int j = 1; j < size - 1; j++)
//      {
//        value2 = *(arr + j);
//        value3 = *(arr + (j + 1));
//        if (value3 < value2)
//        {
//          int temp = *(arr + j);
//          *(arr + j) = *(arr + (j + 1));
//          *(arr + (j + 1)) = temp;
//        }
//      }
//
//      value1 = *(arr + i);
//      value2 = *(arr + (i + 1));
//      if (value2 < value1)
//      {
//        int temp = *(arr + i);
//        *(arr + i) = *(arr + (i + 1));
//        *(arr + (i + 1)) = temp;
//      }
//    }
//    flag = false;
//  }
//}
// int main()
//{
//  cout << "\n\t\t\t------Task-3------\n\n";
//  int array[] = {4, -2, 7, -8, 3, -1, 5};
//  int length = sizeof(array) / sizeof(array[0]);
//
//  cout << " Original Array  : ";
//  for (int i = 0; i < length; i++)
//  {
//    cout << "  " << *(array + i);
//  }
//  rearrangeArray(&array[0], length);
//
//  cout << "\n\n Result : ";
//  for (int i = 0; i < length; i++)
//  {
//    cout << "  " << *(array + i);
//  }
//  return 0;
//}
