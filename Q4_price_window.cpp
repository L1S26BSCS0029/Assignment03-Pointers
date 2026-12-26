
/*
 * Name       : AHMED SHAHZAD
 * Reg No     : L1S26BSCS0029
 * Assignment : 03 - Pointers
 * Question   : Q4 - Price Window
*/

#include <iostream>
#include <fstream>
using namespace std;

int windowSum(const int* start, int len);
const int* highest(const int* first, const int* last);

int main()
{

    ifstream inFile("prices.txt");

    if (!inFile) 
    {
        cout << "prices.txt not found!" << endl;
        return 0;
    }

    int w = 0;

    if (!(inFile >> w) || w <= 0) 
    {
        cout << "Invalid window size!\n";
        return 0;
    }

    int prices[60] = {};
    int n = 0;

    while (n < 60 && inFile >> prices[n]) 
    {
        n++;
    }

    inFile.close();

    if (n < w)
    {
        cout << "Not enough prices!\n";
        return 0;
    }

    ofstream outFile("windows.txt");

    int bestTotal = windowSum(prices, w);
    int bestStart = 0;

    for (int k = 0; k <= n - w; k++)
    {

        int total = windowSum(prices + k, w);

        outFile << "Days " << k + 1 << "-" << k + w
            << ": " << total << endl;

        if (total > bestTotal)
        {
            bestTotal = total;
            bestStart = k;
        }
    }

    outFile.close();

    const int* p = highest(prices, prices + n - 1);

    int day = (p - prices) + 1;

    cout << "Days read: " << n << endl;
    cout << "Window size: " << w << endl;

    cout << "Best window: days " << bestStart + 1
        << "-" << bestStart + w
        << ", total " << bestTotal << endl;

    cout << "Average in best window: "
        << (double)(bestTotal) / w << endl;

    cout << "Highest price: " << *p
        << " on day " << day << endl;

    return 0;
}

int windowSum(const int* start, int len) 
{

    int sum = 0;

    const int* p = start;

    while (p < start + len) 
    {
        sum = sum + *p;
        p++;
    }

    return sum;
}

const int* highest(const int* first, const int* last)
{

    const int* maxPtr = first;

    for (const int* p = first; p <= last; p++) 
    {

        if (*p > *maxPtr)
        {
            maxPtr = p;
        }
    }

    return maxPtr;
}
