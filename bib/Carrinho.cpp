#include "Carrinho.h"
#include <cmath>

#ifndef PI
#define PI 3.14159265358979323846
#endif

Carrinho::Carrinho() {
    reset();
}

void Carrinho::reset() {
    x = 7.5f;
    y = 0.0f;
    z = -4.0f;
    angY = 0.0f;
    angX = 0.0f;
    rollZ = 0.0f;
    velocidade = 0.0f;
    angVolante = 0.0f;
    giroRoda = 0.0f;
    angRadar = 0.0f;
    tremorCamera = 0.0f;
}

void Carrinho::aplicarImpacto(float nx, float nz, float intensidade) {
    x += nx * 0.12f;
    z += nz * 0.12f;
    velocidade = -velocidade * 0.45f;
    tremorCamera = intensidade;
}

void Carrinho::atualizar(float dt, bool frente, bool re, bool esquerda, bool direita, float alturaChao, float inclinacaoChao) {
    float aceleracao = 14.0f;
    float freio = 20.0f;
    float velMaxFrente = 13.5f;
    float velMaxRe = -6.5f;

    if (frente) {
        if (velocidade < 0.0f) velocidade += freio * dt;
        else velocidade += aceleracao * dt;
    } else if (re) {
        if (velocidade > 0.0f) velocidade -= freio * dt;
        else velocidade -= aceleracao * 0.75f * dt;
    } else {
        float atrito = 6.5f * dt;
        if (fabs(velocidade) <= atrito) velocidade = 0.0f;
        else velocidade -= (velocidade > 0.0f ? 1.0f : -1.0f) * atrito;
    }

    if (velocidade > velMaxFrente) velocidade = velMaxFrente;
    if (velocidade < velMaxRe) velocidade = velMaxRe;

    float alvoVolante = 0.0f;
    if (esquerda && !direita) alvoVolante = 32.0f;
    else if (direita && !esquerda) alvoVolante = -32.0f;

    float velVolante = (alvoVolante != 0.0f) ? 140.0f : 180.0f;
    if (angVolante < alvoVolante) {
        angVolante += velVolante * dt;
        if (angVolante > alvoVolante) angVolante = alvoVolante;
    } else if (angVolante > alvoVolante) {
        angVolante -= velVolante * dt;
        if (angVolante < alvoVolante) angVolante = alvoVolante;
    }

    float rad = angY * (float)PI / 180.0f;
    Vetor3D dir(sin(rad), 0.0f, cos(rad));

    x += dir.x * velocidade * dt;
    z += dir.z * velocidade * dt;

    if (fabs(velocidade) > 0.05f) {
        float fatorCurva = (velocidade / velMaxFrente);
        if (fatorCurva > 1.0f) fatorCurva = 1.0f;
        if (fatorCurva < -1.0f) fatorCurva = -1.0f;
        angY += angVolante * 3.4f * fatorCurva * dt;
        giroRoda += (velocidade * dt / 0.23f) * (180.0f / (float)PI);
    }

    float alvoRoll = -(angVolante / 32.0f) * (velocidade / velMaxFrente) * 6.5f;
    rollZ += (alvoRoll - rollZ) * 10.0f * dt;

    y += (alturaChao - y) * 18.0f * dt;
    float alvoAngX = inclinacaoChao * cos(rad);
    angX += (alvoAngX - angX) * 14.0f * dt;

    angRadar += 180.0f * dt;
    if (tremorCamera > 0.0f) {
        tremorCamera -= 2.5f * dt;
        if (tremorCamera < 0.0f) tremorCamera = 0.0f;
    }
}

void Carrinho::desenharParaBrisaInclinado() {
    Vetor3D p0(-0.42f, 0.44f,  0.52f);
    Vetor3D p1( 0.42f, 0.44f,  0.52f);
    Vetor3D p2( 0.36f, 0.74f,  0.12f);
    Vetor3D p3(-0.36f, 0.74f,  0.12f);

    Vetor3D n = (p1 - p0).prodVetorial(p2 - p0);
    n.normaliza();

    glBegin(GL_POLYGON);
        glNormal3f(n.x, n.y, n.z);
        glVertex3f(p0.x, p0.y, p0.z);
        glVertex3f(p1.x, p1.y, p1.z);
        glVertex3f(p2.x, p2.y, p2.z);
        glVertex3f(p3.x, p3.y, p3.z);
    glEnd();
}

