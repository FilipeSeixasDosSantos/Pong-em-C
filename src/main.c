#include <raylib.h>
#include <stdio.h>

#define LARGURA_W 700
#define ALTURA_W 500

void JogadorConfig();
void BollConfig();

typedef struct Player
{
    Vector2 pos;
    Vector2 dimensao;
    float raio;
}Player;

Player square1 = {
    .pos.x = 10,
    .pos.y = 10,
    .dimensao.x = 15, 
    .dimensao.y = 100, 
};
Player square2 = {
    .pos.x = (LARGURA_W-25),
    .pos.y = 100, 
    .dimensao.x = 15, 
    .dimensao.y = 100, 
    };

Player boll = {
    .pos.x = 350, 
    .pos.y = 250, 
    .raio = 7.0f, 
};

int pontos1 = 0;
int pontos2 = 0;
float velocidadeBollx = 400.0f;
float velocidadeBolly = 400.0f;

int main(void){
    InitWindow(LARGURA_W, ALTURA_W, "Pong C");
    SetTargetFPS(60);

    int velocidade = 450;
    int direcao = 0;
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        boll.pos.x += velocidadeBollx * dt;
        boll.pos.y += velocidadeBolly * dt;

        if(boll.pos.y - boll.raio <= 0 || boll.pos.y + boll.raio > ALTURA_W){velocidadeBolly = -velocidadeBolly;}
            if (boll.pos.x - boll.raio <= 0){
                pontos2++;
                boll.pos.x = 350;
                boll.pos.y = 250;
            }
            if (boll.pos.x + boll.raio >= LARGURA_W){
                pontos1++;
               boll.pos.x = 350;
               boll.pos.y = 250;
            }

        // update
        if(IsKeyDown(KEY_W)){square1.pos.y -= velocidade * dt;}
        if(IsKeyDown(KEY_S)){square1.pos.y += velocidade * dt;}
        if(IsKeyDown(KEY_UP)){square2.pos.y -= velocidade * dt;}
        if(IsKeyDown(KEY_DOWN)){square2.pos.y += velocidade * dt;}

        if ( boll.pos.x + boll.raio >= square2.pos.x &&
        boll.pos.x - boll.raio <= square2.pos.x + square2.dimensao.x &&
        boll.pos.y + boll.raio >= square2.pos.y &&
        boll.pos.y - boll.raio <= square2.pos.y + square2.dimensao.y    
        ){velocidadeBollx = -velocidadeBollx;}
    
        if ( boll.pos.x + boll.raio >= square1.pos.x &&
        boll.pos.x - boll.raio <= square1.pos.x + square1.dimensao.x &&
        boll.pos.y + boll.raio >= square1.pos.y &&
        boll.pos.y - boll.raio <= square1.pos.y + square1.dimensao.y    
        ){velocidadeBollx = -velocidadeBollx;}

       
        BeginDrawing();
        ClearBackground(BLACK);
            JogadorConfig();
            BollConfig();
            DrawText(TextFormat("%d", pontos1), 300, 10, 35, WHITE);
            DrawText(TextFormat("%d", pontos2), 385, 10, 35, WHITE);
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}


void JogadorConfig(){

    DrawRectangle(square1.pos.x, square1.pos.y, square1.dimensao.x, square1.dimensao.y, WHITE);
    DrawRectangle(square2.pos.x, square2.pos.y, square2.dimensao.x, square2.dimensao.y, WHITE);

    if(square1.pos.y <= 0){
        square1.pos.y = 0;
    }else if(square1.pos.y >= 395){
        square1.pos.y = 395;
    }
    if(square2.pos.y <= 0){
        square2.pos.y = 0;
    }else if(square2.pos.y >= 395){
        square2.pos.y = 395;
    }        
    
}

void BollConfig(){
    DrawCircle(boll.pos.x, boll.pos.y, boll.raio, WHITE);
}