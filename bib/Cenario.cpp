#include "Cenario.h"
#include <cmath>
#include <cstdlib>

#ifndef PI
#define PI 3.14159265358979323846
#endif

Cenario::Cenario() {
    inicializarObstaculos();
}

void Cenario::inicializarObstaculos() {
    cones.clear();
    particulas.clear();

    float posCones[][2] = {
        { 6.2f,  7.5f},
        { 8.8f,  7.5f},
        {-6.2f,  7.5f},
        {-8.8f,  7.5f},
        { 0.0f,  6.5f},
        { 0.0f,  8.8f},
        { 0.0f, -6.5f},
        { 0.0f, -8.8f}
    };
    for (int i = 0; i < 8; i++) {
        cones.push_back({posCones[i][0], 0.0f, posCones[i][1], 0.0f, 0.0f, 0.0f, false, 0.0f, 0.0f, 0.0f, 0.0f});
    }

    arvores.clear();
    float posArvores[][3] = {
        {-2.5f, -2.5f, 1.1f},
        { 2.5f, -2.2f, 0.9f},
        {-2.2f,  2.4f, 1.2f},
        { 2.4f,  2.5f, 1.0f},
        { 0.0f,  0.0f, 1.35f},
        {-13.5f, -10.0f, 1.2f},
        {-13.8f,  -2.0f, 1.0f},
        {-13.5f,   7.5f, 1.3f},
        { 13.5f,  -8.0f, 1.1f},
        { 13.8f,   1.5f, 1.25f},
        { 13.5f,   9.5f, 1.0f},
        { -8.0f, -13.8f, 1.15f},
        {  0.0f, -14.0f, 1.3f},
        {  8.5f, -13.8f, 1.05f},
        { -7.5f,  13.8f, 1.2f},
        {  7.5f,  13.8f, 1.1f}
    };
    for (int i = 0; i < 16; i++) {
        arvores.push_back({posArvores[i][0], posArvores[i][1], posArvores[i][2]});
    }
}

void Cenario::emitirParticulasImpacto(float x, float y, float z, float nx, float nz, int qtd, float r, float g, float b) {
    for (int i = 0; i < qtd; i++) {
        float rx = ((rand() % 200) - 100) / 100.0f;
        float ry = (rand() % 100) / 100.0f;
        float rz = ((rand() % 200) - 100) / 100.0f;
        Particula p;
        p.x = x;
        p.y = y + 0.25f;
        p.z = z;
        p.vx = (nx * 3.5f) + rx * 2.5f;
        p.vy = 2.0f + ry * 3.0f;
        p.vz = (nz * 3.5f) + rz * 2.5f;
        p.vida = 0.45f + ((rand() % 30) / 100.0f);
        p.r = r;
        p.g = g;
        p.b = b;
        particulas.push_back(p);
    }
}

float Cenario::calcularAlturaRampa(float x, float z, float &inclinacaoGraus) {
    float rampaXMin = -9.2f, rampaXMax = -5.8f;
    float zInicio = -3.0f, zTopo = 0.0f, zFim = 3.0f;
    float alturaMax = 0.85f;

    inclinacaoGraus = 0.0f;
    if (x < rampaXMin || x > rampaXMax || z < zInicio || z > zFim) {
        return 0.0f;
    }

    float angRad = atan2(alturaMax, 3.0f);
    float angDeg = angRad * 180.0f / (float)PI;

    if (z <= zTopo) {
        float t = (z - zInicio) / (zTopo - zInicio);
        inclinacaoGraus = -angDeg;
        return t * alturaMax;
    } else {
        float t = (zFim - z) / (zFim - zTopo);
        inclinacaoGraus = angDeg;
        return t * alturaMax;
    }
}

