#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

constexpr double UA = 1.496e11; // UA em metros
constexpr double G = 6.674e-11; // constante gravitacional, em m^3 kg^-1 s^-2

struct Body {
  sf::Vector2<double> position; // metros
  double mass;                  // kg
  float radius;                 // pixels (nao fisico, visual)
  sf::Color color;
};

sf::Vector2f worldToScreen(sf::Vector2<double> posWorld,
                           sf::Vector2f screenOrigin, double scale) {
  return sf::Vector2f(
      screenOrigin.x + static_cast<float>(posWorld.x * scale),
      screenOrigin.y - static_cast<float>(posWorld.y * scale) // Y invertido
  );
}
sf::Vector2<double> gravitationForce(const Body &body, const Body &other) {
  sf::Vector2<double> r = other.position - body.position; // de body ate other
  double distance = std::sqrt(r.x * r.x + r.y * r.y);
  double forceMagnitude = G * body.mass * other.mass / (distance * distance);
  sf::Vector2<double> direction = r / distance; // vetor unitario
  return direction * forceMagnitude;
}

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
