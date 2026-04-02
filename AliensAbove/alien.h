#pragma once
/*
* ben ellis
* alien.h
* declarations for the Alien class
*/

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include "pixie.h"
#include "gameHeader.h"

using namespace sf;
using namespace std;

class Alien : public Pixie {
public:
    // Parameterized Constructor
    Alien(const string& filename, float x, float y);
    // Method to update the position in the desired direction

    void move(float moveX, float moveY) {
        Pixie::move(moveX, moveY);
    }

    Pixie* fireMissile();
    bool isFiring;
   
    void moveDown(float xMovement);
  

};

void destroyAlien(Alien*& alien);

