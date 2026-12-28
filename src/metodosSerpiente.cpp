#include <iostream>
#include <SFML/Graphics.hpp>
#include "prototipos.hpp"
#include <cmath>

constexpr float OFFSET = 90.f;
constexpr float PI = 3.1415f;

using namespace std;

Serpiente::Serpiente(){
    for(int i=0; i<3; i++){
        cuerpo.emplace_back((LIM_IZQ+LIM_DER)/2 - i, (LIM_SUP+LIM_INF)/2);
    }
    
    if(!texturaCabeza.loadFromFile("../resources/snake_head.png")){
        cerr << "No se pudo cargar la imagen. (Cabeza)\n";
    }
    if(!texturaCuerpo.loadFromFile("../resources/snake_body.png")){
        cerr << "No se pudo cargar la imagen. (Cuerpo)\n";
    }
    if(!texturaCuerpoGiro.loadFromFile("../resources/snake_body_turn.png")){
        cerr << "No se pudo cargar la imagen. (Cuerpo giro)\n";
    }
    if(!texturaCola.loadFromFile("../resources/snake_tail.png")){
        cerr << "No se pudo cargar la imagen. (Cola)\n";
    }
    
    directionX=1;
    directionY=0;
}

void Serpiente::imprimirCuerpo(sf::RenderWindow& window) {
    for (size_t i = 0; i < cuerpo.size(); i++) {
        float angle=0.f;
        if (i == 0){ //cabeza
            sprite.setTexture(texturaCabeza);
            angle = atan2(directionY, directionX) * 180.f / PI;
        }
        else if (i == cuerpo.size() - 1){ //cola
            Segmento dir;
            sprite.setTexture(texturaCola);
            dir = cuerpo[i-1] - cuerpo[i];
            angle = atan2(dir.y, dir.x) * 180.f / PI;
        }
        else{ //cuerpo
            Segmento dirAnterior = cuerpo[i-1] - cuerpo[i];
            Segmento dirSiguiente = cuerpo[i+1] - cuerpo[i];
            bool recto = (dirAnterior.x == dirSiguiente.x) || (dirAnterior.y == dirSiguiente.y);
            if(recto){
                sprite.setTexture(texturaCuerpo);
                angle = atan2(dirAnterior.y, dirAnterior.x) * 180.f / PI;
            }
            else{
                sprite.setTexture(texturaCuerpoGiro);
                angle=180.f; //agrego esto porque el renderizado quedó exactamente opuesto a lo esperado
                if (dirAnterior.x != 0) {
                    if (dirAnterior.x > 0)
                        angle += (dirSiguiente.y < 0) ? 0.f : 90.f;
                    else
                        angle += (dirSiguiente.y < 0) ? 270.f : 180.f;
                }
                else {
                    if (dirAnterior.y < 0)
                        angle += (dirSiguiente.x > 0) ? 0.f : 270.f;
                    else
                        angle += (dirSiguiente.x > 0) ? 90.f : 180.f;
                }
            }

        }

        sprite.setPosition(
            cuerpo[i].x * CELL_SIZE + CELL_SIZE / 2.f,
            cuerpo[i].y * CELL_SIZE + CELL_SIZE / 2.f
        );
        sprite.setOrigin(CELL_SIZE / 2.f, CELL_SIZE / 2.f);
        sprite.setRotation(angle+OFFSET);
        window.draw(sprite);
    }
}

void Serpiente::mover(bool crecer){
    Segmento nuevaCabeza = {
        cuerpo[0].x + directionX,
        cuerpo[0].y + directionY
    };
    cuerpo.insert(cuerpo.begin(), nuevaCabeza);
    if (!crecer)
        cuerpo.pop_back();
}

void Serpiente::cambiarDireccion(int nuevoX, int nuevoY){ //si se cambia la dirección muy rápido es posible que la serpiente haga un giro de 180°
    if((directionX!=0 && directionX!=-nuevoX) || (directionY!=0 && directionY!=-nuevoY)){
        directionX=nuevoX; 
        directionY=nuevoY;
    }
}

bool Serpiente::choque() const{ //En algunos casos es posible que la serpiente no reconozca su propio cuerpo.
    bool choque=false;
    Segmento sigFrame = {
        cuerpo[0].x + directionX,
        cuerpo[0].y + directionY
    };

    if (sigFrame.x > LIM_DER - 1 || sigFrame.x < LIM_IZQ || sigFrame.y > LIM_INF - 1 || sigFrame.y < LIM_SUP) //colisión contra los bordes
        choque=true;
    else{ //colisión contra el cuerpo
        int longitud=cuerpo.size(), i=0;
        while(!choque && i<longitud ){
            choque=(sigFrame==cuerpo[i]);
            i++;
        }
    }
    return choque;
}

bool Serpiente::vaAComer(const Manzana& manzana) const{
    Segmento sigFrame = {
        cuerpo[0].x + directionX,
        cuerpo[0].y + directionY
    };
    return (sigFrame.x==manzana.getCoordX() && sigFrame.y==manzana.getCoordY());
}

const vector<Segmento> & Serpiente::getCuerpo() const{ return cuerpo; }
