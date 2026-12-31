
#include <iostream>
#include <string>

using namespace std;

class LinkedList
{
private:
    struct Node
    {
        int key;
        string value;
        Node *next;
        Node(int k, string v) : key(k), value(v), next(nullptr) {}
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

    // Insert an element at the head of the list without allowing duplicate keys
    int add(int key, string value)
    {
        Node *temp = head;

        // Check whether the key already exists in the list
        while (temp)
        {
            if (temp->key == key)
            {
                return -1; // Duplicate key
            }

            temp = temp->next;
        }

        Node *newNode = new Node(key, value);

        // Prepend the new node to the existing list
        newNode->next = head;
        head = newNode;

        return 0; // Success
    }

    // Remove the node containing the specified key
    int remove(int key)
    {
        if (head == nullptr)
        {
            return -1;
        }

        Node *removalNode = nullptr;

        if (head->key == key)
        {
            removalNode = head;
            head = head->next;
        }
        else
        {
            Node *temp = head;

            while (temp->next)
            {
                if (temp->next->key == key)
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

    // Return the value corresponding to the specified key
    string get(int key)
    {
        if (head == nullptr)
        {
            return "";
        }

        Node *searchNode = head;

        while (searchNode)
        {
            if (searchNode->key == key)
            {
                return searchNode->value;
            }

            searchNode = searchNode->next;
        }

        return ""; // Sentinel value to indicate not found
    }

    // Remove all nodes from the linked list
    void clear()
    {
        while (head)
        {
            Node *removalNode = head;
            head = head->next;
            delete removalNode;
        }
    }

    // Display all key-value pairs in the linked list
    void display()
    {
        Node *temp = head;

        cout << "[";
        while (temp)
        {
            cout << "(" << temp->key << ", " << temp->value << ")";

            if (temp->next)
            {
                cout << ", ";
            }

            temp = temp->next;
        }
        cout << "]";
    }

    int ret_key()
    {
        Node *temp = head;
        int *array[100];

        for (int j = 0; temp != nullptr; j++)
        {
            *(array + j) = temp->key;
            temp = temp->next;
        }
        return (array);
    }
};

class HashTable
{
private:
    LinkedList *table;
    int size;
    int capacity;

    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }

    // Calculate a valid array index, including for negative keys
    int hash(int key)
    {
        return ((key % capacity) + capacity) % capacity;
    }

public:
    HashTable()
    {
        capacity = 11; // Prime number

        // Dynamically allocate an array of linked lists (buckets)
        table = new LinkedList[capacity];

        size = 0;
    }

    ~HashTable()
    {
        // Deallocate the array of linked lists
        // Each LinkedList destructor automatically clears its own nodes
        delete[] table;
    }

    // Insert a key-value pair into the hash table
    void insert(int key, string value)
    {
        if (isFull())
        {
            cout << "Table is full." << endl;
            return;
        }

        int hashedIndex = hash(key);

        // Insert into the linked list at the calculated index
        // If a collision occurs, the new node is prepended to that list
        int success = (table + hashedIndex)->add(key, value);

        if (success == -1)
        {
            cout << "Duplicate keys not allowed." << endl;
            return;
        }

        size++;
    }

    // Remove the key-value pair containing the specified key
    void remove(int key)
    {
        if (isEmpty())
        {
            cout << "Table is empty." << endl;
            return;
        }

        int hashedIndex = hash(key);

        int success = (table + hashedIndex)->remove(key);

        if (success == -1)
        {
            cout << "Given key does not exist." << endl;
            return;
        }

        size--;
    }

    // Search for a key and return its value
    string get(int key)
    {
        if (isEmpty())
        {
            cout << "Table is empty." << endl;
            return "";
        }

        int hashedIndex = hash(key);

        string value = (table + hashedIndex)->get(key);

        if (value == "")
        {
            cout << "Given key does not exist." << endl;
        }

        return value;
    }

    // Display all buckets, including empty ones
    void display()
    {
        cout << "[\n";

        // Iterate through all buckets, not just the occupied elements
        for (int i = 0; i < capacity; i++)
        {
            cout << i << ": ";
            (table + i)->display();

            if (i < capacity - 1)
            {
                cout << ",";
            }

            cout << endl;
        }

        cout << "]\n";
    }
    // geteverything()

    void rehash(HashTable *old_hashtabale)
    {
        cout << "in the func" << endl;
        //  prime function
        int new_prime = 0;
        bool is_prime = false;

        for (int j = 5; !is_prime; j++)
        {
            is_prime = true;

            if (j % 2 == 0 || j % 3 == 0)
            {
                is_prime = false;
            }
            else
            {
                for (int i = 5; i * i <= j; i += 6)
                {
                    if (j % i == 0 || j % (i + 2) == 0)
                    {
                        is_prime = false;
                        break; // break as its not prime
                    }
                }
            }
            if (is_prime)
            {
                new_prime = j;
            }
        }
        capacity = new_prime;

        HashTable hashmap2;
        int *key = table->ret_key();

        for (int i = 0; i < capacity * 5; i++) // get value + INSERT INTO NEW HASHMAP
        {
            string tenp_data = table->get(*(key + i));
            hashmap2.insert(*(key + i), tenp_data);
        }

        HashTable temp = *old_hashtabale;
        old_hashtabale->~HashTable();

        temp = hashmap2;
        // cout << old_hashtabale << endl;
        // cout << temp << endl;
    }
};

int main()
{
    HashTable hashmap;

    cout << &hashmap << endl;

    hashmap.rehash(&hashmap);

    hashmap.insert(500, "Ahmad");
    hashmap.insert(52, "Basit");
    hashmap.insert(273, "Ali");
    hashmap.insert(77, "Muneeb");
    hashmap.insert(102, "Noman");
    hashmap.insert(123, "Omar");

    // Collision insertions
    hashmap.insert(49, "Usman");  // Collision at index 5
    hashmap.insert(60, "Hamza");  // Collision at index 5
    hashmap.insert(71, "Hassan"); // Collision at index 5
    hashmap.insert(63, "Zain");   // Collision at index 8
    hashmap.insert(74, "Saad");   // Collision at index 8

    // hashmap.display();

    // // Search example
    // string value = hashmap.get(60);

    return 0;
}
