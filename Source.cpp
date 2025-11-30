#include <iostream>
#include <iomanip>
#include <time.h>
#include <Windows.h>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** a, const int rowCount, const int colCount);

int CountColumnsWithZero(int** a, const int rowCount, const int colCount);
void FindRowWithLongestSeries(int** a, const int rowCount, const int colCount, int& rowIndex);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned)time(NULL));

    int Low = -5;
    int High = 10;

    int rowCount, colCount;

    cout << "rowCount = "; cin >> rowCount;
    cout << "colCount = "; cin >> colCount;

    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    Print(a, rowCount, colCount);

    // PART 1 
    int zeroColumns = CountColumnsWithZero(a, rowCount, colCount);
    cout << " ≥льк≥сть стовпц≥в, що м≥ст€ть хоча б один нуль = " << zeroColumns << endl;

    // PART 2 
    int rowIndex;
    FindRowWithLongestSeries(a, rowCount, colCount, rowIndex);
    cout << "–€док з найдовшим набором р≥вних елемент≥в = " << rowIndex << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

void Print(int** a, const int rowCount, const int colCount)
{
    cout << endl;
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// PART 1 Ч ѕовертаЇ к≥льк≥сть стовпц≥в, де Ї хоча б один 0

int CountColumnsWithZero(int** a, const int rowCount, const int colCount)
{
    int count = 0;

    for (int j = 0; j < colCount; j++)
    {
        for (int i = 0; i < rowCount; i++)
        {
            if (a[i][j] == 0)
            {
                count++;
                break;          // переходимо до наступного стовпц€
            }
        }
    }

    return count;
}

// PART 2 Ч визначаЇ номер р€дка з найдовшою сер≥Їю

void FindRowWithLongestSeries(int** a, const int rowCount, const int colCount, int& rowIndex)
{
    int bestRow = 0;
    int bestLen = 1;

    for (int i = 0; i < rowCount; i++)
    {
        int currentLen = 1;

        for (int j = 1; j < colCount; j++)
        {
            if (a[i][j] == a[i][j - 1])
            {
                currentLen++;
                if (currentLen > bestLen)
                {
                    bestLen = currentLen;
                    bestRow = i;
                }
            }
            else
            {
                currentLen = 1;
            }
        }
    }

    rowIndex = bestRow;
}
