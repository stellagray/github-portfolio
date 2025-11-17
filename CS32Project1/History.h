//
//  History.h
//  CS32Project1
//
//  Created by Stella Gray on 4/9/24.
//

#ifndef History_h
#define History_h
#include "globals.h"

class History
    {
      public:
        History(int nRows, int nCols);
        bool record(int r, int c);
        void display() const;
    private:
        int m_nRows;
        int m_nCols;
        int m_intGrid[MAXROWS][MAXCOLS]; //integer array to store values
    };

#endif /* History_h */
