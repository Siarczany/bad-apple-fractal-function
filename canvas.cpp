#include "canvas.h"

Canvas::Canvas(int width, int height)
{
	txt.create(width, height);
	pixels = new sf::Uint8[width * height * 4];
	BAPixels = new sf::Uint8[width * height * 4];
	this->height = height;
	this->width = width;

	background.r = 128;
	background.g = 128;
	background.b = 225;
	background.a = 255;
}

Canvas::~Canvas()
{
	delete[] pixels;
	delete[] BAPixels;
}

int Canvas::arrayIndex(int x, int y)
{
	return width * y + x;
}

void Canvas::draw(sf::RenderWindow& window)
{
	txt.update(pixels, width, height, 0, 0);
	sprite.setTexture(txt);
	sprite.setTextureRect(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(width, height)));
	window.draw(sprite);
}

void Canvas::save(std::string name)
{
	sf::Image toSave = txt.copyToImage();
	toSave.saveToFile(name);
}

sf::Color Canvas::getPixel(int x, int y)
{
	int pos = 4 * arrayIndex(x, y);
	sf::Color color;
	color.r = pixels[pos];
	color.g = pixels[pos + 1];
	color.b = pixels[pos + 2];
	color.a = pixels[pos + 3];
	return color;
}

sf::Color Canvas::getBAPixel(int x, int y)
{
	int pos = 4 * arrayIndex(x, y);
	sf::Color color;
	color.r = BAPixels[pos];
	color.g = BAPixels[pos + 1];
	color.b = BAPixels[pos + 2];
	color.a = BAPixels[pos + 3];
	return color;
}

bool Canvas::isBorderOneColor(int minX, int minY, int maxX, int maxY)
{
	int arrMinMin = 4 * arrayIndex(minX, minY);
	sf::Color color;
	color.r = BAPixels[arrMinMin];
	color.g = BAPixels[arrMinMin + 1];
	color.b = BAPixels[arrMinMin + 2];
	color.a = BAPixels[arrMinMin + 3];

	for (int x = minX; x < maxX; x++)
	{
		for (int y = minY; y < maxY; y++)
		{
			if (color != getBAPixel(x, y))
			{
				return false;
			}
		}
	}

	return true;
}

void Canvas::lineX(int startX, int startY, int endX)
{
	for (int x = startX + 1; x < endX; x++)
	{
		sf::Color BAPixel = getBAPixel(x, startY);
		int arrPos = 4 * arrayIndex(x, startY);
		pixels[arrPos] = BAPixel.r;
		pixels[arrPos + 1] = BAPixel.g;
		pixels[arrPos + 2] = BAPixel.b;
		pixels[arrPos + 3] = BAPixel.a;
	}
}

void Canvas::lineY(int startX, int startY, int endY)
{
	for (int y = startY + 1; y < endY; y++)
	{
		sf::Color BAPixel = getBAPixel(startX, y);
		int arrPos = 4 * arrayIndex(startX, y);
		pixels[arrPos] = BAPixel.r;
		pixels[arrPos + 1] = BAPixel.g;
		pixels[arrPos + 2] = BAPixel.b;
		pixels[arrPos + 3] = BAPixel.a;
	}
}

void Canvas::borders()
{
	for (int x = 0; x < width; x++)
	{
		int arrPos = 4 * arrayIndex(x, 0);
		sf::Color BAPixel = getBAPixel(x, 0);
		pixels[arrPos] = BAPixel.r;
		pixels[arrPos + 1] = BAPixel.g;
		pixels[arrPos + 2] = BAPixel.b;
		pixels[arrPos + 3] = BAPixel.a;
	}
	for (int x = 0; x < width; x++)
	{
		int arrPos = 4 * arrayIndex(x, height - 1);
		sf::Color BAPixel = getBAPixel(x, height - 1);
		pixels[arrPos] = BAPixel.r;
		pixels[arrPos + 1] = BAPixel.g;
		pixels[arrPos + 2] = BAPixel.b;
		pixels[arrPos + 3] = BAPixel.a;
	}
	for (int y = 1; y < height - 1; y++)
	{
		int arrPos = 4 * arrayIndex(0, y);
		sf::Color BAPixel = getBAPixel(0, y);
		pixels[arrPos] = BAPixel.r;
		pixels[arrPos + 1] = BAPixel.g;
		pixels[arrPos + 2] = BAPixel.b;
		pixels[arrPos + 3] = BAPixel.a;
	}
	for (int y = 1; y < height - 1; y++)
	{
		int arrPos = 4 * arrayIndex(width - 1, y);
		sf::Color BAPixel = getBAPixel(width - 1, y);
		pixels[arrPos] = BAPixel.r;
		pixels[arrPos + 1] = BAPixel.g;
		pixels[arrPos + 2] = BAPixel.b;
		pixels[arrPos + 3] = BAPixel.a;
	}
}

void Canvas::recusriveBisection(int minX, int minY, int maxX, int maxY, int depth)
{
	if (depth > 1)
	{
		return;
	}

	int spanX = maxX - minX;
	int spanY = maxY - minY;
	if (std::min(spanX, spanY) <= 1)
	{
		return;
	}
	if (!isBorderOneColor(minX, minY, maxX, maxY))
	{
		if (spanX > spanY)
		{
			int middleX = (minX + maxX) / 2;
			lineY(middleX, minY, maxY);
			recusriveBisection(minX, minY, middleX, maxY, depth + 1);
			recusriveBisection(middleX, minY, maxX, maxY, depth + 1);
		}
		else
		{
			int middleY = (minY + maxY) / 2;
			lineX(minX, middleY, maxX);
			recusriveBisection(minX, minY, maxX, middleY, depth + 1);
			recusriveBisection(minX, middleY, maxX, maxY, depth + 1);
		}
	}
	else
	{
		for (int x = minX + 1; x < maxX; x++)
		{
			for (int y = minY + 1; y < maxY; y++)
			{
				int arrPos = 4 * arrayIndex(x, y);
				pixels[arrPos] = background.r;
				pixels[arrPos + 1] = background.g;
				pixels[arrPos + 2] = background.b;
				pixels[arrPos + 3] = background.a;
			}
		}
	}
}

void Canvas::drawCircle(int x, int y, int radius, sf::Color color)
{
	for (int posX = x - radius; posX < x + radius; posX++)
	{
		for (int posY = y - radius; posY < y + radius; posY++)
		{
			if (posX < 0 || posX > width - 1)
			{
				continue;
			}
			if (posY < 0 || posY > height - 1)
			{
				continue;
			}
			if ((x - posX) * (x - posX) + (y - posY) * (y - posY) > radius * radius)
			{
				continue;
			}

			int arrPos = 4 * arrayIndex(posX, posY);
			BAPixels[arrPos] = color.r;
			BAPixels[arrPos + 1] = color.g;
			BAPixels[arrPos + 2] = color.b;
			BAPixels[arrPos + 3] = color.a;
		}
	}
}

void Canvas::loadBadApple(int frame)
{
	//int BAWidth = 512;
	//int BAHeight = 384;

	std::string framesDirectory = "frames\\";

	char workbuf[80];
	sprintf(workbuf, "frame_%04d.png", frame);

	std::string frameFile = framesDirectory + workbuf;

	sf::Image image;
	image.loadFromFile(frameFile);
	const sf::Uint8* ptr = image.getPixelsPtr();
	for (int i = 0; i < 4 * width * height; i++)
	{
		BAPixels[i] = ptr[i];
	}
}
