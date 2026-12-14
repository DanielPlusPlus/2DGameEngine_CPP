#include "Engine.hpp"
#include "Circle.hpp"
#include "LineSegment.hpp"
#include "Point2D.hpp"
#include "PrimitiveRenderer.hpp"
#include "PrimitiveRenderer2.hpp"
#include "Rectangle.hpp"
#include "Triangle.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>


static const unsigned int logicalWidth = 800;
static const unsigned int logicalHeight = 800;
static const int screenCount = 6;
static const char* const screenNames[screenCount] = {
	"Primitives: blue=SFML, orange=DDA",
	"Objects, points and transforms",
	"Polylines/polygons: green marker=OK",
	"Flood fill and border fill",
	"Bitmap creation, save/load and copy",
	"Player: WASD controls"
};

static bool pointInTriangle(float x, float y, 
							float ax, float ay, 
							float bx, float by, 
							float cx, float cy
						   ) {
	const float first = (x - bx) * (ay - by) - (ax - bx) * (y - by);
	const float second = (x - cx) * (by - cy) - (bx - cx) * (y - cy);
	const float third = (x - ax) * (cy - ay) - (cx - ax) * (y - ay);
	const bool hasNegative = first < 0.f || second < 0.f || third < 0.f;
	const bool hasPositive = first > 0.f || second > 0.f || third > 0.f;
	return !(hasNegative && hasPositive);
}

void Engine::initWindow() {
	this->window = new sf::RenderWindow(
		sf::VideoMode(logicalWidth, logicalHeight), "2D Engine Tech Demo",
		sf::Style::Titlebar | sf::Style::Resize | sf::Style::Close
	);
	this->window->setKeyRepeatEnabled(false);
	
	sf::Image icon;
	if(icon.loadFromFile("assets/icons/icon.png")) {
		window->setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
	}

	this->updateScaleFactor();
	this->updateWindowTitle();
}

void Engine::updateScaleFactor() {
	const sf::Vector2u windowSize = this->window->getSize();
	if(windowSize.x == 0 || windowSize.y == 0) {
		return;
	}

	this->scaleFactor = std::min(
		static_cast<float>(windowSize.x) / logicalWidth,
		static_cast<float>(windowSize.y) / logicalHeight);

	sf::View view(
		sf::FloatRect(0.f, 0.f, static_cast<float>(logicalWidth),
		static_cast<float>(logicalHeight))
	);
	view.setViewport(sf::FloatRect(0.f, 0.f, 1.f, 1.f));
	this->window->setView(view);
}

void Engine::initVariables() {
	this->window = nullptr;
	this->player = nullptr;
	this->bitmapOriginal = nullptr;
	this->bitmapLoaded = nullptr;
	this->bitmapCopy = nullptr;
	this->currentScreen = 0;
	this->scaleFactor = 1.f;
	this->fillDemoPrepared = false;
	this->player = new Player("assets/sprites/blue_slime.png", 8, 5);
	this->player->scale(2.f, 2.f);
	this->initBitmapDemo();
}

