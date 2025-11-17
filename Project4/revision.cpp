//
//  revision.cpp
//  Project4
//
//  Created by Stella Gray on 6/4/24.
//

#include "revision.h"
#include "hashtable.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

//function from spec
bool getInt(istream& inf, int& n)
{
    char ch;
    if (!inf.get(ch)  ||  !isascii(ch)  ||  !isdigit(ch))
        return false;
    inf.unget();
    inf >> n;
    return true;
}

//function from spec
bool getCommand(istream& inf, char& cmd, char& delim, int& length, int& offset)
{
    if (!inf.get(cmd))
    {
        cmd = 'x';  // signals end of file
        return true;
    }
    switch (cmd)
    {
      case '+':
        return inf.get(delim).good();
      case '#':
        {
            char ch;
            return getInt(inf, offset) && inf.get(ch) && ch == ',' && getInt(inf, length);
        }
      case '\r':
      case '\n':
        return true;
    }
    return false;
}

void addCharacters(istream& frevision, ostream& fnew, char delim) //function to add specified number of characters
{
    char c = 0;
    while ((c = frevision.get())!= delim) //advances until hitting close delimeter
    {
        fnew << c; //writing character to stream
    }
}

void copyCharacters(istream& fold, ostream& fnew, int length, int offset) //function to copy specified number of characters
{
    fold.clear(); // clear any error flags
    fold.seekg(offset); // seek to the correct position
    for (int i = 0; i < length; i++)
    {
        char c; //holds character being read
        if (fold.get(c)) { //attempting to get character from input stream
            fnew << c; //if succesful attempt, write this character to the output stream
        } else {
            //break for errors, aka reading failed
            break;
        }
    }
}


//revise: This function takes the content of a file A and a revision file, and will apply the instructions in the revision file to produce a new file A'. Each day, every device will use this function to update the previous day's inventory file.
bool revise(istream& fold, istream& frevision, ostream& fnew)
{
    int length; //how many characters to read, if command is copy command
    int offset; //where to start reading if the command is copy
    char cmd; //character of command
    char delim; //what character to use to start and stop creating
    
    while (getCommand(frevision, cmd, delim, length, offset)) {
        switch(cmd)
        {
            case '+': //adding characters
                addCharacters(frevision, fnew, delim);
                break;
            case '#'://copying characters
                copyCharacters(fold, fnew, length, offset);
                break;
            case 'x':
                return true; //succesfully got to end of file
            case '\r':
            case '\n':
                break; //do-nothing command
            default:
                return false; //invalid command
        }
    }
    return false;
}

void createRevision(istream& fold, istream& fnew, ostream& frevision) {
    //reading in contents of old and new files
    string oldContent((istreambuf_iterator<char>(fold)), istreambuf_iterator<char>());
    string newContent((istreambuf_iterator<char>(fnew)), istreambuf_iterator<char>());

    const int N = 8; //defining byte length of sequences to run through

    HashTable sequenceOffsets; //hashtable storing sequencing offsets
    
    // for all consecutive N-character sequences in the old file's string, insert that N-character sequence and the offset F where it was found in the old file's string, into the hash table
    for (int i = 0; i <= oldContent.size() - N; ++i) {
        string sequence = oldContent.substr(i, N);
        if (sequenceOffsets.get(sequence) == -1) { //insert if not already present
            sequenceOffsets.insert(sequence, i);
        }
    }

    int j = 0;
    while (j < newContent.size()) {
        string currentSequence = newContent.substr(j, N); //extracting sequence of length N from newContent
        int offset = sequenceOffsets.get(currentSequence); //get offset of the sequence from the hash table
        if (offset != -1) { //if matching sequence is found in existing hashtable
            int matchLength = N;
            while (j + matchLength < newContent.size() &&
                   offset + matchLength < oldContent.size() &&
                   newContent[j + matchLength] == oldContent[offset + matchLength]) { //determining length of match
                matchLength++;
            }
            frevision << "#" << offset << "," << matchLength; //write matching sequence to revision file
            j += matchLength; //move index by length of matched sequence
        } else { //case for if no match is found
            int addStart = j;
            while (j < newContent.size()) { //getting all consecutive characters until a match is found or we have gone through all of newContent
                currentSequence = newContent.substr(j, N);
                if (sequenceOffsets.get(currentSequence) != -1 || j >= newContent.size()) {
                    break; //exit the loop if a match is found
                }
                j++; //move to next character
            }
            frevision << "+/" << newContent.substr(addStart, j - addStart) << "/"; //writing the new characters to revision file with the delimeter i choose which is "/"
        }
    }
}
