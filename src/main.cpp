#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

constexpr double UA = 1.496e11; // UA em metros
constexpr double G = 6.674e-11; // constante gravitacional, em m^3 kg^-1 s^-2

struct Body {
  sf::Vector2<double> position; // metros
  sf::Vector2<double> velocity; // metros/segundo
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

  sf::Vector2f windowCenter(static_cast<float>(window.getSize().x) / 2.f,
                            static_cast<float>(window.getSize().y) / 2.f);

  constexpr double scale = 250.0 / UA; // pixel por metro
  // Velocidade orbital circular: v = sqrt(G * M_sol / r)
  Body sun{{0.0, 0.0}, {0.0, 0.0}, 1.989e30, 30.f, sf::Color::Yellow};
  Body earth{{UA, 0.0}, {0.0, 29780.0}, 5.972e24, 5.f, sf::Color::Blue};
  // 1 dia simulado por quadro. A 60 quadros/s, 1 orbita completa (365 dias)
  // leva cerca de 6 segundos reais.
  constexpr double dtSim = 60.0 * 60.0 * 24.0;

  sf::CircleShape sunShape(sun.radius);
  sunShape.setFillColor(sun.color);
  sunShape.setOrigin({sun.radius, sun.radius});
  sunShape.setPosition(worldToScreen(sun.position, windowCenter, scale));

  sf::CircleShape earthShape(earth.radius);
  earthShape.setFillColor(earth.color);
  earthShape.setOrigin({earth.radius, earth.radius});

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    // --- Atualizacao da fisica (Euler semi-implicito) ---
    sf::Vector2<double> force = gravitationForce(earth, sun);
    sf::Vector2<double> acceleration = force / earth.mass; // a = F / m

    earth.velocity += acceleration * dtSim;   // velocidade primeiro
    earth.position += earth.velocity * dtSim; // posicao com a velocidade NOVA

    earthShape.setPosition(worldToScreen(earth.position, windowCenter, scale));

    // renderizacao
    window.clear(sf::Color::Black);
    window.draw(sunShape);
    window.draw(earthShape);
    window.display();
  }

  return 0;
}