void Engine::initBitmapDemo() {
	const int width = 160;
	const int height = 120;
	this->bitmapOriginal = new BitmapHandler(width, height, sf::Color(20, 30, 55));
	for(int y = 0; y < height; ++y) {
		for(int x = 0; x < width; ++x) {
			const bool alternate = ((x / 20) + (y / 20)) % 2 == 0;
			sf::Color color = alternate ? sf::Color(30, 180, 210) : sf::Color(35, 55, 100);
			if(x == y || x + y == width - 1) {
				color = sf::Color::White;
			}
			this->bitmapOriginal->drawOnBitmap(x, y, color);
		}
	}

	const auto timestamp = std::chrono::steady_clock::now().time_since_epoch().count();
	const char* temporaryDirectory = std::getenv("TEMP");
#ifdef _WIN32
	if(temporaryDirectory == nullptr) {
		temporaryDirectory = std::getenv("TMP");
	}
	const char pathSeparator = '\\';
#else
	if(temporaryDirectory == nullptr) {
		temporaryDirectory = std::getenv("TMPDIR");
	}
	const char pathSeparator = '/';
#endif
	if(temporaryDirectory == nullptr || temporaryDirectory[0] == '\0') {
		throw std::runtime_error("Unable to locate the temporary directory");
	}

	std::string temporaryFile = temporaryDirectory;
	if(temporaryFile.back() != '/' && temporaryFile.back() != '\\') {
		temporaryFile += pathSeparator;
	}
	temporaryFile += "2d_engine_demo_" + std::to_string(timestamp) + ".png";
	const bool saved = this->bitmapOriginal->saveBitmapToFile(temporaryFile);
	this->bitmapLoaded = new BitmapHandler(1, 1);
	const bool loaded = saved && this->bitmapLoaded->loadBitmapFromFile(temporaryFile);
	this->bitmapCopy = new BitmapHandler(width, height);
	const bool copied = loaded && this->bitmapCopy->copyFromBitmap(*this->bitmapLoaded);

	if(saved && std::remove(temporaryFile.c_str()) != 0) {
		throw std::runtime_error("Unable to remove the temporary bitmap file");
	}
	if(!saved || !loaded || !copied) {
		throw std::runtime_error("Bitmap demo setup failed (save/load/copy)");
	}
}

Engine::Engine() {
	this->initVariables();
	this->initWindow();
	this->player->centerInWindow(sf::Vector2u(logicalWidth, logicalHeight));
}

Engine::~Engine() {
	delete this->player;
	delete this->bitmapOriginal;
	delete this->bitmapLoaded;
	delete this->bitmapCopy;
	delete this->window;
}

void Engine::pollEvent() {
	while(this->window->pollEvent(this->event)) {
		if(this->event.type == sf::Event::KeyPressed || 
		   this->event.type == sf::Event::KeyReleased) {
			this->player->handleInput(this->event);
		}
		switch(this->event.type) {
			case sf::Event::Closed:
				this->window->close();
				break;
			case sf::Event::KeyPressed:
				if(this->event.key.code == sf::Keyboard::Escape) {
					this->window->close();
				}
				else if(this->event.key.code == sf::Keyboard::Right) {
					this->currentScreen = (this->currentScreen + 1) % screenCount;
					this->updateWindowTitle();
				}
				else if(this->event.key.code == sf::Keyboard::Left) {
					this->currentScreen = (this->currentScreen + screenCount - 1) % screenCount;
					this->updateWindowTitle();
				}
				break;
			case sf::Event::MouseButtonPressed:
				if(this->event.mouseButton.button == sf::Mouse::Left) {
					const sf::Vector2f mousePosition = this->window->mapPixelToCoords(
						sf::Vector2i(this->event.mouseButton.x, this->event.mouseButton.y)
					);
					const float mouseX = mousePosition.x;
					const float mouseY = mousePosition.y;
					int selectedScreen = this->currentScreen;

					if(pointInTriangle(
						mouseX, mouseY, 
						24.f, 760.f, 
						46.f, 746.f, 
						46.f, 774.f)
					) {
						selectedScreen = (this->currentScreen + screenCount - 1) % screenCount;
					}
					else if(pointInTriangle(mouseX, mouseY, 776.f, 760.f, 754.f, 746.f, 754.f, 774.f)) {
						selectedScreen = (this->currentScreen + 1) % screenCount;
					}
					else {
						for(int i = 0; i < screenCount; ++i) {
							const float buttonX = 350.f + i * 20.f;
							const float deltaX = mouseX - buttonX;
							const float deltaY = mouseY - 760.f;
							const float radius = i == this->currentScreen ? 7.f : 4.f;
							if(deltaX * deltaX + deltaY * deltaY <= radius * radius) {
								selectedScreen = i;
								break;
							}
						}
					}

					if(selectedScreen != this->currentScreen) {
						this->currentScreen = selectedScreen;
						this->updateWindowTitle();
					}
				}
				break;
			case sf::Event::Resized:
				this->updateScaleFactor();
				if(this->currentScreen == 3) {
					this->fillDemoPrepared = false;
				}
				break;
		}
	}
}

