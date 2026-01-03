#include <iostream>
#include <stack>
#include <chrono>

using namespace std;
using namespace chrono;

//move counter
long long recursiveMoves = 0;
long long iterativeMoves = 0;

void towerOfHanoiRecursive(int n, char fromRod, char toRod, char auxRod)
{
    if (n == 1)
    {
        recursiveMoves++;
        return;
    }

    towerOfHanoiRecursive(n - 1, fromRod, auxRod, toRod);
    recursiveMoves++;
    towerOfHanoiRecursive(n - 1, auxRod, toRod, fromRod);
}

void moveDisk(stack<int> &from, stack<int> &to)
{
    int fromTop = from.empty() ? -1 : from.top();
    int toTop = to.empty() ? -1 : to.top();

    if (from.empty())
    {
        from.push(to.top());
        to.pop();
    }
    else if (to.empty())
    {
        to.push(from.top());
        from.pop();
    }
    else if (fromTop > toTop)
    {
        from.push(to.top());
        to.pop();
    }
    else
    {
        to.push(from.top());
        from.pop();
    }

    iterativeMoves++;
}

void towerOfHanoiIterative(int n)
{
    stack<int> src, aux, dest;

    for (int i = n; i >= 1; i--)
        src.push(i);

    char s = 'S', a = 'A', d = 'D';

    if (n % 2 == 0)
        swap(d, a);

    long long totalMoves = (1LL << n) - 1;

    for (long long i = 1; i <= totalMoves; i++)
    {
        if (i % 3 == 1)
            moveDisk(src, dest);
        else if (i % 3 == 2)
            moveDisk(src, aux);
        else
            moveDisk(aux, dest);
    }
}

int main()
{
    int n;
    cout << "Enter number of disks: ";
    cin >> n;

    //recursive timer
    auto startRec = high_resolution_clock::now();
    towerOfHanoiRecursive(n, 'A', 'C', 'B');
    auto endRec = high_resolution_clock::now();
    auto recTime = duration_cast<microseconds>(endRec - startRec);

    //iterative timer
    auto startItr = high_resolution_clock::now();
    towerOfHanoiIterative(n);
    auto endItr = high_resolution_clock::now();
    auto itrTime = duration_cast<microseconds>(endItr - startItr);

    cout << "Number of disks: " << n << endl;

    cout << "\nRecursive Method:\n";
    cout << "Total moves: " << recursiveMoves << endl;
    cout << "Execution time: " << recTime.count() << " microseconds\n";

    cout << "\nIterative Method:\n";
    cout << "Total moves: " << iterativeMoves << endl;
    cout << "Execution time: " << itrTime.count() << " microseconds\n";

    cout << "\nTime Complexity:\n";
    cout << "Both methods: O(2^n)\n";

    return 0;
}
