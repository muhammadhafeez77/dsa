#include <iostream>
using namespace std;

int print_table(int n, int m, int start)
{
    if (start > m)
    {
        return 0;
    }
    cout << n << " x " << start << " = " << n * start << endl;
    print_table(n, m, start + 1); // Recursive case
    return 0;
}
int power_function(int value, int power, int condition = 1)
{
    condition = power;
    int sum = 1;
    if (condition == 0)
    {
        return sum;
    }

    sum = value * power_function(value, power - 1, condition); // Recursive case
}

int main()
{
    //=======================================================    PRINT TABLE

    int n = 2, m = 10;
    print_table(n, m, 1);

    //=======================================================    PRINT POWER OF A VALUE
    int value = 4, power = 3;

    int result = power_function(value, power);

    cout << "\n"
         << value << " ^ " << power << " = " << result << endl;

    //=======================================================    COUNT NUMBER OF ODD VALUE IN LINKED LIST

    return 0;
}
