#include "PrimitiveRenderer2.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>


static sf::Image captureWindowImage(sf::RenderWindow* window) {
	if(window == nullptr) {
		throw std::invalid_argument("PrimitiveRenderer2 requires a valid render window");
	}

	const sf::IntRect viewport = window->getViewport(window->getView());
	if(viewport.width <= 0 || viewport.height <= 0) {
		throw std::runtime_error("Unable to capture an empty render viewport");
	}
	sf::Texture texture;
	if(!texture.create(static_cast<unsigned int>(viewport.width),
		static_cast<unsigned int>(viewport.height))) {
		throw std::runtime_error("Unable to create a texture for area filling");
	}
	texture.update(*window, viewport.left, viewport.top);
	return texture.copyToImage();
}

static void drawImage(sf::RenderWindow* window, const sf::Image& image) {
	sf::Texture texture;
	if(!texture.loadFromImage(image)) {
		throw std::runtime_error("Unable to upload the filled image");
	}
	sf::Sprite sprite(texture);
	const sf::Vector2f viewSize = window->getView().getSize();
	sprite.setScale(viewSize.x / image.getSize().x, viewSize.y / image.getSize().y);
	window->draw(sprite);
}

static sf::Vector2u mapSeedToImage(sf::RenderWindow* window, 
                                   const Point2D& seed, 
                                   const sf::Vector2u& imageSize
                                  ) {
	const sf::IntRect viewport = window->getViewport(window->getView());
	const sf::Vector2i pixel = window->mapCoordsToPixel(sf::Vector2f(seed.getX(), seed.getY()));
	if(pixel.x < viewport.left || 
       pixel.y < viewport.top || 
       pixel.x >= viewport.left + viewport.width || 
       pixel.y >= viewport.top + viewport.height) {
		return imageSize;
	}
	return sf::Vector2u(
		static_cast<unsigned int>(pixel.x - viewport.left),
		static_cast<unsigned int>(pixel.y - viewport.top)
    );
}

static int orientation(double ax, double ay, 
                       double bx, double by, 
                       double cx, double cy
                      ) {
	const double value = (by - ay) * (cx - bx) - (bx - ax) * (cy - by);
	if(std::abs(value) < 1e-6) {
		return 0;
	}
	return value > 0 ? 1 : 2;
}

static bool onSegment(double ax, double ay, 
                      double bx, double by, 
                      double px, double py
                     ) {
	return px >= std::min(ax, bx) - 1e-6 && 
           px <= std::max(ax, bx) + 1e-6 && 
           py >= std::min(ay, by) - 1e-6 && 
           py <= std::max(ay, by) + 1e-6;
}

static bool segmentsIntersect(double ax, double ay, 
                              double bx, double by, 
                              double cx, double cy, 
                              double dx, double dy
                            ) {
	const int o1 = orientation(ax, ay, bx, by, cx, cy);
	const int o2 = orientation(ax, ay, bx, by, dx, dy);
	const int o3 = orientation(cx, cy, dx, dy, ax, ay);
	const int o4 = orientation(cx, cy, dx, dy, bx, by);

	if(o1 != o2 && o3 != o4) {
		return true;
	}
	return (o1 == 0 && onSegment(ax, ay, bx, by, cx, cy)) || 
           (o2 == 0 && onSegment(ax, ay, bx, by, dx, dy)) || 
           (o3 == 0 && onSegment(cx, cy, dx, dy, ax, ay)) || 
           (o4 == 0 && onSegment(cx, cy, dx, dy, bx, by));
}

static bool hasSelfIntersection(const std::vector<Point2D>& points) {
	const std::size_t count = points.size();
	for(std::size_t first = 0; first < count; ++first) {
		const std::size_t firstNext = (first + 1) % count;
		for(std::size_t second = first + 1; second < count; ++second) {
			const std::size_t secondNext = (second + 1) % count;
			if(first == second || 
               firstNext == second || 
               secondNext == first) {
				continue;
			}
			if(segmentsIntersect(
				points[first].getX(), points[first].getY(),
				points[firstNext].getX(), points[firstNext].getY(),
				points[second].getX(), points[second].getY(),
				points[secondNext].getX(), points[secondNext].getY())) {
				return true;
			}
		}
	}
	return false;
}

