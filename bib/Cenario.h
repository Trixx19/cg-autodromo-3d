#ifndef CENARIO_H
#define CENARIO_H

#include <vector>
#include "gui.h"
#include "Carrinho.h"

struct Cone {
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    bool derrubado;
    float angQueda;
    float velAngQueda;
    float dirQuedaX;
    float dirQuedaZ;
};

struct Arvore {
    float x;
    float z;
    float escala;
};

struct Particula {
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    float vida;
    float r;
    float g;
    float b;
};

class Cenario {
public:
    std::vector<Cone> cones;
    std::vector<Arvore> arvores;
    std::vector<Particula> particulas;

    Cenario();
    void inicializarObstaculos();
    float calcularAlturaRampa(float x, float z, float &inclinacaoGraus);
    void atualizar(float dt, Carrinho &carro);
    void desenhar(Carrinho &carro, bool desenharSombra);

private:
    void emitirParticulasImpacto(float x, float y, float z, float nx, float nz, int qtd, float r, float g, float b);
    void verificarColisoes(Carrinho &carro);
    void desenharPistaAsfalto();
    void desenharZebrasCircuito();
    void desenharRampa();
    void desenharPorticoChegada();
    void desenharCones();
    void desenharArvores();
    void desenharArquibancada();
    void desenharPostesLuz();
    void desenharParticulas();
};

#endif