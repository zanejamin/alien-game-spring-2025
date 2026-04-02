#include "alien.h"
#include <stdlib.h>
#include <time.h>

void destroyAlien(Alien*& alien) {
    delete alien;
    alien = nullptr;
}

Alien::Alien(const string& filename, float x, float y) : Pixie(filename, x, y, UNDEFINED_PIXIE) {
    isFiring = false;
}

Pixie* Alien::fireMissile() {
    if (!isFiring) {
        Pixie* missile = new Pixie("missile.bmp", getX(), getY(), UNDEFINED_PIXIE);
        isFiring = true;
        return missile;
    }
    return nullptr;
}
//moves down 
void Alien::moveDown(float xMovement) {
    Pixie::move(0, 20);
    Pixie::move(xMovement, 0);
}