void Engine::update(float deltaTime) {
	this->pollEvent();
	if(this->currentScreen == 5) {
		this->player->update(
			deltaTime, 
			sf::Vector2u(logicalWidth, logicalHeight)
		);
	}
}

void Engine::updateWindowTitle() {
	std::string controls = " | Left/Right or click navigation | Esc: quit";
	if(this->currentScreen == 5) {
		controls = " | WASD: move | click navigation | Esc: quit";
	}
	this->window->setTitle(std::string("Demo [") + std::to_string(this->currentScreen + 1)
		+ "/" + std::to_string(screenCount) + "] - " + screenNames[this->currentScreen] + controls);
}

void Engine::drawFillingDemo() {
	if(this->fillDemoPrepared) {
		sf::Sprite sprite(this->fillDemoTexture);
		const sf::Vector2u viewSize = static_cast<sf::Vector2u>(this->window->getView().getSize());
		sprite.setScale(
			static_cast<float>(viewSize.x) / this->fillDemoTexture.getSize().x,
			static_cast<float>(viewSize.y) / this->fillDemoTexture.getSize().y
		);
		this->window->draw(sprite);
		return;
	}

	const sf::Color floodTarget(190, 45, 75);
	const sf::Color borderColor(255, 230, 120);
	sf::CircleShape floodRegion(82.f);
	floodRegion.setPosition(90.f, 190.f);
	floodRegion.setFillColor(floodTarget);
	floodRegion.setOutlineColor(sf::Color::Black);
	floodRegion.setOutlineThickness(5.f);
	this->window->draw(floodRegion);

	sf::RectangleShape borderRegion(sf::Vector2f(180.f, 164.f));
	borderRegion.setPosition(470.f, 190.f);
	borderRegion.setFillColor(sf::Color(45, 75, 120));
	borderRegion.setOutlineColor(borderColor);
	borderRegion.setOutlineThickness(6.f);
	this->window->draw(borderRegion);

	PrimitiveRenderer2 renderer(this->window);
	Point2D floodSeed(172.f, 272.f);
	renderer.floodFill(floodSeed, floodTarget, sf::Color(35, 190, 150));
	Point2D borderSeed(560.f, 272.f);
	renderer.borderFill(borderSeed, borderColor, sf::Color(170, 90, 220));

	const sf::IntRect viewport = this->window->getViewport(this->window->getView());
	if(!this->fillDemoTexture.create(viewport.width, viewport.height)) {
		throw std::runtime_error("Unable to cache the fill demo image");
	}
	this->fillDemoTexture.update(*this->window, viewport.left, viewport.top);
	this->fillDemoPrepared = true;
}

