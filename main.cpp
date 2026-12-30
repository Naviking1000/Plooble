#include <SFML/Graphics.hpp>
#include <stdio.h>
#include <chrono>
#include <thread>

#include "graphics/graphics.hpp"

#include "helper/input.inl"

int main()
{
	int width =  1600;
	int height = 900;
	sf::RenderWindow window(sf::VideoMode({width, height}), "Plooble");
	bool open = true;
#include "helper/event.inl"
	sf::Texture frameBuffer;
	Graphics g(width, height);

	if (!frameBuffer.resize(sf::Vector2u(width, height)))
	{
		printf("FB resize failed\n");
		return 1;
	}
	frameBuffer.update(0);

	if (g.Init(&frameBuffer))
	{
		printf("Graphics init failed\n");
		return 1;
	}

	sf::Sprite frameSprite(frameBuffer);

	float spriteScaleX = window.getSize().x / (float)width;
	float spriteScaleY = window.getSize().y / (float)height;
	frameSprite.setScale(sf::Vector2f(spriteScaleX, spriteScaleY));

	size_t fps = 60;
	size_t nanoWait = (size_t)((1.0 / (double)fps) * 1000000000);

	size_t waitTime = 0;
	window.setKeyRepeatEnabled(false);
	while (window.isOpen())
	{
		auto startTime = std::chrono::steady_clock::now();

		window.handleEvents(onClose, onKeyPressed, onKeyReleased);
		if (!window.isOpen()) break;

		g.draw();

		window.clear();
		window.draw(frameSprite);
		window.display();

		auto endTime = std::chrono::steady_clock::now();
		auto loopTime = endTime - startTime;
		waitTime += nanoWait - loopTime.count();
		if (waitTime > 0)
		{
			auto sleepStart = std::chrono::steady_clock::now();
			std::this_thread::sleep_for(std::chrono::nanoseconds(waitTime));
			waitTime -= (std::chrono::steady_clock::now() - sleepStart).count();
		}
	}
	return 0;
}
