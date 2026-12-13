#include <iostream>
using namespace std;

#include <gui.h>
#include "Transform.h"

#include "Model3D.h"

Model3D esqueleto("3ds/skeleton.3ds");

float px = 0.0;
float py = 0.0;
float raio = 0.0; // Define the radius of the sphere

Transform transf;

void casa() {

    //face frontal
    glBegin(GL_POLYGON);
        glNormal3f(0,0,1);
        glVertex3f(0, 0, 1);
        glVertex3f(1, 0, 1);
        glVertex3f(1, 1, 1);
        glVertex3f(0, 1, 1);
    glEnd();
    //face lateral direita
    glBegin(GL_POLYGON);
        glNormal3f(1,0,0);
        glVertex3f(1, 0, 1);
        glVertex3f(1, 0, 0);
        glVertex3f(1, 1, 0);
        glVertex3f(1, 1, 1);
    glEnd();
    //face lateral esquerda
    glBegin(GL_POLYGON);
        glNormal3f(-1,0,0);
        glVertex3f(0, 0, 0);
        glVertex3f(0, 0, 1);
        glVertex3f(0, 1, 1);
        glVertex3f(0, 1, 0);
    glEnd();
    //face de baixo
    glBegin(GL_POLYGON);
        glNormal3f(0,-1,0);
        glVertex3f(0, 0, 0);
        glVertex3f(1, 0, 0);
        glVertex3f(1, 0, 1);
        glVertex3f(0, 0, 1);
    glEnd();
    //face de cima
    glBegin(GL_POLYGON);
        glNormal3f(0,1,0);
        glVertex3f(0, 1, 0);
        glVertex3f(0, 1, 1);
        glVertex3f(1, 1, 1);
        glVertex3f(1, 1, 0);
    glEnd();
    //face traseira
    glBegin(GL_POLYGON);
        glNormal3f(0,0,-1);
        glVertex3f(0, 0, 0);
        glVertex3f(0, 1, 0);
        glVertex3f(1, 1, 0);
        glVertex3f(1, 0, 0);
    glEnd();

    // //telhado copilot
    // glBegin(GL_POLYGON);
    //     glNormal3f(0,1,0);
    //     glVertex3f(0, 1, 0);
    //     glVertex3f(0.5, 1.5, 0);
    //     glVertex3f(1, 1, 0);
    //     glVertex3f(1, 1, 1);
    //     glVertex3f(0.5, 1.5, 1);
    //     glVertex3f(0, 1, 1);
    // glEnd();
    // //face lateral direita do telhado
    // glBegin(GL_POLYGON);
    //     glNormal3f(1,0,0);
    //     glVertex3f(1, 1, 0);
    //     glVertex3f(1, 1, 1);
    //     glVertex3f(0.5, 1.5, 1);
    //     glVertex3f(0.5, 1.5, 0);
    // glEnd();
    // //face lateral esquerda do telhado
    // glBegin(GL_POLYGON);
    //     glNormal3f(-1,0,0);
    //     glVertex3f(0, 1, 0);
    //     glVertex3f(0.5, 1.5, 0);
    //     glVertex3f(0.5, 1.5, 1);
    //     glVertex3f(0, 1, 1);
    // glEnd();
}

void convGlobalToCam( Vetor3D &olho, Vetor3D &centro, Vetor3D &up ) {
    // Converte as coordenadas globais para coordenadas da camera
    Vetor3D Oc = olho; // origem do sistema local da camera
    Vetor3D kc = olho - centro; // z local da camera
    !kc; // normaliza kc (torna unitario)
    Vetor3D ic = up ^ kc; // x local da camera
    !ic; // normaliza ic (torna unitario)
    Vetor3D jc = kc ^ ic; // j local da camera
    !jc; // normaliza jc (torna unitario)

    // Define a matriz de transformacao da camera
    float Tcam[16] = {
        ic.x, ic.y, ic.z, -(ic*Oc),
        jc.x, jc.y, jc.z, -(jc*Oc),
        kc.x, kc.y, kc.z, -(kc*Oc),
           0,    0,    0,       1
    };
    // Aplica a matriz de transformacao
    GUI::glMultTransposeMatrixf(Tcam);

}

