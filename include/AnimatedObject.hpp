#pragma once

#include "GameObject.hpp"


class AnimatedObject {
public:
	virtual ~AnimatedObject() = default;
	virtual void animate(float deltaTime, int direction) = 0;
};