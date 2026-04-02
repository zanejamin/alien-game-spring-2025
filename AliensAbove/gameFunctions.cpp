#include "gameHeader.h"
#include "pixie.h"
#include <SFML/Audio.hpp>
/*
* ben ellis
*  gameFunctions.cpp
*     - The functions for the game program are in this file.
// note: a Sprite represents an image on screen. A sprite knows and remembers its own position
// ship.move(offsetX, offsetY) adds offsetX, offsetY to 
// the current position of the ship. 
// x is horizontal, y is vertical. 
// 0,0 is in the UPPER LEFT of the screen, y increases DOWN the screen
/*
*  moveShip - This function is called to handle a keyPress event. 
*     Keyboard input is detected and ship is moved.
*   ** Part of the lab is to also handle firing a missile **
*  INPUT: The ship sprite is passed.  This merely a drawn object on the screen.
*  RETURN: None
*/
void moveShip(Pixie& ship)
{
    if (Keyboard::isKeyPressed(Keyboard::Key::Left)) {
        // Check boundaries to avoid moving off the left edge
        if (ship.getX() > 0) {
            ship.move(-DISTANCE, 0); 
        }
    }
    else if (Keyboard::isKeyPressed(Keyboard::Key::Right)) {
        sf::FloatRect bounds = ship.getSprite()->getGlobalBounds();
        // Check boundaries to avoid moving off the right edge
        if (ship.getX() + bounds.size.x < WINDOW_WIDTH) {
            ship.move(DISTANCE, 0); 
        } 
    }
}