PrimitiveRenderer2::PrimitiveRenderer2(sf::RenderWindow* window) {
    this->window = window;
}

void PrimitiveRenderer2::drawLineOpen(std::vector<Point2D>& points, 
                                      const sf::Color color
                                     ) {
    PrimitiveRenderer renderer2(this->window);
    if(points.size() < 2){
        return;
    }
    for(int i = 1; i < points.size(); ++i){
        renderer2.drawLine(
            points[i - 1].getX(), points[i - 1].getY(), 
            points[i].getX(), points[i].getY(), color
        );
    }
}

void PrimitiveRenderer2::drawLineClosed(std::vector<Point2D>& points, 
                                        const sf::Color color
                                       ) {
    PrimitiveRenderer renderer2(this->window);
    if(points.size() < 3) {
        return;
    }
    for(int i = 1; i < points.size(); ++i) {
        renderer2.drawLine(
            points[i - 1].getX(), points[i - 1].getY(), 
            points[i].getX(), points[i].getY(), color
        );
    }
    renderer2.drawLine(
        points.back().getX(), points.back().getY(), 
        points.front().getX(), points.front().getY(), color
    );
}

bool PrimitiveRenderer2::drawPolygon(std::vector<Point2D>& points, 
                                     const sf::Color color
                                    ) {
    if(points.size() < 3 || hasSelfIntersection(points)) {
        return false;
    }
    drawLineClosed(points, color);
    return true;
}

void PrimitiveRenderer2::drawPolygonParityFill(const std::vector<Point2D>& points, 
                                               const sf::Color& fillColor
                                              ) {
    if(points.size() < 3) {
        return;
    }

    float minimumY = points.front().getY();
    float maximumY = minimumY;
    for(const Point2D& point : points) {
        minimumY = std::min(minimumY, point.getY());
        maximumY = std::max(maximumY, point.getY());
    }

    sf::VertexArray filledPixels(sf::Points);
    std::vector<double> intersections;
    for(int y = static_cast<int>(std::floor(minimumY)); y < static_cast<int>(std::ceil(maximumY)); ++y) {
        const double scanY = y + 0.5;
        intersections.clear();
        for(std::size_t i = 0; i < points.size(); ++i) {
            const Point2D& first = points[i];
            const Point2D& second = points[(i + 1) % points.size()];
            const double firstY = first.getY();
            const double secondY = second.getY();
            if(
                (firstY <= scanY && secondY > scanY) || 
                (secondY <= scanY && firstY > scanY)
            ) {
                const double intersectionX = first.getX()
                    + (scanY - firstY) * (second.getX() - first.getX()) / (secondY - firstY);
                intersections.push_back(intersectionX);
            }
        }

        std::sort(intersections.begin(), intersections.end());
        for(std::size_t i = 0; i + 1 < intersections.size(); i += 2) {
            const int startX = static_cast<int>(std::ceil(intersections[i] - 0.5));
            const int endX = static_cast<int>(std::floor(intersections[i + 1] - 0.5));
            for(int x = startX; x <= endX; ++x) {
                filledPixels.append(sf::Vertex(
                    sf::Vector2f(static_cast<float>(x), static_cast<float>(y)), fillColor)
                );
            }
        }
    }
    window->draw(filledPixels);
}

void PrimitiveRenderer2::drawConvexShapeFill(std::vector<Point2D>& points, 
                                             const sf::Color& fillColor
                                            ) {
    if(points.size() < 3) {
        return;
    }
    sf::ConvexShape convex;
    int n = points.size();
    convex.setPointCount(n);

    for(int i = 0; i < n; ++i) {
        convex.setPoint(i, sf::Vector2f(points[i].getX(), points[i].getY()));
    }

    convex.setFillColor(fillColor);

    window->draw(convex);
}

void PrimitiveRenderer2::drawConvexShape(std::vector<Point2D>& points, 
                                         const sf::Color& color
                                        ) {
    if(points.size() < 3) {
        return;
    }
    sf::ConvexShape convex;
    int n = points.size();
    convex.setPointCount(n);

    for(int i = 0; i < n; ++i) {
        convex.setPoint(
            i, 
            sf::Vector2f(points[i].getX(), 
            points[i].getY())
        );
    }

    convex.setOutlineColor(color);
    convex.setOutlineThickness(2);
    convex.setFillColor(sf::Color(0, 0, 0, 0));

    window->draw(convex);
}

