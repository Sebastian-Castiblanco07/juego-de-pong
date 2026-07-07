#include <iostream>
#include <cmath>
#include "raylib.h"

using namespace std;
class Bola{
    private:
    bool derecha;
    bool abajo;
    public:
    float x,y;
    int velocidad_x,velocidad_y;
    int radio;
    float ancho_pantalla;
    float largo_pantalla;

    void dibujar(){
        DrawCircle(x,y,radio,WHITE);
    };
    void mover(){
        // movimiento para x
        if(x>= ancho_pantalla || x<=0){
            derecha = !derecha;
        }
        if(derecha){
            x += velocidad_x;

        }else{
            x -= velocidad_x;
        }
        //movimiento para y
        if(y>=largo_pantalla || y<=0){
            abajo = !abajo;
        }
        if(abajo){
            y += velocidad_y;

        }else{
            y -= velocidad_y;
        }

    };

};

class raqueta{
    public: 
    float x,y;
    float ancho, largo;
    int largoPantalla;
    int velocidad;

    void dibujar(){
        DrawRectangle(x,y,ancho,largo,WHITE);
    };
    void mover(){
        borrar();
        if(IsKeyDown(KEY_UP)&& y-velocidad >=0){
            y = y - velocidad;
        }
        if(IsKeyDown(KEY_DOWN) &&y+velocidad+largo <=largoPantalla){
            y = y + velocidad;
        }
        
    };
    void borrar(){
        //codigo para borrar la posicion actual
    };


};
class raquetaCpu: public raqueta{

};
raqueta jugador;
raquetaCpu npc;
Bola bola;

int main () {
    struct Color azulOscuro ={44,44,127,255};
    const int ancho = 800;
    const int largo = 600;
    const int anchoRaquetas = floor(ancho/50);
    const int largoRaquetas = floor(largo/4);
    //inicializar los valores del objeto "bola"
    bola.radio = 15;
    bola.x = ancho/2;
    bola.y = largo/2;
    bola.velocidad_x = 7;
    bola.velocidad_y = 7;
    bola.ancho_pantalla = ancho;
    bola.largo_pantalla = largo;
    //iniciar los valores de "jugador"
    jugador.x = 10;
    jugador.y = largo/2 - largoRaquetas/2;
    jugador.ancho = anchoRaquetas;
    jugador.largo = largoRaquetas;
    jugador.largoPantalla = largo;
    jugador.velocidad = 6;
    //incializar los valores de npc
    npc.y = largo/2 - largoRaquetas/2;
    npc.x = 10;
    npc.ancho = anchoRaquetas;
    npc.largo = largoRaquetas;
    npc.largoPantalla = largo;
    npc.velocidad = 6;

InitWindow(ancho,largo,"My pong game");
SetTargetFPS(60);
while(WindowShouldClose() == false){
    BeginDrawing();
//dibujar el escenario
    /*DrawLine(0,largo/2-largoRaquetas/2,ancho,largo/2-largoRaquetas/2,WHITE);
    linea para ajustar, borrar despues*/
    DrawLine(ancho/2,0,ancho/2,largo,WHITE);
    ClearBackground(azulOscuro);
 // mover objetos
    jugador.mover();
    bola.mover();
    //dibujar objetos
    DrawRectangle(ancho-10-anchoRaquetas,largo/2-largoRaquetas/2,anchoRaquetas,largoRaquetas,WHITE);//raqueta derecha
    bola.dibujar();
    jugador.dibujar();  //Raqueta izquierda
    EndDrawing();



}
CloseWindow();
}