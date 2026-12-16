#ifndef PROTOTIPOS_H_INCLUDED
#define PROTOTIPOS_H_INCLUDED

#include <vector>
/*
constexpr int ARRIBA    = 72;
constexpr int ABAJO     = 80;
constexpr int IZQUIERDA = 75;
constexpr int DERECHA   = 77;
constexpr int ESC       = 27;
*/

constexpr int LIM_SUP = 3;
constexpr int LIM_INF = 19;
constexpr int LIM_IZQ = 3;
constexpr int LIM_DER = 19;

constexpr int CELL_SIZE = 32;

void imprimirLimites(sf::RenderWindow &window);
int imprimirPuntaje(sf::RenderWindow &window, int puntos);
int leerMejorPuntaje();
void guardarMejorPuntaje(int nuevoPuntaje);
int imprimirMejorPuntaje(sf::RenderWindow &window, int mejor);

struct Segmento {
    int x, y;
    Segmento(int _x, int _y) : x(_x), y(_y) {}
    bool operator==(const Segmento& otro) const {
        return x == otro.x && y == otro.y;
    }
    bool operator!=(const Segmento& otro) const {
        return x != otro.x && y != otro.y;
    }
};

class Manzana {
    int coordX, coordY;
    sf::Texture texture;
    sf::Sprite sprite;
public:
    Manzana(int _x, int _y);
    int getCoordX() const;
    int getCoordY() const;
    void reubicar(const std::vector<Segmento>&snake);
    void imprimir(sf::RenderWindow &window);
};

class Serpiente {
    int directionX, directionY;
    std::vector<Segmento> cuerpo;
public:
    Serpiente();
    void imprimirCuerpo(sf::RenderWindow &window);
    void mover(bool crecer);
    void cambiarDireccion(int nuevoX, int nuevoY);
    bool choque() const;
    bool vaAComer(const Manzana& manzana) const;
    const std::vector<Segmento>& getCuerpo() const;
};

#endif