void PrimitiveRenderer2::floodFill(Point2D& seed, const sf::Color targetColor, 
                                   const sf::Color fillColor
                                  ) {
    sf::Image image = captureWindowImage(window);
    const sf::Vector2u size = image.getSize();
    const sf::Vector2u seedPixel = mapSeedToImage(window, seed, size);
    if(seedPixel.x >= size.x || 
       seedPixel.y >= size.y || 
       targetColor == fillColor || 
       image.getPixel(seedPixel.x, seedPixel.y) != targetColor) {
        return;
    }
    floodFillRecursive(image, seedPixel, targetColor, fillColor);
    drawImage(window, image);
}

void PrimitiveRenderer2::floodFillRecursive(sf::Image& image, 
                                            const sf::Vector2u& pixel, 
                                            const sf::Color& targetColor, 
                                            const sf::Color& fillColor
                                           ) {
    const sf::Vector2u size = image.getSize();
    if(pixel.x >= size.x || pixel.y >= size.y || 
        targetColor == fillColor || 
        image.getPixel(pixel.x, pixel.y) != targetColor) {
        return;
    }

    std::vector<sf::Vector2u> pending = {pixel};
    image.setPixel(pixel.x, pixel.y, fillColor);
    while(!pending.empty()) {
        const sf::Vector2u current = pending.back();
        pending.pop_back();
        const sf::Vector2u neighbors[] = {
            sf::Vector2u(current.x + 1, current.y),
            sf::Vector2u(current.x, current.y + 1),
            sf::Vector2u(current.x == 0 ? size.x : current.x - 1, current.y),
            sf::Vector2u(current.x, current.y == 0 ? size.y : current.y - 1)
        };
        for(const sf::Vector2u& neighbor : neighbors) {
            if(neighbor.x < size.x && neighbor.y < size.y && 
               image.getPixel(neighbor.x, neighbor.y) == targetColor) {
                image.setPixel(neighbor.x, neighbor.y, fillColor);
                pending.push_back(neighbor);
            }
        }
    }
}

void PrimitiveRenderer2::borderFill(Point2D& seed, 
                                    const sf::Color borderColor, 
                                    const sf::Color fillColor
                                   ) {
    sf::Image image = captureWindowImage(window);
    const sf::Vector2u size = image.getSize();
    const sf::Vector2u seedPixel = mapSeedToImage(window, seed, size);
    if(seedPixel.x >= size.x || seedPixel.y >= size.y || 
        image.getPixel(seedPixel.x, seedPixel.y) == borderColor || 
        image.getPixel(seedPixel.x, seedPixel.y) == fillColor) {
        return;
    }
    borderFillRecursive(image, seedPixel, borderColor, fillColor);
    drawImage(window, image);
}

void PrimitiveRenderer2::borderFillRecursive(sf::Image& image, 
                                             const sf::Vector2u& pixel, 
                                             const sf::Color& borderColor, 
                                             const sf::Color& fillColor
                                            ) {
    const sf::Vector2u size = image.getSize();
    if(pixel.x >= size.x || pixel.y >= size.y || 
       image.getPixel(pixel.x, pixel.y) == borderColor || 
       image.getPixel(pixel.x, pixel.y) == fillColor) {
        return;
    }

    std::vector<sf::Vector2u> pending = {pixel};
    image.setPixel(pixel.x, pixel.y, fillColor);
    while(!pending.empty()) {
        const sf::Vector2u current = pending.back();
        pending.pop_back();
        const sf::Vector2u neighbors[] = {
            sf::Vector2u(current.x + 1, current.y),
            sf::Vector2u(current.x, current.y + 1),
            sf::Vector2u(current.x == 0 ? size.x : current.x - 1, current.y),
            sf::Vector2u(current.x, current.y == 0 ? size.y : current.y - 1)
        };
        for(const sf::Vector2u& neighbor : neighbors) {
            if(neighbor.x < size.x && neighbor.y < size.y) {
                const sf::Color currentColor = image.getPixel(neighbor.x, neighbor.y);
                if(currentColor != borderColor && currentColor != fillColor) {
                    image.setPixel(neighbor.x, neighbor.y, fillColor);
                    pending.push_back(neighbor);
                }
            }
        }
    }
}