void Engine::render() {
	this->window->clear(sf::Color(24, 30, 42));
	PrimitiveRenderer renderer(this->window);

	switch(this->currentScreen) {
		case 0: {
			renderer.drawPoint(80, 90, sf::Color::White);
			renderer.drawLine(120, 90, 240, 90, sf::Color::Cyan);
			renderer.drawRectangle(80, 125, 90, 60, sf::Color::Green);
			renderer.drawCircle(250, 155, 35, sf::Color::Red);
			renderer.drawTriangle(340, 185, 390, 100, 440, 185, sf::Color::Magenta);
			renderer.drawCircle4(160, 285, 45, sf::Color::Yellow);
			renderer.drawEllipse4(350, 285, 70, 38, sf::Color::Cyan);
			const float lineY[] = {395.f, 445.f, 510.f, 675.f};
			const float lineXDelta[] = {200.f, 200.f, 45.f, 45.f};
			const float lineYDelta[] = {0.f, 35.f, 125.f, -125.f};
			for(int i = 0; i < 4; ++i) {
				renderer.drawLine(
					75, lineY[i], 75 + lineXDelta[i], 
					lineY[i] + lineYDelta[i], 
					sf::Color(90, 180, 255)
				);
				renderer.drawLineInc(
					430, lineY[i], 430 + lineXDelta[i], 
					lineY[i] + lineYDelta[i],
					sf::Color(255, 180, 70)
				);
			}
			renderer.drawLineInc(
				710, 650, 
				540, 610, 
				sf::Color::White
			);
			break;
		}
		case 1: {
			Circle circle(140, 280, 50, sf::Color::Cyan);
			circle.scale(1.25f, 1.25f);
			circle.translate(20, 10);
			circle.draw(this->window);

			Rectangle rectangle(300, 235, 140, 85, sf::Color::Green);
			rectangle.scale(1.1f, 1.1f);
			rectangle.rotate(25.f);
			rectangle.draw(this->window);

			Triangle triangle(520, 330, 610, 190, 700, 330, sf::Color::Magenta);
			triangle.rotate(-15.f);
			triangle.translate(-10, 15);
			triangle.draw(this->window);

			Point2D start(0.f, 0.f, sf::Color::White);
			Point2D end(115.f, 0.f, sf::Color::White);
			LineSegment segment(&start, &end, sf::Color::White);
			segment.scale(1.2f, 1.f);
			segment.rotate(25.f);
			segment.translate(300, 470);
			segment.draw(this->window);

			Point2D point(100.f, 500.f, sf::Color::Yellow);
			point.scale(1.2f, 0.8f);
			point.rotate(15.f);
			point.translate(60, 30);
			point.draw(this->window);
			break;
		}
		case 2: {
			PrimitiveRenderer2 renderer2(this->window);
			std::vector<Point2D> openPath = {
				Point2D(75, 210), Point2D(150, 130), 
				Point2D(235, 230), Point2D(320, 125)
			};
			renderer2.drawLineOpen(openPath, sf::Color::Yellow);

			std::vector<Point2D> closedPolygon = {
				Point2D(75, 390), Point2D(170, 330), 
				Point2D(285, 370), Point2D(245, 465)
			};
			renderer2.drawPolygon(closedPolygon, sf::Color::Cyan);

			std::vector<Point2D> filledPolygon = {
				Point2D(430, 210), Point2D(560, 170), Point2D(680, 245),
				Point2D(640, 370), Point2D(490, 390)
			};
			renderer2.drawConvexShapeFill(filledPolygon, sf::Color(50, 150, 220));
			renderer2.drawConvexShape(filledPolygon, sf::Color::White);

			std::vector<Point2D> concavePolygon = {
				Point2D(445, 520), Point2D(660, 520), Point2D(660, 565),
				Point2D(555, 565), Point2D(555, 660), Point2D(445, 660)
			};
			renderer2.drawPolygonParityFill(concavePolygon, sf::Color(220, 150, 55));
			renderer2.drawPolygon(concavePolygon, sf::Color::White);

			std::vector<Point2D> crossingPolygon = {
				Point2D(70, 520), Point2D(350, 520), 
				Point2D(90, 660), Point2D(330, 660)
			};
			const bool crossingRejected = !renderer2.drawPolygon(crossingPolygon, sf::Color::Red);
			renderer.drawCircle(370, 590, 8, crossingRejected ? sf::Color::Green : sf::Color::Red);
			break;
		}
		case 3:
			this->drawFillingDemo();
			break;
		case 4:
			this->bitmapOriginal->drawBrackgroundBitmap(this->window);
			this->bitmapOriginal->displayBitmap(this->window, 65, 315);
			this->bitmapLoaded->displayBitmap(this->window, 320, 315);
			this->bitmapCopy->displayBitmap(this->window, 575, 315);
			break;
		case 5:
			this->player->draw(this->window);
			break;
	}

	renderer.drawTriangle(24, 760, 46, 746, 46, 774, sf::Color::White);
	renderer.drawTriangle(776, 760, 754, 746, 754, 774, sf::Color::White);
	for(int i = 0; i < screenCount; ++i) {
		renderer.drawCircle(350 + i * 20, 760, i == this->currentScreen ? 7 : 4,
			i == this->currentScreen ? sf::Color::Cyan : sf::Color(120, 130, 145));
	}
	this->window->display();
}

void Engine::run() {
	while(this->window->isOpen()) {
		this->update(this->frameClock.restart().asSeconds());
		this->render();
	}
}