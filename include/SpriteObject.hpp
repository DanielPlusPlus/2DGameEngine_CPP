#pragma once

#include "BitmapObject.hpp"
#include "AnimatedObject.hpp"


class SpriteObject : public BitmapObject, public AnimatedObject {
    int framesNumber;
    int directionsNumber;
    int currentFrame;
    int frameWidth;
    int frameHeight;
    float frameDuration;
    float animationAccumulator = 0.f;

    void changeFrame(int direction);
public:
    SpriteObject(std::string filepath, 
                 int frames,int directions, 
                 float frameDuration);
    void animate(float deltaTime, int direction) override;
    ~SpriteObject();
};