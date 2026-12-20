#include "Platform/Platform.hpp"

#include <iostream>

#include "canvas.h"

int main()
{
	util::Platform platform;
	int width = 512;
	int height = 384;
	sf::RenderWindow window;
	// in Windows at least, this must be called before creating the window
	float screenScalingFactor = platform.getScreenScalingFactor(window.getSystemHandle());
	// Use the screenScalingFactor
	window.create(sf::VideoMode(width * screenScalingFactor, height * screenScalingFactor), "SFML works!");
	platform.setIcon(window.getSystemHandle());

	Canvas canvas(width, height);

	sf::Event event;

	// if u uncomment right stuff you can get a canvas on which you can paint and it will do the fractal rendering of idk what to call it

	//bool changed = false;
	int frame = 1;
	int lastFrame = 300;

	while (window.isOpen())
	{
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
			if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					std::cout << "left clicked at: " << event.mouseButton.x << " " << event.mouseButton.y << std::endl;

					canvas.drawCircle(event.mouseButton.x, event.mouseButton.y, 20, sf::Color(255, 255, 255, 255));
					//changed = true;
				}
				if (event.mouseButton.button == sf::Mouse::Right)
				{
					//std::cout << "right clicket at: " << event.mouseButton.x << " " << event.mouseButton.y << std::endl;
					//canvas.drawCircle(event.mouseButton.x, event.mouseButton.y, 20, sf::Color(0, 0, 0, 255));
					canvas.loadBadApple(frame);
					frame++;
					//changed = true;
				}
			}
		}
		if (frame == lastFrame + 1)
		{
			break;
		}
		canvas.loadBadApple(frame);

		//if(changed){
		//changed = false;
		window.clear();

		canvas.borders();
		canvas.recusriveBisection(0, 0, width - 1, height - 1, -20);
		canvas.draw(window);

		//window.draw(shape);
		window.display();
		//}

		std::string saveDir = "output\\";
		char workbuf[80];
		sprintf(workbuf, "frame_%04d.png", frame);
		std::string fileName = saveDir + workbuf;
		canvas.save(fileName);
		frame++;
	}

	return 0;
}
