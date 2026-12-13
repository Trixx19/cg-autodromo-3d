#ifndef CARRINHO_H
#define CARRINHO_H

#include "gui.h"

class Carrinho {
public:
    float x;
    float y;
    float z;
    float angY;
    float angX;
    float rollZ;
    float velocidade;
    float angVolante;
    float giroRoda;
    float angRadar;
    float tremorCamera;

    Carrinho();
    void reset();
    void atualizar(float dt, bool frente, bool re, bool esquerda, bool direita, float alturaChao, float inclinacaoChao);
    void aplicarImpacto(float nx, float nz, float intensidade);
    void desenhar(bool modoSombra = false);

private:
    void desenharParaBrisaInclinado();
    void desenharVidroTraseiro();
    void desenharAerofolio(bool modoSombra);
    void desenharRoda(bool modoSombra);
};

#endif