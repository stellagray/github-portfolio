//
//  Game.h
//  CS32Project1
//
//  Created by Stella Gray on 4/8/24.
//

#ifndef Game_h
#define Game_h
#include <string>
using namespace std;

class City;

class Game
{
  public:
        // Constructor/destructor
    Game(int rows, int cols, int nTooters);
    ~Game();

        // Mutators
    void play();

  private:
    City* m_city;
};

//Auxiliary function declaration
int decodeDirection(char dir);

#endif /* Game_h */