void Carrinho::desenharVidroTraseiro() {
    Vetor3D p0( 0.36f, 0.74f, -0.62f);
    Vetor3D p1(-0.36f, 0.74f, -0.62f);
    Vetor3D p2(-0.42f, 0.46f, -0.95f);
    Vetor3D p3( 0.42f, 0.46f, -0.95f);

    Vetor3D n = (p1 - p0).prodVetorial(p2 - p0);
    n.normaliza();

    glBegin(GL_POLYGON);
        glNormal3f(n.x, n.y, n.z);
        glVertex3f(p0.x, p0.y, p0.z);
        glVertex3f(p1.x, p1.y, p1.z);
        glVertex3f(p2.x, p2.y, p2.z);
        glVertex3f(p3.x, p3.y, p3.z);
    glEnd();
}

void Carrinho::desenharAerofolio(bool modoSombra) {
    if (!modoSombra) GUI::setColor(0.12f, 0.12f, 0.15f, 1.0f, true);
    GUI::drawBox(-0.34f, 0.46f, -1.04f, -0.28f, 0.68f, -0.94f);
    GUI::drawBox( 0.28f, 0.46f, -1.04f,  0.34f, 0.68f, -0.94f);

    if (!modoSombra) GUI::setColor(0.88f, 0.12f, 0.15f, 1.0f, true);
    GUI::drawBox(-0.54f, 0.66f, -1.12f,  0.54f, 0.71f, -0.90f);
    GUI::drawBox(-0.56f, 0.63f, -1.14f, -0.52f, 0.75f, -0.88f);
    GUI::drawBox( 0.52f, 0.63f, -1.14f,  0.56f, 0.75f, -0.88f);
}

void Carrinho::desenharRoda(bool modoSombra) {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    glPushMatrix();
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, -0.09f);

        if (!modoSombra) GUI::setColor(0.10f, 0.10f, 0.12f, 1.0f, false);
        Desenha::gluClosedCylinder(quad, 0.23, 0.23, 0.18, 24, 4);

        if (!modoSombra) GUI::setColor(0.85f, 0.87f, 0.90f, 1.0f, true);
        glTranslatef(0.0f, 0.0f, -0.005f);
        Desenha::gluClosedCylinder(quad, 0.14, 0.14, 0.19, 18, 2);

        if (!modoSombra) GUI::setColor(0.85f, 0.15f, 0.15f, 1.0f, true);
        glTranslatef(0.0f, 0.0f, -0.005f);
        Desenha::gluClosedCylinder(quad, 0.05, 0.05, 0.20, 12, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
}

