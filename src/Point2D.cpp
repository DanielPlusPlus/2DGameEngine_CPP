#include "Point2D.hpp"

#include <cmath>


Point2D::Point2D(float x, float y, const sf::Color color) {
    this->x = x;
    this->y = y;
    this->color = color;
}

float Point2D::getX() const {
    return x;
}

float Point2D::getY() const {
    return y;
}

void Point2D::setX(float x) {
    this->x = x;
}

void Point2D::setY(float y) {
    this->y = y;
}

void Point2D::setPosition(float x, float y) {
    this->x = x;
    this->y = y;
}

void Point2D::draw(PrimitiveRenderer* renderer) {
    renderer->drawPoint(x, y, color);
}

void Point2D::draw(sf::RenderWindow* window) {
    PrimitiveRenderer renderer(window);
    draw(&renderer);
}

void Point2D::rotate(float angle) {
    const float radians = angle * 3.14159265f / 180.f;
    const float rotatedX = x * std::cos(radians) - y * std::sin(radians);
    const float rotatedY = x * std::sin(radians) + y * std::cos(radians);
    x = rotatedX;
    y = rotatedY;
}

void Point2D::scale(float x, float y) {
    this->x *= x;
    this->y *= y;
}

void Point2D::translate(int x, int y) {
    this -> x += x;
    this -> y += y;
}

Point2D::~Point2D() {}