void Cenario::verificarColisoes(Carrinho &carro) {
    float rad = carro.angY * (float)PI / 180.0f;
    Vetor3D dirCarro(sin(rad), 0.0f, cos(rad));
    Vetor3D posCarro(carro.x, 0.0f, carro.z);
    float velAbs = fabs(carro.velocidade);

    float limiteExt = 10.75f;
    if (carro.x > limiteExt) {
        carro.x = limiteExt;
        if (velAbs > 0.8f) {
            emitirParticulasImpacto(carro.x + 0.5f, carro.y, carro.z, -1.0f, 0.0f, 14, 1.0f, 0.85f, 0.2f);
            carro.aplicarImpacto(-1.0f, 0.0f, 0.35f);
        }
    } else if (carro.x < -limiteExt) {
        carro.x = -limiteExt;
        if (velAbs > 0.8f) {
            emitirParticulasImpacto(carro.x - 0.5f, carro.y, carro.z, 1.0f, 0.0f, 14, 1.0f, 0.85f, 0.2f);
            carro.aplicarImpacto(1.0f, 0.0f, 0.35f);
        }
    }

    if (carro.z > limiteExt) {
        carro.z = limiteExt;
        if (velAbs > 0.8f) {
            emitirParticulasImpacto(carro.x, carro.y, carro.z + 0.5f, 0.0f, -1.0f, 14, 1.0f, 0.85f, 0.2f);
            carro.aplicarImpacto(0.0f, -1.0f, 0.35f);
        }
    } else if (carro.z < -limiteExt) {
        carro.z = -limiteExt;
        if (velAbs > 0.8f) {
            emitirParticulasImpacto(carro.x, carro.y, carro.z - 0.5f, 0.0f, 1.0f, 14, 1.0f, 0.85f, 0.2f);
            carro.aplicarImpacto(0.0f, 1.0f, 0.35f);
        }
    }

    float limiteInn = 5.45f;
    if (fabs(carro.x) < limiteInn && fabs(carro.z) < limiteInn) {
        float penX = limiteInn - fabs(carro.x);
        float penZ = limiteInn - fabs(carro.z);
        if (penX < penZ) {
            float sx = (carro.x >= 0.0f) ? 1.0f : -1.0f;
            carro.x = sx * limiteInn;
            if (velAbs > 0.8f) {
                emitirParticulasImpacto(carro.x, carro.y, carro.z, sx, 0.0f, 12, 1.0f, 0.85f, 0.2f);
                carro.aplicarImpacto(sx, 0.0f, 0.30f);
            }
        } else {
            float sz = (carro.z >= 0.0f) ? 1.0f : -1.0f;
            carro.z = sz * limiteInn;
            if (velAbs > 0.8f) {
                emitirParticulasImpacto(carro.x, carro.y, carro.z, 0.0f, sz, 12, 1.0f, 0.85f, 0.2f);
                carro.aplicarImpacto(0.0f, sz, 0.30f);
            }
        }
    }

    float pilares[2][2] = { {5.35f, 0.0f}, {9.65f, 0.0f} };
    for (int p = 0; p < 2; p++) {
        Vetor3D posPilar(pilares[p][0], 0.0f, pilares[p][1]);
        Vetor3D diff = posCarro - posPilar;
        float dist = diff.modulo();
        if (dist < 0.90f && dist > 0.001f) {
            diff.normaliza();
            carro.x = posPilar.x + diff.x * 0.92f;
            carro.z = posPilar.z + diff.z * 0.92f;
            emitirParticulasImpacto(posPilar.x, carro.y, posPilar.z, diff.x, diff.z, 16, 1.0f, 0.7f, 0.15f);
            carro.aplicarImpacto(diff.x, diff.z, 0.45f);
        }
    }

    for (size_t i = 0; i < cones.size(); i++) {
        Vetor3D posCone(cones[i].x, 0.0f, cones[i].z);
        Vetor3D diff = posCone - posCarro;
        float dist = diff.modulo();
        if (dist < 0.95f && dist > 0.001f) {
            diff.normaliza();
            float impulso = (velAbs > 1.5f) ? velAbs * 1.15f : 3.2f;
            cones[i].vx = diff.x * impulso + dirCarro.x * 1.5f;
            cones[i].vz = diff.z * impulso + dirCarro.z * 1.5f;
            cones[i].vy = 2.4f + (impulso * 0.18f);
            cones[i].derrubado = true;
            cones[i].velAngQueda = 340.0f;
            cones[i].dirQuedaX = diff.x;
            cones[i].dirQuedaZ = diff.z;

            cones[i].x += diff.x * 0.25f;
            cones[i].z += diff.z * 0.25f;

            emitirParticulasImpacto(cones[i].x, 0.1f, cones[i].z, diff.x, diff.z, 8, 1.0f, 0.5f, 0.1f);
            carro.velocidade *= 0.88f;
            carro.tremorCamera = 0.15f;
        }
    }
}

