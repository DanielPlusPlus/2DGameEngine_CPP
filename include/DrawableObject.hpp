#pragma once

#include "GameObject.hpp"


class DrawableObject {
public:
	virtual void draw(sf::RenderWindow* window) = 0;
};