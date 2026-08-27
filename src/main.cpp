#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

int main(int argc, char *argv[]) {
  sf::RenderWindow window(sf::VideoMode({1280u, 720u}),
                          "Simulação do Sistema Solar");
  window.setFramerateLimit(60);

  float sunRadius = 30.f;
  sf::CircleShape sun(sunRadius);
  sun.setFillColor(sf::Color::Yellow);
  sun.setOrigin({sunRadius, sunRadius});

  sf::Vector2f windowCenter(static_cast<float>(window.getSize().x) / 2.f,
                            static_cast<float>(window.getSize().y) / 2.f);
  sun.setPosition(windowCenter);

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    window.clear(sf::Color::Black);
    window.draw(sun);
    window.display();
  }

  return 0;
}
