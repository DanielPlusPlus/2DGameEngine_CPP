#include "LineSegment.hpp"

#include <cmath>


LineSegment::LineSegment(const Point2D* start, const Point2D* endd, sf::Color color) {
    this->start = *start;
    this->endd = *endd;
    this->color = color;
}

Point2D LineSegment::getStart() {
    return start;
}

Point2D LineSegment::getEnd() {
    return endd;
}

void LineSegment::setStart(const Point2D* point) {
    this->start = *point;
}

void LineSegment::setEnd(const Point2D* point) {
    this->endd = *point;
}

void LineSegment::draw(PrimitiveRenderer* renderer, bool inc) {
    if(inc) {
        drawInc(renderer, color);
    }
    else {
        drawDefault(renderer, color);
    }
}

void LineSegment::drawDefault(PrimitiveRenderer* renderer, 
                              sf::Color color
                             ) {
    renderer->drawLine(start.getX(), start.getY(), endd.getX(), endd.getY(), color);
}

void LineSegment::drawInc(PrimitiveRenderer* renderer, 
                          sf::Color color
                         ) {
    renderer->drawLineInc(start.getX(), start.getY(), endd.getX(), endd.getY(), color);
}

void LineSegment::draw(sf::RenderWindow* window) {
    PrimitiveRenderer renderer(window);
    drawDefault(&renderer, color);
}

void LineSegment::rotate(float angle) {
    start.rotate(angle);
    endd.rotate(angle);
}

void LineSegment::scale(float x, float y) {
    start.scale(x, y);
    endd.scale(x, y);
}

void LineSegment::translate(int x, int y) {
    start.setX(start.getX() + x);
    start.setY(start.getY() + y);

    endd.setX(endd.getX() + x);
    endd.setY(endd.getY() + y);
}

LineSegment::~LineSegment(){}
