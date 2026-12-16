#include <SFML/Graphics.hpp>
#include <iostream>
#include "prototipos.hpp"

using namespace std;

Manzana::Manzana(int _x, int _y){
    if(!texture.loadFromFile("../resources/apple.png")){
        std::cerr << "No se pudo cargar la imagen. (Manzana)\n";
    }
    sprite.setTexture(texture);
	coordX=_x;
	coordY=_y;
}

void Manzana::imprimir(sf::RenderWindow &window){
    sprite.setPosition(coordX*CELL_SIZE, coordY*CELL_SIZE);
	window.draw(sprite);
}

void Manzana::reubicar(const vector<Segmento>& cuerpo) {
    do {
        coordX = rand() % (LIM_DER - LIM_IZQ - 1) + LIM_IZQ + 1;
        coordY = rand() % (LIM_INF - LIM_SUP - 1) + LIM_SUP + 1;
    } 
	while (find(cuerpo.begin(), cuerpo.end(), Segmento{coordX, coordY}) != cuerpo.end());
}

int Manzana::getCoordX() const{ return coordX; }
int Manzana::getCoordY() const{ return coordY; }