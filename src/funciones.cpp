#include <iostream>
#include <fstream>
#include <SFML/Graphics.hpp>
#include "prototipos.hpp"

using namespace std;

void imprimirLimites(sf::RenderWindow &window, Pasto &pasto){ //agregar una estructura para no estar cargando el sprite del pasto constantementes
	for(int i=LIM_SUP; i<LIM_INF; i++){
		for(int j=LIM_IZQ; j<LIM_DER; j++){
		    pasto.sprite.setPosition(i*CELL_SIZE, j*CELL_SIZE);
			window.draw(pasto.sprite);
		}
	}
}

int imprimirPuntaje(sf::RenderWindow &window, const int puntos){ 
    sf::Font font;
	if (!font.loadFromFile("../resources/DejaVuSans.ttf")){
		cerr << "No se pudo cargar la fuente. (Puntaje)\n";
		return -1;
	}
	sf::Text texto;
	texto.setFont(font);
	texto.setString("Puntaje: "+to_string(puntos));
	texto.setCharacterSize(15); //Capaz me conviene utilizar una constante definida en prototipos.hpp
	texto.setFillColor(sf::Color::White);
	texto.setPosition(LIM_IZQ*CELL_SIZE, (LIM_SUP-1)*CELL_SIZE);
    window.draw(texto);
    return 0;
}

int leerMejorPuntaje() {
    ifstream file("highscore.bin", ios::binary);
    int mejorPuntaje = 0;
    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(&mejorPuntaje), sizeof(mejorPuntaje));
        file.close();
    }
    return mejorPuntaje;
}

void guardarMejorPuntaje(int nuevoPuntaje) {
    int mejorActual = leerMejorPuntaje();
    if (nuevoPuntaje > mejorActual) {
        ofstream file("highscore.bin", ios::binary | ios::trunc);
        if (file.is_open()) {
            file.write(reinterpret_cast<char*>(&nuevoPuntaje),sizeof(nuevoPuntaje));
            file.close();
        }
    }
}

int imprimirMejorPuntaje(sf::RenderWindow &window, const int mejor){
    sf::Font font;
	if (!font.loadFromFile("../resources/DejaVuSans.ttf")){
		cerr << "No se pudo cargar la fuente. (High-score)\n";
		return -1;
	}
	sf::Text texto;
	texto.setFont(font);
	texto.setString("Mejor: "+to_string(mejor));
	texto.setCharacterSize(15); //Capaz me conviene utilizar una constante definida en prototipos.hpp
	texto.setFillColor(sf::Color::White);
	texto.setPosition((LIM_DER-5)*CELL_SIZE, (LIM_SUP-1)*CELL_SIZE);
    window.draw(texto);
    return 0;
}