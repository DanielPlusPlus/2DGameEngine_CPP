#pragma once

#include "BitmapHandler.hpp"
#include "Player.hpp"


class Engine {
private:
	sf::RenderWindow* window;
	sf::Event event;
	Player* player;
	BitmapHandler* bitmapOriginal;
	BitmapHandler* bitmapLoaded;
	BitmapHandler* bitmapCopy;
	sf::Clock frameClock;
	sf::Texture fillDemoTexture;
	bool fillDemoPrepared;
	int currentScreen;
	float scaleFactor;

	void initWindow();
	void updateScaleFactor();
	void initVariables();
	void initBitmapDemo();
	void pollEvent();
	void update(float deltaSeconds);
	void render();
	void updateWindowTitle();
	void drawFillingDemo();
public:
	Engine();
	~Engine();

	void run();
};