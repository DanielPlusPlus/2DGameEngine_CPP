#include "PrimitiveRenderer.hpp"
#include "Point2D.hpp"

#include <algorithm>
#include <cmath>


PrimitiveRenderer::PrimitiveRenderer(sf::RenderWindow* window) {
    this->window = window;
}

void PrimitiveRenderer::drawPoint(const float x, 
                                  const float y, 
                                  const sf::Color color
                                 ) {
    sf::Vertex point(sf::Vector2f(x, y), color);
    window->draw(&point, 1, sf::Points);
}

void PrimitiveRenderer::drawLine(const float x1, 
                                 const float y1, 
                                 const float x2, 
                                 const float y2, 
                                 const sf::Color color
                                ) {
    sf::Vertex line[] = {
        sf::Vertex(sf::Vector2f(x1, y1), color),
        sf::Vertex(sf::Vector2f(x2, y2), color)
    };
    window->draw(line, 2, sf::Lines);
}

void PrimitiveRenderer::drawRectangle(const float x, 
                                      const float y, 
                                      const float width, 
                                      const float height, 
                                      const sf::Color color
                                     ) {
    sf::RectangleShape rectangle(sf::Vector2f(width, height));
    rectangle.setPosition(x, y);
    rectangle.setFillColor(color);
    window->draw(rectangle);
}

void PrimitiveRenderer::drawCircle(const float x, 
                                   const float y, 
                                   const float radius, 
                                   const sf::Color color
                                  ) {
    sf::CircleShape circle(radius);
    circle.setPosition(x - radius, y - radius);
    circle.setFillColor(color);
    window->draw(circle);
}

void PrimitiveRenderer::drawTriangle(const float x1, 
                                     const float y1, 
                                     const float x2, 
                                     const float y2, 
                                     const float x3, 
                                     const float y3, 
                                     const sf::Color color
                                    ) {
    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setPoint(0, sf::Vector2f(x1, y1));
    triangle.setPoint(1, sf::Vector2f(x2, y2));
    triangle.setPoint(2, sf::Vector2f(x3, y3));
    triangle.setFillColor(color);
    window->draw(triangle);
}

void PrimitiveRenderer::drawCircle4(const float x, 
                                    const float y, 
                                    const float radius, 
                                    const sf::Color color
                                   ) {
    const int centerX = static_cast<int>(std::lround(x));
    const int centerY = static_cast<int>(std::lround(y));
    const int r = static_cast<int>(std::lround(std::abs(radius)));
    if(r == 0) {
        drawPoint(centerX, centerY, color);
        return;
    }

    int px = 0;
    int py = r;
    int decision = 3 - 2 * r;
    while(px <= py) {
        drawPoint(centerX + px, centerY + py, color);
        drawPoint(centerX - px, centerY + py, color);
        drawPoint(centerX + px, centerY - py, color);
        drawPoint(centerX - px, centerY - py, color);
        drawPoint(centerX + py, centerY + px, color);
        drawPoint(centerX - py, centerY + px, color);
        drawPoint(centerX + py, centerY - px, color);
        drawPoint(centerX - py, centerY - px, color);

        if(decision < 0) {
            decision += 4 * px + 6;
        }
        else {
            decision += 4 * (px - py) + 10;
            --py;
        }
        ++px;
    }
}

void PrimitiveRenderer::drawEllipse4(const float x, 
                                     const float y, 
                                     const float radiusX, 
                                     const float radiusY, 
                                     const sf::Color color
                                    ) {
    const int centerX = static_cast<int>(std::lround(x));
    const int centerY = static_cast<int>(std::lround(y));
    const int rx = static_cast<int>(std::lround(std::abs(radiusX)));
    const int ry = static_cast<int>(std::lround(std::abs(radiusY)));
    if(rx == 0) {
        drawLine(centerX, centerY - ry, centerX, centerY + ry, color);
        return;
    }
    if(ry == 0) {
        drawLine(centerX - rx, centerY, centerX + rx, centerY, color);
        return;
    }

    const long long rxSquared = static_cast<long long>(rx) * rx;
    const long long rySquared = static_cast<long long>(ry) * ry;
    int px = 0;
    int py = ry;
    long long dx = 0;
    long long dy = 2 * rxSquared * py;
    double decision = rySquared - rxSquared * ry + 0.25 * rxSquared;

    const auto plotSymmetricPoints = [this, centerX, centerY, color](int offsetX, int offsetY) {
        drawPoint(centerX + offsetX, centerY + offsetY, color);
        drawPoint(centerX - offsetX, centerY + offsetY, color);
        drawPoint(centerX + offsetX, centerY - offsetY, color);
        drawPoint(centerX - offsetX, centerY - offsetY, color);
    };

    while(dx < dy) {
        plotSymmetricPoints(px, py);
        ++px;
        dx += 2 * rySquared;
        if(decision < 0) {
            decision += rySquared + dx;
        }
        else {
            --py;
            dy -= 2 * rxSquared;
            decision += rySquared + dx - dy;
        }
    }

    decision = rySquared * (px + 0.5) * (px + 0.5)
        + rxSquared * (py - 1.0) * (py - 1.0)
        - rxSquared * rySquared;
    while(py >= 0) {
        plotSymmetricPoints(px, py);
        --py;
        dy -= 2 * rxSquared;
        if(decision > 0) {
            decision += rxSquared - dy;
        }
        else {
            ++px;
            dx += 2 * rySquared;
            decision += rxSquared - dy + dx;
        }
    }
}

void PrimitiveRenderer::drawConvexShape(const std::vector<sf::Vector2f>& points, 
                                        const sf::Color& fillColor
                                       ) {
    sf::ConvexShape convex;
    int n = points.size();
    convex.setPointCount(n);
    for(int i = 0; i < n; ++i) {
        convex.setPoint(i, sf::Vector2f(points[i].x, points[i].y));
    }
    convex.setFillColor(fillColor);
    window->draw(convex);
    return;
}


void PrimitiveRenderer::drawLineInc(float x1, float y1, 
                                    float x2, float y2, 
                                    const sf::Color color
                                   ) {
    const float dx = x2 - x1;
    const float dy = y2 - y1;
    
    const int steps = static_cast<int>(std::ceil(std::max(std::abs(dx), std::abs(dy))));
    if(steps == 0) {
        drawPoint(std::lround(x1), std::lround(y1), color);
        return;
    }

    const float incrementX = dx / steps;
    const float incrementY = dy / steps;
    float x = x1;
    float y = y1;
    for(int step = 0; step <= steps; ++step) {
        drawPoint(std::lround(x), std::lround(y), color);
        x += incrementX;
        y += incrementY;
    }
}