void cenario() {
    // GUI::setLight(id, posx,posy,posz, true, false);
    GUI::setLight(0, 3,4,2, true, false);
    // GUI::setLight(1, 1,2,0, true, false);
    // GUI::setLight(2, -1,2,0, true, false);
    
    GUI::drawOrigin(0.5);
    // GUI::drawOriginAL(2.0, 0.2);

    GUI::setColor(0.5, 0.5, 0.7);
    GUI::drawFloor(5, 5);

    // GUI::drawSphere(px, py, 0, raio);
    // px -= 0.001;

    // glPointSize( 5 ) ;
    // glLineWidth( 2 ) ;

    // glBegin(GL_POLYGON); // glBegin(GL_POINTS); // glBegin(GL_LINE_LOOP);
    // glNormal3f(0,-1,0);
    //     GUI::setColor(1.0, 0.0, 0.0); // Red color
    //     glVertex3f(0, 2, 0);
    //     GUI::setColor(0.0, 1.0, 0.0); // Green color
    //     glVertex3f(1, 2, 0);
    //     GUI::setColor(0.0, 0.0, 1.0); // Blue color
    //     glVertex3f(1, 2, 1);
    // glEnd();

    // glTranslatef(px, py, 0);
    // glRotatef(raio, 0, 0, 1); // Rotate around Z-axis
    // glScalef(2, 1, 1); // Scale the object

    glPushMatrix();
        transf.apply();
        // transf.apply2D();

        // GUI::glShearXf(transf.pos.x, 0.0);
        // GUI::glShearYf(transf.pos.y, 0.0);

        // glTranslatef(1.5, 1.5, 0); // Move the origin to the center of the house
        casa();

        float s = 0.05; // Scale factor
        glRotatef(90, 1,0,0);
        glScalef(s, s, s); // Scale the house down
        esqueleto.draw();
    glPopMatrix();


    // glPushMatrix();
    //     glTranslatef(px, py, 0);
    //     glRotatef(raio, 0, 0, 1); // Rotate around Z-axis
    //     glScalef(2, 1, 1); // Scale the object

    //     casa();
    // glPopMatrix();

    // glPushMatrix();
    //     glTranslatef(5, 7, 0);
    //     glRotatef(45, 0, 0, 1); // Rotate around Z-axis
    //     glScalef(1, 2, 1); // Scale the object

    //     casa();
    // glPopMatrix();









    // glPushMatrix();
    //     transf.apply();

    //     casa();
    //     glPushMatrix();
    //         transf.apply();

    //         casa();
    //     glPopMatrix();
    // glPopMatrix();
}

void desenha() {
    GUI::displayInit();

    //canto inferior esquerdo da janela
    glViewport(0, 0, glutGUI::width/2, glutGUI::height/2);

    glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
    glLoadIdentity();
    gluLookAt(10,2,0, 0,0,0, 0,1,0);
    cenario();

    //canto inferior direito da janela
    glViewport(glutGUI::width/2, 0, glutGUI::width/2, glutGUI::height/2);

    glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
    glLoadIdentity();
    gluLookAt(0,2,10, 0,0,0, 0,1,0);
    cenario();

    //canto superior esquerdo da janela
    glViewport(0, glutGUI::height/2, glutGUI::width/2, glutGUI::height/2);

    glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
    glLoadIdentity();
    gluLookAt(glutGUI::cam->e.x,glutGUI::cam->e.y,glutGUI::cam->e.z, glutGUI::cam->c.x,glutGUI::cam->c.y,glutGUI::cam->c.z, glutGUI::cam->u.x,glutGUI::cam->u.y,glutGUI::cam->u.z);
    cenario();

    //canto superior direito da janela
    glViewport(glutGUI::width/2, glutGUI::height/2, glutGUI::width/2, glutGUI::height/2);

    glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
    glLoadIdentity();
    gluLookAt(0,10,0, 0,0,0, 0,0,-1);
    cenario();

    // px = px + 0.2*glutGUI::drx;
    // py = py + 0.2*glutGUI::dry;
    // raio += 0.02*glutGUI::dlx;

    transf.updateByMouse();
    // transf.updateByMouse2D();

    GUI::displayEnd();
}

void teclado(unsigned char tecla, int xMouse, int yMouse) {
    GUI::keyInit(tecla, xMouse, yMouse);

    switch (tecla) {
        case ' ':
            glutGUI::trans_obj = !glutGUI::trans_obj;
            break;
        case 'l':
            glutGUI::trans_luz = !glutGUI::trans_luz;
            break;


        case 'a':
            px -= 0.1;
            break;
        case 'd':
            px += 0.1;
            break;
        case 's':
            py -= 0.1;
            break;
        case 'w':
            py += 0.1;
            break;
        default:
            break;
    }

}

int main() {
    cout << "Hello World!" << endl;
    GUI gui = GUI(800,600,desenha,teclado);
}