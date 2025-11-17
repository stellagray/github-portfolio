//
//  hashtable.h
//  Project4
//
//  Created by Stella Gray on 6/7/24.
//

#ifndef hashtable_h
#define hashtable_h

#include <stdio.h>
#include <string>
#include <functional>
#include <vector>
#include <list>
#include <utility>
using namespace std;

const int NUM_BUCKETS = 128; //number of buckets in the hash table

unsigned int stringHash(const string& hashMe) //function generates hash value from given string
{
    hash<string> str_hash; //creates a string hasher
    size_t hashValue = str_hash(hashMe); //hash the string
    unsigned int bucketNum = hashValue % NUM_BUCKETS; //computes bucket number
    return bucketNum;
}

class HashTable
{
private:
    vector<list<pair<string, int>>> buckets; //vector to store key-value pairs
public:
    HashTable() : buckets(NUM_BUCKETS) {} //hash table constructor
    
    void insert(const string& key, int value) { //function for inserting key-value pair into the hash table
        unsigned int bucketNum = stringHash(key);
        buckets[bucketNum].push_back(make_pair(key, value));
    }
    
    int get(const string& key) { //function for retrieving value associated with a given key
        unsigned int bucketNum = stringHash(key);
        for (const auto& pair : buckets[bucketNum]) {
            if (pair.first == key) {
                return pair.second; //returns a value if key is found
            }
        }
        return -1; //key not found
    }
};

#endif /* hashtable_h */
