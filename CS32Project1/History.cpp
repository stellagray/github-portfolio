//
//  History.cpp
//  CS32Project1
//
//  Created by Stella Gray on 4/9/24.
//

#include <stdio.h>
#include <iostream>
#include "History.h"
using namespace std;

History::History(int nRows, int nCols)
: m_nRows(nRows), m_nCols(nCols)
{
    int r,c;
    for (r = 0; r < m_nRows; r++)
        for (c = 0; c < m_nCols; c++)
            m_intGrid[r][c] = 0;
}

bool History::record(int r, int c)
{
    if (r < 1 || c < 1 || r > m_nRows || c > m_nCols) //returning false if its out of range
        return false;
    m_intGrid[r-1][c-1]++;
    return true;
}

void History::display() const
{
    clearScreen();
    int r,c;
    for (r = 0; r < m_nRows; r++)
    {
        for (c=0; c < m_nCols; c++)
        {
            int counter = m_intGrid[r][c];
            char printer = '.';
            if (counter >= 26)
                printer = 'Z';
            else if (counter > 0)
                printer = 'A' + counter-1;
            cout << printer;
        }
        cout << endl;
    }
    cout << endl;
}
