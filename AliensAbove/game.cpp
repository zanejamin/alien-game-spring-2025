#include "gameHeader.h"
#include "pixie.h"
#include "alien.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <iostream>


/*
 
* ben ellis
*game.cpp
* allowes to move the ship and fire a missle
*/


int main()
{
		srand(static_cast<unsigned>(time(NULL)));

	//  The "aliens" is the text in the title bar on the window. 
	RenderWindow window(VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "aliens!");
	window.setFramerateLimit(60);
	Pixie background("stars.jpg", 0.0f, 0.0f, BACKGROUND_PIXIE); // the background is a sprite, though we'll never move it around. 
	
	
	background.setScale(1.2f, 1.2f);
	
	// create sprite and texture it
	Pixie ship("ship.png", WINDOW_WIDTH / 1.5f, WINDOW_HEIGHT / 1.5f, PLAYER_SHIP_PIXIE);

	// initial position of the ship will be approx middle of screen
	Pixie missile("missile.png", 0.0f, 0.0f, PLAYER_MISSILE_PIXIE);
	bool isMissileInFlight = false; // used to know if a missile is 'on screen'. 
	bool gameOver = false; //game is till in effect
	bool shipVisible = true; //ship isnt destroyed

	//dynamically allocated aliens array
	Alien* aliens[ALIEN_COUNT];
	float alienY = 0.0f;
	float spacing = WINDOW_WIDTH / (float)ALIEN_COUNT;

	for (int i = 0; i < ALIEN_COUNT; i++) {
		float alienX = spacing * i + spacing / ONE_POINT_SIX;
		aliens[i] = new Alien("alien.bmp", alienX, alienY);
		
	}

	vector<Pixie*> alienMissiles;
	Clock alienMoveClock;
	const Time alienMoveInterval = seconds(1);
	bool movingRight = true;
	
	sf::SoundBuffer buffer;
	if (!buffer.loadFromFile("C:\\Users\\zanej\\source\\repos\\aliens-above-zanejamin\\AliensAbove\\YIPPEE.wav")) {
		cout << "failed" << endl;
		return -1;
	}
	sf::Sound sound(buffer);
	sound.setBuffer(buffer);

	while (window.isOpen())
	{
		// check all the window's events that were triggered since the last iteration of the loop
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>()) // Did the user kill the window by pressing the "X"?
				window.close();
			else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) // did the user press a key on the keyboard?
			{
				if (keyPressed->scancode == sf::Keyboard::Scancode::Space)
				{
					if (!isMissileInFlight) // Simplify the launch condition
					{
						missile.setPosition(ship.getX(), ship.getY() - SHIP_MISSILE); // Position missile above the ship
						sound.play();
						isMissileInFlight = true;
					}
				}
			}
		}

		if (!gameOver) {
				window.clear();
				background.draw(window);
				// Draw the ship only if it is visible
				if (shipVisible) {
					moveShip(ship); // Move the ship based on user input (assumed implemented)
					ship.draw(window);
				}

			if (isMissileInFlight)
			{
				
				missile.move(0, -10.0f);
				missile.draw(window);

				if (missile.getY() < 0)
				{
					isMissileInFlight = false;
				}

			}
			//check for alien & missile collision
			for (int i = 0; i < ALIEN_COUNT; i++) {
				if (aliens[i] != nullptr && isMissileInFlight) {
					if (missile.checkCollision(*aliens[i])) {
						destroyAlien(aliens[i]);
						delete aliens[i];
						aliens[i] = nullptr;
						isMissileInFlight = false;
						break;
					}
				}
			}
			//randomly shoot missiles from aliens
			if (rand() % 100 < 101) {
				int shootingAlien = rand() % ALIEN_COUNT;
				if (aliens[shootingAlien] != nullptr) {
					Pixie* alienMissile = aliens[shootingAlien]->fireMissile();
					if (alienMissile != nullptr) {
						alienMissiles.push_back(alienMissile);
					}
				}
			}
			//move and draw aliens
			for (size_t i = 0; i < alienMissiles.size(); i++) {
				alienMissiles[i]->move(0, 2.0f);
				alienMissiles[i]->draw(window);

				// Check for collisions with the ship
				if (ship.checkCollision(*alienMissiles[i])) {
					std::cout << "Ship is no more!" << std::endl;
					shipVisible = false;
					gameOver = true;
					delete alienMissiles[i];
					alienMissiles.erase(alienMissiles.begin() + i);
					i--;
				}
				else if (alienMissiles[i]->getY() > WINDOW_HEIGHT) {
					delete alienMissiles[i];
					alienMissiles.erase(alienMissiles.begin() + i);
					i--;
				}
			}


			Time elapsed = alienMoveClock.getElapsedTime();
			if (elapsed >= alienMoveInterval) {
				// Determine new direction if necessary
				bool shouldChangeDirection = false;

				if (movingRight) {
					
					if (aliens[ALIEN_COUNT - 1] == nullptr || (aliens[ALIEN_COUNT - 1]->getX() >= WINDOW_WIDTH - FIFTY)) {
						shouldChangeDirection = true;
					}
				}
				else {
					
					if (aliens[0] == nullptr || (aliens[0]->getX() <= FIFTY)) {
						shouldChangeDirection = true;
					}
				}

				// Change movement direction if necessary
				if (shouldChangeDirection) {
					movingRight = !movingRight; // Toggle direction
				}

				//move aliens down and check if aliens reach ship
				for (int i = 0; i < ALIEN_COUNT; i++) {
					if (aliens[i] != nullptr) {
						aliens[i]->moveDown(movingRight ? X_MOVEMENT : -X_MOVEMENT);

						// Game-over condition if any alien reaches the ship
						if (aliens[i]->getY() >= ship.getY()) {
							gameOver = true;
							std::cout << "Game Over! You lost!" << std::endl;
							return 0; // Exit the game
						}
					}
				}
				alienMoveClock.restart(); // Reset the clock after moving
			}
			//draw remaining aliens
			for (int i = 0; i < ALIEN_COUNT; i++) {
				if (aliens[i] != nullptr) {
					aliens[i]->draw(window);
				}
			}

			// Victory condition
			bool allAliensDestroyed = true;
			for (int i = 0; i < ALIEN_COUNT; i++) {
				if (aliens[i] != nullptr) {
					allAliensDestroyed = false;
					break;
				}
			}
			if (allAliensDestroyed) {
				std::cout << "You win!" << std::endl;
				gameOver = true;
			}

			// Display the frame
			window.display();

		 // end body of animation loop
		}
	}
	//clean up aliens
	for (int i = 0; i < ALIEN_COUNT; i++) {
		delete aliens[i];
	}
	return 0;
}

