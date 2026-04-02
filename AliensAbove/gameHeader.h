#pragma once
/*

* ben ellis
* gameHeader.h
* declrations of variables
*/

#include <iostream>
using namespace std;
// these two lines are specific to the SFML graphics library. 
#include <SFML/Graphics.hpp> 
#include "pixie.h"
using namespace sf;

const float DISTANCE = 5.0f; // When the ship moves it moves 5 pixels at a time. 
const int WINDOW_WIDTH = 800; // window is 800 pixels wide
const int WINDOW_HEIGHT = 600;// window is 600 pixels vertically "high"
const double ONE_POINT_SIX = 1.6; //const for 1.6
const float X_MOVEMENT = 50.0f; // 50.0 for movement horizont
const int FIFTY = 50;
const int NEGITIVE_FIFTY = -50;
const int TWENTY = 20; //const for 20
const int ALIEN_COUNT = 10; // number of aliens
const int SHIP_MISSILE = 10;

// Game Functions
void moveShip(Pixie& ship);