void Cenario::atualizar(float dt, Carrinho &carro) {
    verificarColisoes(carro);

    for (size_t i = 0; i < cones.size(); i++) {
        if (cones[i].derrubado || fabs(cones[i].vx) > 0.01f || fabs(cones[i].vz) > 0.01f) {
            cones[i].x += cones[i].vx * dt;
            cones[i].y += cones[i].vy * dt;
            cones[i].z += cones[i].vz * dt;

            if (cones[i].y > 0.14f || cones[i].vy > 0.0f) {
                cones[i].vy -= 14.0f * dt;
                if (cones[i].y <= 0.14f && cones[i].vy < 0.0f) {
                    cones[i].y = 0.14f;
                    cones[i].vy = -cones[i].vy * 0.35f;
                    if (fabs(cones[i].vy) < 0.4f) cones[i].vy = 0.0f;
                }
            }

            cones[i].vx *= pow(0.08f, dt);
            cones[i].vz *= pow(0.08f, dt);

            if (cones[i].angQueda < 86.0f) {
                cones[i].angQueda += cones[i].velAngQueda * dt;
                if (cones[i].angQueda > 86.0f) cones[i].angQueda = 86.0f;
            }
        }
    }

    for (size_t i = 0; i < particulas.size(); ) {
        particulas[i].x += particulas[i].vx * dt;
        particulas[i].y += particulas[i].vy * dt;
        particulas[i].z += particulas[i].vz * dt;
        particulas[i].vy -= 12.0f * dt;
        particulas[i].vida -= dt;

        if (particulas[i].vida <= 0.0f || particulas[i].y < 0.0f) {
            particulas.erase(particulas.begin() + i);
        } else {
            i++;
        }
    }
}

void Cenario::desenharPistaAsfalto() {
    GUI::setColor(0.18f, 0.52f, 0.20f, 1.0f, false);
    GUI::drawFloor(34.0f, 34.0f, 1.0f, 1.0f, 16.0f, 16.0f);

    GUI::setColor(0.22f, 0.23f, 0.26f, 1.0f, true);
    glPushMatrix();
        glTranslatef(0.0f, 0.003f, 0.0f);
        GUI::drawQuad(22.0f, 22.0f, 1.0f, 1.0f, 10.0f, 10.0f);
    glPopMatrix();

    GUI::setColor(0.20f, 0.56f, 0.22f, 1.0f, false);
    glPushMatrix();
        glTranslatef(0.0f, 0.006f, 0.0f);
        GUI::drawQuad(9.6f, 9.6f, 0.8f, 0.8f, 4.0f, 4.0f);
    glPopMatrix();

    GUI::setColor(0.95f, 0.82f, 0.15f, 1.0f, false);
    for (float pos = -7.0f; pos <= 7.0f; pos += 2.0f) {
        GUI::drawBox( 7.42f, 0.007f, pos - 0.5f,  7.58f, 0.010f, pos + 0.5f);
        GUI::drawBox(-7.58f, 0.007f, pos - 0.5f, -7.42f, 0.010f, pos + 0.5f);
        GUI::drawBox(pos - 0.5f, 0.007f,  7.42f, pos + 0.5f, 0.010f,  7.58f);
        GUI::drawBox(pos - 0.5f, 0.007f, -7.58f, pos + 0.5f, 0.010f, -7.42f);
    }
}

void Cenario::desenharZebrasCircuito() {
    float ext = 11.4f;
    float passoExt = 1.52f;
    int idx = 0;

    for (float pos = -ext; pos < ext; pos += passoExt) {
        if (idx % 2 == 0) GUI::setColor(0.88f, 0.14f, 0.14f, 1.0f, true);
        else GUI::setColor(0.96f, 0.96f, 0.96f, 1.0f, true);

        GUI::drawBox(pos, 0.0f, -ext - 0.35f, pos + passoExt, 0.28f, -ext);
        GUI::drawBox(pos, 0.0f,  ext, pos + passoExt, 0.28f,  ext + 0.35f);
        GUI::drawBox(-ext - 0.35f, 0.0f, pos, -ext, 0.28f, pos + passoExt);
        GUI::drawBox( ext, 0.0f, pos,  ext + 0.35f, 0.28f, pos + passoExt);
        idx++;
    }

    float inn = 4.8f;
    float passoInn = 1.2f;
    idx = 0;
    for (float pos = -inn; pos < inn; pos += passoInn) {
        if (idx % 2 == 0) GUI::setColor(0.88f, 0.14f, 0.14f, 1.0f, true);
        else GUI::setColor(0.96f, 0.96f, 0.96f, 1.0f, true);

        GUI::drawBox(pos, 0.0f, -inn, pos + passoInn, 0.14f, -inn + 0.25f);
        GUI::drawBox(pos, 0.0f,  inn - 0.25f, pos + passoInn, 0.14f,  inn);
        GUI::drawBox(-inn, 0.0f, pos, -inn + 0.25f, 0.14f, pos + passoInn);
        GUI::drawBox( inn - 0.25f, 0.0f, pos,  inn, 0.14f, pos + passoInn);
        idx++;
    }
}

