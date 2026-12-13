#include <iostream>
#include <cmath>
#include <cstdlib>
using namespace std;

#include "gui.h"
#include "Carrinho.h"
#include "Cenario.h"

#ifndef PI
#define PI 3.14159265358979323846
#endif

Carrinho carro;
Cenario cenario;
bool cameraPerseguicao = true;
bool mostrarMinimapa = true;
bool telaCheia = false;

bool teclas[256] = {false};
int ultimoTempoMs = 0;

Vetor3D camPosAtual(7.5f, 2.3f, -8.8f);
Vetor3D camAlvoAtual(7.5f, 0.5f, -2.4f);

void tecladoUp(unsigned char key, int x, int y) {
    teclas[key] = false;
    if (key >= 'a' && key <= 'z') teclas[key - 32] = false;
    if (key >= 'A' && key <= 'Z') teclas[key + 32] = false;
}

void desenha() {
    static bool callbacksRegistrados = false;
    if (!callbacksRegistrados) {
        glutIgnoreKeyRepeat(1);
        glutKeyboardUpFunc(tecladoUp);
        callbacksRegistrados = true;
    }

    glutGUI::width = glutGet(GLUT_WINDOW_WIDTH);
    glutGUI::height = glutGet(GLUT_WINDOW_HEIGHT);

    int tempoAtual = glutGet(GLUT_ELAPSED_TIME);
    if (ultimoTempoMs == 0) ultimoTempoMs = tempoAtual;
    float dt = (tempoAtual - ultimoTempoMs) / 1000.0f;
    ultimoTempoMs = tempoAtual;
    if (dt > 0.05f) dt = 0.05f;
    if (dt <= 0.0f) dt = 0.016f;

    bool frente = teclas['e'] || teclas['E'];
    bool re = teclas['d'] || teclas['D'];
    bool esquerda = teclas['s'] || teclas['S'];
    bool direita = teclas['f'] || teclas['F'];

    float inclinacao = 0.0f;
    float altura = cenario.calcularAlturaRampa(carro.x, carro.z, inclinacao);
    carro.atualizar(dt, frente, re, esquerda, direita, altura, inclinacao);
    cenario.atualizar(dt, carro);

    GUI::displayInit();

    glViewport(0, 0, glutGUI::width, glutGUI::height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (cameraPerseguicao) {
        float rad = carro.angY * (float)PI / 180.0f;
        Vetor3D dir(sin(rad), 0.0f, cos(rad));

        float distCam = 4.6f + (fabs(carro.velocidade) * 0.08f);
        Vetor3D olhoDesejado(carro.x - dir.x * distCam, carro.y + 2.2f, carro.z - dir.z * distCam);
        Vetor3D alvoDesejado(carro.x + dir.x * 1.8f, carro.y + 0.55f, carro.z + dir.z * 1.8f);

        float suavizacao = 1.0f - exp(-10.0f * dt);
        camPosAtual.x += (olhoDesejado.x - camPosAtual.x) * suavizacao;
        camPosAtual.y += (olhoDesejado.y - camPosAtual.y) * suavizacao;
        camPosAtual.z += (olhoDesejado.z - camPosAtual.z) * suavizacao;

        camAlvoAtual.x += (alvoDesejado.x - camAlvoAtual.x) * suavizacao;
        camAlvoAtual.y += (alvoDesejado.y - camAlvoAtual.y) * suavizacao;
        camAlvoAtual.z += (alvoDesejado.z - camAlvoAtual.z) * suavizacao;

        Vetor3D olhoFinal = camPosAtual;
        if (carro.tremorCamera > 0.0f) {
            olhoFinal.x += (((rand() % 200) - 100) / 100.0f) * carro.tremorCamera * 0.35f;
            olhoFinal.y += (((rand() % 200) - 100) / 100.0f) * carro.tremorCamera * 0.35f;
        }

        Vetor3D up(0.0f, 1.0f, 0.0f);
        GUI::global2camera(olhoFinal, camAlvoAtual, up);
    } else {
        GUI::global2camera(glutGUI::cam->e, glutGUI::cam->c, glutGUI::cam->u);
    }

    cenario.desenhar(carro, true);

    if (mostrarMinimapa) {
        int vpW = glutGUI::width / 4;
        int vpH = glutGUI::height / 4;
        GUI::glScissoredViewport(glutGUI::width - vpW - 10, glutGUI::height - vpH - 10, vpW, vpH);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
            glLoadIdentity();
            glOrtho(-14.5, 14.5, -14.5, 14.5, 0.1, 50.0);

            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            gluLookAt(0.0, 22.0, 0.0,  0.0, 0.0, 0.0,  0.0, 0.0, -1.0);

            cenario.desenhar(carro, false);

            glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
    }

    GUI::displayEnd();
}

void tecladoDown(unsigned char key, int x, int y) {
    teclas[key] = true;

    switch (key) {
        case 'e':
        case 'E':
        case 'd':
        case 'D':
        case 's':
        case 'S':
        case 'f':
        case 'F':
            break;
        case 't':
        case 'T':
            telaCheia = !telaCheia;
            if (telaCheia) {
                glutFullScreen();
            } else {
                glutReshapeWindow(1000, 700);
                glutPositionWindow(100, 100);
            }
            break;
        case 'v':
        case 'V':
            cameraPerseguicao = !cameraPerseguicao;
            break;
        case 'm':
        case 'M':
            mostrarMinimapa = !mostrarMinimapa;
            break;
        case 'r':
        case 'R':
            carro.reset();
            cenario.inicializarObstaculos();
            camPosAtual = Vetor3D(carro.x, carro.y + 2.2f, carro.z - 4.6f);
            camAlvoAtual = Vetor3D(carro.x, carro.y + 0.55f, carro.z + 1.8f);
            break;
        case 'l':
            glutGUI::trans_luz = !glutGUI::trans_luz;
            break;
        default:
            GUI::keyInit(key, x, y);
            break;
    }
}

int main() {
    cout << "Autodromo 3D - Controles: E (frente), D (re), S (esq), F (dir), T (tela cheia), V (camera), M (mapa), R (reset)" << endl;
    GUI gui = GUI(1000, 700, desenha, tecladoDown, glutGUI::defaultMouseButton, "Autodromo 3D - Computacao Grafica");
    return 0;
}