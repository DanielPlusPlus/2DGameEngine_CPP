#include "BitmapHandler.hpp"

#include <iostream>


BitmapHandler::BitmapHandler(int width, int height) {
	this->bitmapWidth = width;
	this->bitmapHeight = height;
	this->bitmap.create(width, height, sf::Color::Transparent);
}

BitmapHandler::BitmapHandler(std::string filepath) {
	this->loadBitmapFromFile(filepath);
}

BitmapHandler::BitmapHandler(int width, int height, sf::Color color) {
	this->bitmapWidth = width;
	this->bitmapHeight = height;
	this->bitmap.create(width, height, color);
}

bool BitmapHandler::loadBitmapFromFile(std::string filepath) {
	if(this->bitmap.loadFromFile(filepath)){
		this->bitmapWidth = bitmap.getSize().x;
		this->bitmapHeight = bitmap.getSize().y;
		return true;
	}
	else {
		std::cout << "Error loading bitmap from file.\n";
		return false;
	}
}

bool BitmapHandler::saveBitmapToFile(std::string filepath) {
	if(this->bitmap.saveToFile(filepath)) {
		return true;
	}
	else {
		std::cout << "Error saving bitmap to file.\n";
		return false;
	}
}

bool BitmapHandler::copyFromBitmap(BitmapHandler& bitmap2) {
	if(this->bitmapWidth == bitmap2.bitmapWidth && 
	   this->bitmapHeight == bitmap2.bitmapHeight) {
		for(int x = 0; x < this->bitmapWidth; ++x) {
			for(int y = 0; y < this->bitmapHeight; ++y) {
				bitmap.setPixel(x, y, bitmap2.bitmap.getPixel(x, y));
			}
		}
		return true;
	}
	else {
		std::cout << "Cannot copy bitmap: dimensions do not match.\n";
		return false;
	}
}

void BitmapHandler::drawOnBitmap(int x, int y, sf::Color color) {
	if(x >= 0 && x < this->bitmapWidth && y >= 0 && y < this->bitmapHeight) {
		bitmap.setPixel(x, y, color);
	}
	else {
		std::cout << "Invalid drawing coordinates.\n";
	}
}

void BitmapHandler::displayBitmap(sf::RenderWindow* window, int x, int y) {
	sf::Texture texture;
	texture.loadFromImage(this->bitmap);
	sf::Sprite sprite(texture);
	sprite.setPosition(static_cast<float>(x), static_cast<float>(y));
	window->draw(sprite);
}

void BitmapHandler::drawBrackgroundBitmap(sf::RenderWindow* window) {
	sf::Texture texture;
	texture.loadFromImage(this->bitmap);
	sf::Sprite sprite(texture);
	sf::Vector2f windowSize = window->getView().getSize();

	sprite.setScale(
		windowSize.x / static_cast<float>(texture.getSize().x),
		windowSize.y / static_cast<float>(texture.getSize().y)
	);
	window->clear();

	window->draw(sprite);
}

BitmapHandler::~BitmapHandler() {}