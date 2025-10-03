
#include <iostream>
#include "OrderedArray.h"
#include "UnorderedArray.h"

using namespace std;

int main()
{
    // 0) UnorderedArray: expand demo //
    cout << "=== Testing UnorderedArray (expand) ===" << endl;
    UnorderedArray<int> uarr(3);

    uarr.push(5);
    uarr.push(15);
    uarr.push(25);
    uarr.push(35); // Should expand here (3 -> 4)
    uarr.push(45); // Should expand here (4 -> 8)
    uarr.push(55);
    uarr.push(65);

    cout << "Unordered array contents: ";
    for (int i = 0; i < uarr.GetSize(); ++i)
    {
        cout << uarr[i] << " ";
    }
    cout << endl << endl;

    // 1) OrderedArray: expand demo 
    cout << "=== Testing OrderedArray (expand) ===" << endl;
    OrderedArray<int> array(3);

    array.push(3);
    array.push(53);
    array.push(83);
    array.push(23); // Should expand here (3 -> 4)
    array.push(82); // Should expand here (4 -> 8)

  
    cout << "Ordered array contents: ";
    for (int i = 0; i < array.GetSize(); i++)
    {
        cout << array[i] << " ";
    }
    cout << endl;

    cout << "Search for 53 was found at index: ";
    cout << array.search(53) << endl;

    cout << "Search for 23 was found at index: ";
    cout << array.search(23) << endl;

    // 2) OrderedArray: no-duplicates demo
    cout << "\n=== Testing OrderedArray (no duplicates) ===" << endl;
    OrderedArray<int> noDupArray(2, false);

    noDupArray.push(50);
    noDupArray.push(20);
    noDupArray.push(80);
    noDupArray.push(30);
    noDupArray.push(20);  // Duplicate - will NOT be inserted
    noDupArray.push(90);

    cout << "No duplicate array contents: ";
    for (int i = 0; i < noDupArray.GetSize(); i++)
    {
        cout << noDupArray[i] << " ";
    }
    cout << endl;

    system("pause");
    return 0;
}

