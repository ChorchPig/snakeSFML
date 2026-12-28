#ifndef PROTOTIPOS_H_INCLUDED
#define PROTOTIPOS_H_INCLUDED

#include <vector>

constexpr int LIM_SUP = 3;
constexpr int LIM_INF = 19;
constexpr int LIM_IZQ = 3;
constexpr int LIM_DER = 19;

constexpr int CELL_SIZE = 32;

struct Segmento {
    int x, y;
    Segmento(int _x=0, int _y=0) : x(_x), y(_y) {}
    bool operator==(const Segmento& otro) const {
        return x == otro.x && y == otro.y;
    }
    bool operator!=(const Segmento& otro) const {
        return !(*this==otro);
    }
   Segmento operator-(const Segmento& otro) const {
    return Segmento(x - otro.x, y - otro.y);
    }
};

struct Pasto{
    sf::Texture texture;
    sf::Sprite sprite;
    Pasto(){
        if(!texture.loadFromFile("../resources/grass.png")){
        std::cerr << "No se pudo cargar la imagen. (Pasto)\n";
        }
        sprite.setTexture(texture);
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

    sf::Texture texturaCabeza;
    sf::Texture texturaCuerpo;
    sf::Texture texturaCuerpoGiro;
    sf::Texture texturaCola;

    sf::Sprite sprite;

public:
    Serpiente();
    void imprimirCuerpo(sf::RenderWindow &window);
    void mover(bool crecer);
    void cambiarDireccion(int nuevoX, int nuevoY);
    bool choque() const;
    bool vaAComer(const Manzana& manzana) const;
    const std::vector<Segmento>& getCuerpo() const;
};

void imprimirLimites(sf::RenderWindow &window, Pasto &pasto);
int imprimirPuntaje(sf::RenderWindow &window, const int puntos);
int leerMejorPuntaje();
void guardarMejorPuntaje(int nuevoPuntaje);
int imprimirMejorPuntaje(sf::RenderWindow &window, const int mejor);

#endif