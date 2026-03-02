#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML Keyboard Control");
	window.setFramerateLimit(90);

	sf::CircleShape circle(30.f);
	circle.setFillColor(sf::Color::Green);
	circle.setOrigin(sf::Vector2f(30.f, 30.f));
	circle.setPosition(sf::Vector2f(400.f, 300.f));

	float speed = 20.f;

	sf::Clock clock;
	int frameCount = 0;
	// clock.restart();

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		sf::Vector2f position = circle.getPosition();

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
		{
			position.y -= speed;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
		{
			position.y += speed;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
		{
			position.x -= speed;
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
		{
			position.x += speed;
		}

		float radius = 30.f;
		if (position.x < radius) position.x = radius;
		if (position.x > 800.f - radius) position.x = 800.f - radius;
		if (position.y < radius) position.y = radius;
		if (position.y > 600.f - radius) position.y = 600.f - radius;

		circle.setPosition(position);

		window.clear();
		window.draw(circle);
		window.display();

		frameCount++;
		if (clock.getElapsedTime().asSeconds() >= 1.0f)
		{
			std::cout << "FPS: " << frameCount << std::endl;
			frameCount = 0;
			clock.restart(); // 重置时钟
		}
	}
}
