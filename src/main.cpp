#include <SFML/Graphics.hpp>

int main(int argc, char *argv[]) {
  sf::RenderWindow window(sf::VideoMode({1280u, 720u}),
                          "Simulação do Sistema Solar");
  window.setFramerateLimit(60);

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    window.clear(sf::Color::Black);
    window.display();
  }

  return 0;
}
