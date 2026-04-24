#include <SFML/Graphics.hpp>
#include <vector>
#include <random>

// Estructura para manejar cada celda de la rejilla
struct Cell {
    sf::RectangleShape shape;
    sf::Time timeLeft = sf::Time::Zero;
    bool isActive = false;
};

/*  
    struct Cell {
        sf::RectangleShape shape; // Forma de la celda
        sf:: Time timeLeft = sf::Time::Zero;
        bool isActive = false;
    }
*/

/*
    struc Cell {
        sf::RectangleShape shape;
        sf:: Time timeLeft = sf::Time::Zero;
        bool isActive = false;
    }
*/


int main() {
    // Configuración de la rejilla
    const int rows = 20;
    const int cols = 20;
    const float cellSize = 30.f;
    // const float cellSize = 30.0f;
    const sf::Time duration = sf::seconds(3.0f);
    // const sf::Time duration = sf::seconds(3.0f);
    // cosnt sf::Time duration = sf::seconds(3.0f);

    sf::RenderWindow window(sf::VideoMode({(unsigned int)(cols * cellSize), (unsigned int)(rows * cellSize)}), "Rejilla Interactiva SFML 3");

    // Inicializar la rejilla
    std::vector<Cell> grid(rows * cols);
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            int index = y * cols + x;
            grid[index].shape.setSize({cellSize - 1.f, cellSize - 1.f}); // -1 para el borde
            grid[index].shape.setPosition({x * cellSize, y * cellSize});
            grid[index].shape.setFillColor(sf::Color(50, 50, 50)); // Color base oscuro
        }
    }

    /*
    for (int y=0; y<rows; ++y){
        for (int x=0; x<cols; ++x) {
            
        }
    }
    */

    // Generador de números aleatorios
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(100, 255);

    sf::Clock frameClock;

    while (window.isOpen()) {
        sf::Time dt = frameClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // 1. Detección del Mouse
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        int gridX = mousePos.x / (int)cellSize;
        int gridY = mousePos.y / (int)cellSize;

        // Si el mouse está dentro de los límites
        if (gridX >= 0 && gridX < cols && gridY >= 0 && gridY < rows) {
            int index = gridY * cols + gridX;
            
            // Iluminar con color aleatorio
            grid[index].shape.setFillColor(sf::Color(dis(gen), dis(gen), dis(gen)));
            grid[index].timeLeft = duration;
            grid[index].isActive = true;
        }

        // 2. Actualización del Tiempo
        for (auto& cell : grid) {
            if (cell.isActive) {
                cell.timeLeft -= dt;
                if (cell.timeLeft <= sf::Time::Zero) {
                    cell.timeLeft = sf::Time::Zero;
                    cell.isActive = false;
                    cell.shape.setFillColor(sf::Color(50, 50, 50)); // Volver al base
                }
            }
        }

        // 3. Renderizado
        window.clear();
        for (const auto& cell : grid) {
            window.draw(cell.shape);
        }
        window.display();
    }

    return 0;
}