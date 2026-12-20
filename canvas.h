#pragma once

#include "Platform/Platform.hpp"

class Canvas
{
public:
	sf::Texture txt;
	sf::Sprite sprite;

	int width;
	int height;
	sf::Uint8* pixels;
	sf::Color background;

	sf::Uint8* BAPixels;

	Canvas(int width, int height);
	~Canvas();
	void draw(sf::RenderWindow& window);
	void save(std::string name);

	int arrayIndex(int x, int y);

	sf::Color getPixel(int x, int y);
	sf::Color getBAPixel(int x, int y);
	bool isBorderOneColor(int minX, int minY, int maxX, int maxY);
	void lineX(int startX, int startY, int endX);
	void lineY(int startX, int startY, int endY);
	void borders();
	void recusriveBisection(int minX, int minY, int maxX, int maxY, int depth);

	void drawCircle(int x, int y, int radius, sf::Color color);

	void loadBadApple(int frame);
};