
/*
 * Name       : AHMED SHAHZAD
 * Reg No     : L1S26BSCS0029
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

// row[i]
void loadSeats(int* row, int n);

// moving pointer, no [ ]
void saveSeats(const int* row, int n);

// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);

// moving pointer, no [ ]
void markSeats(int* first, int count, int value);

// *(row + i), no [ ]
int  countFree(const int* row, int n);

int main() {
    const int n = 20;
    int row[n];
    int choice;

    loadSeats(row, n);

    do {
        cout << "\n===== Seat Booking =====\n";
        cout << "1. Show seats\n";
        cout << "2. Book seats\n";
        cout << "3. Cancel seats\n";
        cout << "4. Count free seats\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Seats: ";

            for (int i = 0; i < n; i++) {
                if (row[i] == 1)
                    cout << "X";
                else
                    cout << ".";
            }

           // cout << endl;
        }

        else if (choice == 2) 
        {
            int start, count;

            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (start < 1 || count < 1 ||
                start > n || count > n - start + 1) {
                cout << "Invalid seats!"; // << endl;
            }
            else if (!allSame(row + start - 1, count, 0)) {
                cout << "Seats not available!";//  << endl;
            }
            else {
                markSeats(row + start - 1, count, 1);
                saveSeats(row, n);

                cout << "Booked seats " << start << " to "
                    << start + count - 1 << ".";// << endl;
            }
        }

        else if (choice == 3) {
            int start, count;

            cout << "Enter first seat and how many: ";
            cin >> start >> count;

            if (start < 1 || count < 1 ||
                start > n || count > n - start + 1) {
                cout << "Invalid seats!";// << endl;
            }
            else if (!allSame(row + start - 1, count, 1)) {
                cout << "Those seats are not all booked!";// << endl;
            }
            else {
                markSeats(row + start - 1, count, 0);
                saveSeats(row, n);

                cout << "Cancelled seats " << start << " to "
                    << start + count - 1 << ".";// << endl;
            }
        }

        else if (choice == 4) {
            cout << "Free seats: " << countFree(row, n);// << endl;
        }

        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }

        else {
            cout << "Invalid choice!";
        }

    } while (choice != 5);

    return 0;
}


void loadSeats(int* row, int n)
{
    ifstream fin("seats.txt");

    if (!fin) {
        for (int i = 0; i < n; i++) {
            row[i] = 0;
        }
    }
    else {
        for (int i = 0; i < n; i++) {
            if (!(fin >> row[i])) {
                row[i] = 0;
            }
        }
    }

    fin.close();
}

void saveSeats(const int* row, int n) 
{
    ofstream fout("seats.txt");

    const int* p = row;

    for (int i = 0; i < n; i++) {
        fout << *p << " ";
        p++;
    }

    fout.close();
}

bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++) {
        if (*(first + i) != value) {
            return false;
        }
    }

    return true;
}

void markSeats(int* first, int count, int value) {
    int* p = first;

    for (int i = 0; i < count; i++) {
        *p = value;
        p++;
    }
}

int countFree(const int* row, int n) {
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (*(row + i) == 0) {
            count++;
        }
    }
  return count;
}