void Cenario::desenharRampa() {
    float x0 = -9.2f, x1 = -5.8f;
    float z0 = -3.0f, zTopo = 0.0f, z1 = 3.0f;
    float h = 0.85f;

    Vetor3D nSubida = (Vetor3D(x1, 0, z0) - Vetor3D(x0, 0, z0)).prodVetorial(Vetor3D(x1, h, zTopo) - Vetor3D(x0, 0, z0));
    nSubida.normaliza();

    Vetor3D nDescida = (Vetor3D(x1, h, zTopo) - Vetor3D(x0, h, zTopo)).prodVetorial(Vetor3D(x1, 0, z1) - Vetor3D(x0, h, zTopo));
    nDescida.normaliza();

    GUI::setColor(0.92f, 0.62f, 0.10f, 1.0f, true);
    glBegin(GL_QUADS);
        glNormal3f(nSubida.x, nSubida.y, nSubida.z);
        glVertex3f(x0, 0.0f, z0);
        glVertex3f(x1, 0.0f, z0);
        glVertex3f(x1, h,    zTopo);
        glVertex3f(x0, h,    zTopo);

        glNormal3f(nDescida.x, nDescida.y, nDescida.z);
        glVertex3f(x0, h,    zTopo);
        glVertex3f(x1, h,    zTopo);
        glVertex3f(x1, 0.0f, z1);
        glVertex3f(x0, 0.0f, z1);
    glEnd();

    GUI::setColor(0.32f, 0.34f, 0.38f, 1.0f, true);
    glBegin(GL_TRIANGLES);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(x0, 0.0f, z0);
        glVertex3f(x0, h,    zTopo);
        glVertex3f(x0, 0.0f, z1);

        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(x1, 0.0f, z0);
        glVertex3f(x1, 0.0f, z1);
        glVertex3f(x1, h,    zTopo);
    glEnd();
}

void Cenario::desenharPorticoChegada() {
    float cx = 7.5f;
    float cz = 0.0f;

    GUI::setColor(0.20f, 0.24f, 0.32f, 1.0f, true);
    GUI::drawBox(cx - 2.3f, 0.0f, cz - 0.2f, cx - 2.0f, 2.6f, cz + 0.2f);
    GUI::drawBox(cx + 2.0f, 0.0f, cz - 0.2f, cx + 2.3f, 2.6f, cz + 0.2f);

    GUI::habilitaTextura(true, false, 0);
    GUI::selecionaTextura(9);
    GUI::setColor(1.0f, 1.0f, 1.0f, 1.0f, false);
    GUI::drawBox(cx - 2.35f, 2.25f, cz - 0.25f, cx + 2.35f, 2.75f, cz + 0.25f);

    glPushMatrix();
        glTranslatef(cx, 0.008f, cz);
        GUI::drawQuad(4.2f, 1.1f, 0.5f, 0.5f, 4.0f, 1.0f);
    glPopMatrix();
    GUI::desabilitaTextura(true, false);
}

void Cenario::desenharCones() {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    for (size_t i = 0; i < cones.size(); i++) {
        glPushMatrix();
            glTranslatef(cones[i].x, cones[i].y, cones[i].z);
            if (cones[i].derrubado) {
                glRotatef(cones[i].angQueda, cones[i].dirQuedaZ, 0.0f, -cones[i].dirQuedaX);
            }
            GUI::setColor(0.95f, 0.45f, 0.05f, 1.0f, true);
            glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
            Desenha::gluClosedCylinder(quad, 0.24, 0.04, 0.65, 16, 4);

            GUI::setColor(0.96f, 0.96f, 0.96f, 1.0f, true);
            glTranslatef(0.0f, 0.0f, 0.25f);
            Desenha::gluClosedCylinder(quad, 0.17, 0.13, 0.14, 16, 2);
        glPopMatrix();
    }

    gluDeleteQuadric(quad);
}

void Cenario::desenharParticulas() {
    glDisable(GL_LIGHTING);
    for (size_t i = 0; i < particulas.size(); i++) {
        glColor3f(particulas[i].r, particulas[i].g, particulas[i].b);
        glPushMatrix();
            glTranslatef(particulas[i].x, particulas[i].y, particulas[i].z);
            glutSolidSphere(0.055, 8, 8);
        glPopMatrix();
    }
    if (glutGUI::iluminacao) glEnable(GL_LIGHTING);
}

