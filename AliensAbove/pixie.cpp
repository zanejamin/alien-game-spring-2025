#include "pixie.h"
/*
* ben ellis
*pixie.cpp
* defines functions for draw move position texture setscale
*/
// Initialize static member
int Pixie::nextPixieID = 0;

// Parameterized Constructor
Pixie::Pixie(const string& filename, float x, float y, int type) {
    texture = new Texture(); 
    if (!texture->loadFromFile(filename)) {
        cout << "Unable to load texture from file: " << filename << endl;
    }
    sprite = new Sprite(*texture);
    sprite->setPosition({ x, y }); 
    pixieType = type;
}

// Destructor
Pixie::~Pixie() {
    delete sprite;
    delete texture; // Clean up texture
}

// Method to draw the Pixie on the window
void Pixie::draw(RenderWindow& window) {
    window.draw(*sprite); 
}

// Method to move the sprite
void Pixie::move(float x, float y) {
    sprite->move({ x, y }); 
}

// Method to set the position
void Pixie::setPosition(float x, float y) {
    sprite->setPosition({ x, y }); 
}

// Set texture from file
void Pixie::setTextureSourceFile(const string& filename) {
    if (texture->loadFromFile(filename)) {
        sprite->setTexture(*texture); 
    }
}

// Implement the setScale method here
void Pixie::setScale(float xScale, float yScale) {
    sprite->setScale({ xScale, yScale }); 
}

bool Pixie::checkCollision(Pixie& with) {
    FloatRect bounds = sprite->getGlobalBounds();
    FloatRect withBounds = with.sprite->getGlobalBounds();

    if (const optional intersection = bounds.findIntersection(withBounds)) {
        cout << "Hit\n";
        return true;
    }
    else {
        return false;
    }
}