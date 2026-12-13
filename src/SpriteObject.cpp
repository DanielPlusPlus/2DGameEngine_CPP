#include "SpriteObject.hpp"


void SpriteObject::changeFrame(int direction) {
	this->currentFrame = (this->currentFrame + 1) % this->framesNumber;
	sprite.setTextureRect(
		sf::IntRect(
			this->currentFrame * this->frameWidth, 
			direction * frameHeight, 
			this->frameWidth, 
			this->frameHeight
		)
	);
}


SpriteObject::SpriteObject(std::string filepath, 
						   int frames, 
						   int directions, 
						   float frameDuration) : BitmapObject(filepath) {
	this->framesNumber = frames;
	this->directionsNumber = directions;
	this->frameDuration = frameDuration;
	this->currentFrame = 0;
	this->frameWidth =texture.getSize().x / frames;
	this->frameHeight = texture.getSize().y / directions;
	changeFrame(0);
}

void SpriteObject::animate(float deltaTime, int direction) {
	this->animationAccumulator += deltaTime;
	while(this->animationAccumulator >= this->frameDuration) {
		changeFrame(direction);
		this->animationAccumulator -= this->frameDuration;
	}
}

SpriteObject::~SpriteObject() {}