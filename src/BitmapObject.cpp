#include "BitmapObject.hpp"


BitmapObject::BitmapObject(std::string filepath) {
	this->texture.loadFromFile(filepath);
	this->sprite.setTexture(this->texture);
}

void BitmapObject::draw(sf::RenderWindow* window) {
	window->draw(sprite);
}

void BitmapObject::drawOneBitmap(sf::RenderWindow* window, int bitmapNumber, int bitmaps) {
	sprite.setTextureRect(sf::IntRect(
		bitmapNumber * texture.getSize().x / bitmaps, 
		0, 
		texture.getSize().x / bitmaps, 
		texture.getSize().y
	));
	window->draw(sprite);
}

void BitmapObject::translate(int x, int y) {
	this->sprite.setPosition(x, y);
}

void BitmapObject::scale(float x, float y) {
	this->sprite.setScale(x, y);
}

void BitmapObject::rotate(float angle) {
	return;
}

BitmapObject::~BitmapObject() {}