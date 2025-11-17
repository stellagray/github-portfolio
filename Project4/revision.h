//
//  revision.h
//  Project4
//
//  Created by Stella Gray on 6/4/24.
//

#ifndef revision_h
#define revision_h

#include <iostream>
#include <fstream>
using namespace std;

//revise: This function takes the content of a file A and a revision file, and will apply the instructions in the revision file to produce a new file A'. Each day, every device will use this function to update the previous day's inventory file.
bool revise(istream& fold, istream& frevision, ostream& fnew); //start on this function


//createRevision: This function takes the contents of two files, A and A', and produces a revision file containing instructions for converting A into A'. Each day, Mallmart will use this function at their corporate headquarters to create a new revision file that they will then send to all the devices.
void createRevision(istream& fold, istream& fnew, ostream& frevision);

#endif /* revision_h */
