#pragma once

#include "TransformableObject.hpp"
#include "DrawableObject.hpp"
#include "GameObject.hpp"


class BitmapObject : public DrawableObject, public TransformableObject {
protected:
	sf::Sprite sprite;
	sf::Texture texture;
public:
	BitmapObject(std::string filepath);
	void draw(sf::RenderWindow* window) override;
	void drawOneBitmap(sf::RenderWindow* window, int bitmapNumber, int bitmaps);
	void translate(int x, int y) override;
	void scale(float x, float y) override;
	void rotate(float angle) override;
	~BitmapObject();
};