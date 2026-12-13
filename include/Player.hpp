#pragma once
#include "SpriteObject.hpp"

class Player : public SpriteObject {
	int currentDirection;
	bool movingUp;
	bool movingDown;
	bool movingLeft;
	bool movingRight;
	float movementSpeed;
public:
	Player(std::string filepath, int frames, int directions);
	void handleInput(const sf::Event& event);
	void update(float deltaTime, const sf::Vector2u& windowSize);
	void setPosition(float x, float y);
	void centerInWindow(const sf::Vector2u& windowSize);
	~Player();
};