#include "Rectangle.hpp"


Rectangle::Rectangle(const float x, const float y, 
                     const float width, const float height, 
                     const sf::Color color) {
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
    this->rotation = 0.f;
    this->color = color;
}

void Rectangle::draw(sf::RenderWindow* window) {
    this->window = window;
    sf::RectangleShape rectangle(sf::Vector2f(width, height));
    rectangle.setOrigin(width / 2.f, height / 2.f);
    rectangle.setPosition(x + width / 2.f, y + height / 2.f);
    rectangle.setRotation(rotation);
    rectangle.setFillColor(color);
    window->draw(rectangle);
    return;
}

void Rectangle::rotate(float angle) {
    rotation += angle;
}

void Rectangle::scale(float x, float y) {
    width *= x;
    height *= y;
    return;
}

void Rectangle::translate(int x, int y) {
    this->x += x;
    this->y += y;
    return;
}

Rectangle::~Rectangle() {}