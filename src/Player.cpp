#include "Player.hpp"

#include <cmath>


static sf::FloatRect getContactBounds(const sf::Sprite& sprite) {
	sf::FloatRect bounds = sprite.getGlobalBounds();
	bounds.left += bounds.width * 0.25f;
	bounds.width *= 0.5f;
	bounds.top += bounds.height * (3.f / 4.f);
	bounds.height /= 4.f;
	return bounds;
}

Player::Player(std::string filepath, 
			   int frames, 
			   int directions) : SpriteObject(filepath, 
											  frames, 
											  directions, 
											  0.12f),
								 currentDirection(0),
								 movingUp(false), 
								 movingDown(false),
								 movingLeft(false),
								 movingRight(false),
								 movementSpeed(220.f) {}

void Player::handleInput(const sf::Event& event) {
	if(event.type != sf::Event::KeyPressed && 
	   event.type != sf::Event::KeyReleased) {
		return;
	}
	
	const bool pressed = event.type == sf::Event::KeyPressed;
	switch(event.key.code) {
		case sf::Keyboard::W:
			movingUp = pressed;
			break;
		case sf::Keyboard::S:
			movingDown = pressed;
			break;
		case sf::Keyboard::A:
			movingLeft = pressed;
			break;
		case sf::Keyboard::D:
			movingRight = pressed;
			break;
	}
}

void Player::update(float deltaTime, const sf::Vector2u& windowSize) {
	float directionX = static_cast<float>(movingRight) - static_cast<float>(movingLeft);
	float directionY = static_cast<float>(movingDown) - static_cast<float>(movingUp);
	const float length = std::sqrt(directionX * directionX + directionY * directionY);

	if(length > 0.f) {
		directionX /= length;
		directionY /= length;
		sprite.move(
			directionX * movementSpeed * deltaTime, 
			directionY * movementSpeed * deltaTime
		);

		if(std::abs(directionX) > std::abs(directionY)) {
			currentDirection = directionX < 0.f ? 2 : 1;
		}
		else {
			currentDirection = directionY < 0.f ? 3 : 4;
		}
	}
	else {
		currentDirection = 0;
	}

	sf::Vector2f position = sprite.getPosition();
	const sf::FloatRect bounds = getContactBounds(sprite);
	if(bounds.left < 0.f) {
		position.x -= bounds.left;
	}
	else if(bounds.left + bounds.width > static_cast<float>(windowSize.x)) {
		position.x -= bounds.left + bounds.width - windowSize.x;
	}
	if(bounds.top < 0.f) {
		position.y -= bounds.top;
	}
	else if(bounds.top + bounds.height > static_cast<float>(windowSize.y)) {
		position.y -= bounds.top + bounds.height - windowSize.y;
	}
	sprite.setPosition(position);
	animate(deltaTime, currentDirection);
}

void Player::setPosition(float x, float y) {
	sprite.setPosition(x, y);
}

void Player::centerInWindow(const sf::Vector2u& windowSize) {
	const sf::FloatRect bounds = getContactBounds(sprite);
	const sf::Vector2f position = sprite.getPosition();
	const float boundsOffsetX = bounds.left - position.x;
	const float boundsOffsetY = bounds.top - position.y;
	sprite.setPosition(
		(windowSize.x - bounds.width) / 2.f - boundsOffsetX,
		(windowSize.y - bounds.height) / 2.f - boundsOffsetY
	);
}

Player::~Player() {}