void Carrinho::desenhar(bool modoSombra) {
    glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(angY, 0.0f, 1.0f, 0.0f);
        glRotatef(angX, 1.0f, 0.0f, 0.0f);

        glPushMatrix();
            glRotatef(rollZ, 0.0f, 0.0f, 1.0f);

            if (!modoSombra) GUI::setColor(0.12f, 0.12f, 0.14f, 1.0f, true);
            GUI::drawBox(-0.54f, 0.15f, -1.12f,  0.54f, 0.22f, 1.14f);

            if (!modoSombra) GUI::setColor(0.88f, 0.12f, 0.15f, 1.0f, true);
            GUI::drawBox(-0.52f, 0.22f, -1.10f,  0.52f, 0.44f, 0.55f);
            GUI::drawBox(-0.48f, 0.22f,  0.55f,  0.48f, 0.39f, 1.12f);

            if (!modoSombra) GUI::setColor(0.96f, 0.96f, 0.98f, 1.0f, true);
            GUI::drawBox(-0.14f, 0.392f,  0.55f, -0.04f, 0.396f, 1.11f);
            GUI::drawBox( 0.04f, 0.392f,  0.55f,  0.14f, 0.396f, 1.11f);

            if (!modoSombra) GUI::setColor(0.80f, 0.10f, 0.13f, 1.0f, true);
            GUI::drawBox(-0.38f, 0.44f, -0.62f,  0.38f, 0.74f, 0.12f);

            if (!modoSombra) GUI::setColor(0.96f, 0.96f, 0.98f, 1.0f, true);
            GUI::drawBox(-0.12f, 0.742f, -0.60f, -0.03f, 0.746f, 0.10f);
            GUI::drawBox( 0.03f, 0.742f, -0.60f,  0.12f, 0.746f, 0.10f);

            if (!modoSombra) GUI::setColor(0.18f, 0.42f, 0.62f, 0.88f, true);
            desenharParaBrisaInclinado();
            desenharVidroTraseiro();
            GUI::drawBox(-0.39f, 0.46f, -0.54f, -0.38f, 0.68f, 0.04f);
            GUI::drawBox( 0.38f, 0.46f, -0.54f,  0.39f, 0.68f, 0.04f);

            if (!modoSombra) GUI::setColor(0.88f, 0.12f, 0.15f, 1.0f, true);
            GUI::drawBox(-0.62f, 0.44f, 0.16f, -0.48f, 0.50f, 0.26f);
            GUI::drawBox( 0.48f, 0.44f, 0.16f,  0.62f, 0.50f, 0.26f);

            if (!modoSombra) GUI::setColor(0.15f, 0.15f, 0.18f, 1.0f, true);
            GUI::drawBox(-0.28f, 0.23f, 1.11f,  0.28f, 0.33f, 1.14f);

            if (!modoSombra) GUI::setColor(1.0f, 0.96f, 0.65f, 1.0f, true);
            GUI::drawBox(-0.44f, 0.30f, 1.11f, -0.30f, 0.36f, 1.14f);
            GUI::drawBox( 0.30f, 0.30f, 1.11f,  0.44f, 0.36f, 1.14f);

            if (!modoSombra) GUI::setColor(0.95f, 0.08f, 0.08f, 1.0f, true);
            GUI::drawBox(-0.46f, 0.32f, -1.12f, -0.26f, 0.39f, -1.09f);
            GUI::drawBox( 0.26f, 0.32f, -1.12f,  0.46f, 0.39f, -1.09f);

            if (!modoSombra) GUI::setColor(0.75f, 0.78f, 0.82f, 1.0f, true);
            GLUquadric* quadEscap = gluNewQuadric();
            glPushMatrix();
                glTranslatef(-0.22f, 0.19f, -1.18f);
                Desenha::gluClosedCylinder(quadEscap, 0.035, 0.035, 0.12, 12, 1);
                glTranslatef( 0.44f, 0.0f, 0.0f);
                Desenha::gluClosedCylinder(quadEscap, 0.035, 0.035, 0.12, 12, 1);
            glPopMatrix();
            gluDeleteQuadric(quadEscap);

            desenharAerofolio(modoSombra);

            glPushMatrix();
                glTranslatef(0.0f, 0.77f, -0.25f);
                glRotatef(angRadar, 0.0f, 1.0f, 0.0f);
                if (!modoSombra) GUI::setColor(0.10f, 0.60f, 0.98f, 1.0f, true);
                GUI::drawBox(-0.20f, 0.0f, -0.04f, 0.20f, 0.06f, 0.04f);
            glPopMatrix();
        glPopMatrix();

        float posRodas[4][3] = {
            {-0.54f, 0.23f,  0.68f},
            { 0.54f, 0.23f,  0.68f},
            {-0.54f, 0.23f, -0.68f},
            { 0.54f, 0.23f, -0.68f}
        };

        for (int i = 0; i < 4; i++) {
            glPushMatrix();
                glTranslatef(posRodas[i][0], posRodas[i][1], posRodas[i][2]);
                if (i < 2) {
                    glRotatef(angVolante, 0.0f, 1.0f, 0.0f);
                }
                glRotatef(giroRoda, 1.0f, 0.0f, 0.0f);
                desenharRoda(modoSombra);
            glPopMatrix();
        }
    glPopMatrix();
}