void Cenario::desenharArvores() {
    GLUquadric* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    for (size_t i = 0; i < arvores.size(); i++) {
        glPushMatrix();
            glTranslatef(arvores[i].x, 0.0f, arvores[i].z);
            glScalef(arvores[i].escala, arvores[i].escala, arvores[i].escala);

            GUI::setColor(0.42f, 0.26f, 0.13f, 1.0f, false);
            glPushMatrix();
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                Desenha::gluClosedCylinder(quad, 0.18, 0.13, 1.25, 12, 2);
            glPopMatrix();

            GUI::setColor(0.12f, 0.44f, 0.16f, 1.0f, true);
            glPushMatrix();
                glTranslatef(0.0f, 1.05f, 0.0f);
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                Desenha::gluClosedCylinder(quad, 0.85, 0.10, 1.15, 14, 2);
            glPopMatrix();

            GUI::setColor(0.16f, 0.54f, 0.20f, 1.0f, true);
            glPushMatrix();
                glTranslatef(0.0f, 1.75f, 0.0f);
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                Desenha::gluClosedCylinder(quad, 0.62, 0.02, 0.95, 14, 2);
            glPopMatrix();
        glPopMatrix();
    }

    gluDeleteQuadric(quad);
}

void Cenario::desenharArquibancada() {
    float xBase = 12.6f;
    for (int degrau = 0; degrau < 4; degrau++) {
        if (degrau % 2 == 0) GUI::setColor(0.75f, 0.78f, 0.82f, 1.0f, true);
        else GUI::setColor(0.20f, 0.35f, 0.65f, 1.0f, true);

        float x0 = xBase + degrau * 0.45f;
        float y1 = 0.35f + degrau * 0.35f;
        GUI::drawBox(x0, 0.0f, -4.5f, x0 + 0.45f, y1, 4.5f);
    }

    GUI::setColor(0.25f, 0.28f, 0.32f, 1.0f, true);
    GUI::drawBox(xBase + 1.55f, 0.0f, -4.3f, xBase + 1.75f, 2.5f, -4.1f);
    GUI::drawBox(xBase + 1.55f, 0.0f,  4.1f, xBase + 1.75f, 2.5f,  4.3f);

    GUI::setColor(0.88f, 0.14f, 0.14f, 1.0f, true);
    GUI::drawBox(xBase - 0.2f, 2.45f, -4.6f, xBase + 1.9f, 2.60f, 4.6f);
}

void Cenario::desenharPostesLuz() {
    float posPostes[][2] = {
        { 11.9f,  6.0f},
        { 11.9f, -6.0f},
        {-11.9f,  6.0f},
        {-11.9f, -6.0f}
    };

    GLUquadric* quad = gluNewQuadric();
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
            glTranslatef(posPostes[i][0], 0.0f, posPostes[i][1]);
            GUI::setColor(0.30f, 0.32f, 0.36f, 1.0f, true);
            glPushMatrix();
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                Desenha::gluClosedCylinder(quad, 0.08, 0.06, 3.2f, 10, 1);
            glPopMatrix();

            float dirBraco = (posPostes[i][0] > 0) ? -0.65f : 0.65f;
            GUI::drawBox(dirBraco < 0 ? dirBraco : 0.0f, 3.12f, -0.05f, dirBraco > 0 ? dirBraco : 0.0f, 3.20f, 0.05f);

            GUI::setColor(1.0f, 0.96f, 0.70f, 1.0f, true);
            GUI::drawSphere(dirBraco, 3.08f, 0.0f, 0.14f);
        glPopMatrix();
    }
    gluDeleteQuadric(quad);
}

void Cenario::desenhar(Carrinho &carro, bool desenharSombra) {
    float luzX = 5.0f + glutGUI::lx;
    float luzY = 8.0f + glutGUI::ly;
    float luzZ = 4.0f + glutGUI::lz;

    GUI::setLight(0, 5.0f, 8.0f, 4.0f, true, false);

    desenharPistaAsfalto();
    desenharZebrasCircuito();
    desenharRampa();
    desenharPorticoChegada();
    desenharArquibancada();
    desenharPostesLuz();
    desenharArvores();
    desenharCones();
    desenharParticulas();
    carro.desenhar(false);

    if (desenharSombra && glutGUI::iluminacao && glutGUI::enabled_light[0]) {
        GLfloat shadowMat[4][4];
        GLfloat lightPos[4] = { luzX, luzY, luzZ, 1.0f };
        GUI::shadowMatrixYk(shadowMat, lightPos, 0.012f);

        glDisable(GL_LIGHTING);
        GUI::setColor(0.10f, 0.10f, 0.12f, 0.75f, false);
        glPushMatrix();
            GUI::glMultTransposeMatrixf(&shadowMat[0][0]);
            carro.desenhar(true);
        glPopMatrix();
        glEnable(GL_LIGHTING);
    }
}