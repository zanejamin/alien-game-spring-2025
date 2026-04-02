#pragma once
/*
* ben ellis
* pixie.h
* declrations of pixie class
*/

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

using namespace sf;
using namespace std;

// Constants defining types of Pixies
const int UNDEFINED_PIXIE = 0;
const int PLAYER_SHIP_PIXIE = 1;
const int PLAYER_MISSILE_PIXIE = 2;
const int BACKGROUND_PIXIE = 3;


class Pixie {
private:
    Texture* texture; // Pointer to Texture object
    Sprite* sprite; // Pointer to Sprite object
    static int nextPixieID; // Static variable for assigning IDs
    int myID; // ID of this Pixie
    int pixieType; // Type of game object this Pixie holds

public:
    // Parameterized Constructor
    Pixie(const string& filename, float x, float y, int type);

    // Destructor
    ~Pixie();

    // Method to draw the Pixie on the window
    void draw(RenderWindow& window);

    // Movement and positioning methods
    void move(float x, float y);
    void setPosition(float x, float y);
    void setTextureSourceFile(const string& filename);

    // Add the following method declaration
    void setScale(float xScale, float yScale);

  

    // Getters
    float getX() const { return sprite->getPosition().x; }
    float getY() const { return sprite->getPosition().y; }
    Sprite* getSprite() const { return sprite; }

    bool checkCollision(Pixie& with);

    // Method to check if the Pixie is offscreen
    bool isOffScreen() const {
        return sprite->getPosition().y < 0;
    }
};