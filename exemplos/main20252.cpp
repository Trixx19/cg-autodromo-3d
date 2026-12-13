#include <iostream>
using namespace std;

#include <gui.h>
#include <Model3D.h>
#include <Transform.h>

Model3D esqueleto = Model3D("3ds/skeleton.3ds");


void modelagemTeste() {
    // glDisable(GL_CULL_FACE);

    // glBegin(GL_POLYGON);
    //     glNormal3f(0,0,1);
    //     glVertex3f(0,0,0);
    //     glVertex3f(1,0,0);
    //     glVertex3f(0.5,0.5,0);
    // glEnd();
    // glBegin(GL_POLYGON);
    //     glNormal3f(0,0,-1);
    //     glVertex3f(0,0,0);
    //     glVertex3f(0.5,0.5,0);
    //     glVertex3f(1,0,0);
    // glEnd();

    glBegin(GL_POLYGON);
        glNormal3f(0,0,1);
        glVertex3f(0,0,0);
        glVertex3f(1,0,0);
        glVertex3f(1,1,0);
        glVertex3f(0,1,0);
    glEnd();

    glBegin(GL_POLYGON);
        glNormal3f(1,0,0);
        glVertex3f(1,0,0);
        glVertex3f(1,0,-1);
        glVertex3f(1,1,-1);
        glVertex3f(1,1,0);
    glEnd();
}

// float px = 0.0;
// float py = 0.0;
// float raio = 0.2;
// float az = 0.0;

//classe para controlar transformacoes
Transform t;

// void desenhaAnterior() {
//     GUI::displayInit();




//     glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
//     glLoadIdentity();

//     gluLookAt(glutGUI::cam->e.x,glutGUI::cam->e.y,glutGUI::cam->e.z, glutGUI::cam->c.x,glutGUI::cam->c.y,glutGUI::cam->c.z, glutGUI::cam->u.x,glutGUI::cam->u.y,glutGUI::cam->u.z);
//     //gluLookAt(0,10,20,  0,0,0,  0,1,0);





//     GUI::setLight(0, 3.0, 2.0, 5.0, true, false);

//     GUI::drawOrigin(0.5);

//     GUI::setColor(0.8,0.8,0.8);
//     GUI::drawFloor(5,5);

//     // GUI::setColor(0.8,0.8,0.1);
//     // GUI::drawSphere(px,py,0, raio);
//     // // px -= 0.01;
//     // // if (px < -2.0) px = 2.0;

//     // modelagemTeste();


    
//     // glRotatef(az, 0,0,1);
//     // glTranslatef(px,py,0);
    
//     //chama as transformacoes de translacao, rotacao e escala
//     t.apply();


//     // glTranslatef(0,t.pos.y,0);

//     // glTranslatef(2,1,0);
//     // glRotatef(45,0,0,1);

//     // glTranslatef(0,t.pos.y,0);
    

//     // GUI::drawOrigin(0.5);
//     // glTranslatef(0,0.4,0);

//     // glScalef(1,1,1);
//     // glRotatef(90,1,0,0);
//     // glTranslatef(0,0,0);

//     // glScalef(0.01,0.01,0.01);
//     // esqueleto.draw(true);

//     glBegin(GL_POLYGON);
//         glNormal3f(0,-1,0);
//         glVertex3f(0,2,0);
//         glVertex3f(1,2,0);
//         glVertex3f(1,2,1);
//     glEnd();

//     // glBegin(GL_POLYGON);
//     //     glNormal3f(0,-1,0);
//     //     GUI::setColor(0.8,0.8,0.0);
//     //     glVertex3f(0,2,0);
//     //     GUI::setColor(0.8,0.0,0.0);
//     //     glVertex3f(1,2,0);
//     //     GUI::setColor(0.0,0.8,0.0);
//     //     glVertex3f(1,2,1);
//     // glEnd();








//     // px += 0.2*glutGUI::drx;
//     // py += 0.2*glutGUI::dry;
//     // raio += 0.02*glutGUI::dlx;
//     // az += 1.0*glutGUI::dlrx;

//     //atualiza a transformacao com base no movimento do mouse
//     t.updateByMouse();


//     GUI::displayEnd();
// }

void global2Cam(Vetor3D olho, Vetor3D centro, Vetor3D up) {
    Vetor3D k_ = (olho - centro);
    k_.normaliza();
    Vetor3D i_ = up.prodVetorial(k_);
    i_.normaliza();
    Vetor3D j_ = k_.prodVetorial(i_);
    j_.normaliza();

    // monta a matriz de rotacao inversa/transposta
    GLfloat Rt[16] = {
        i_.x, i_.y, i_.z, 0,
        j_.x, j_.y, j_.z, 0,
        k_.x, k_.y, k_.z, 0,
         0,    0,    0,   1
    };
    //mas como o OpenGL usa matrizes coluna-major,
    //para aplicar a matriz corretamente, como mostrado acima,
    //precisamos transpor a matriz para considerar como linha-major

    //por isso aparece "MultTranspose", para compensar a forma como o OpenGL armazena as matrizes
    GUI::glMultTransposeMatrixf(Rt);
    glTranslatef(-olho.x, -olho.y, -olho.z);
    //como a matriz de conversao de coordenadas do local para o global é dada por T . R,
    //entao a matriz inversa de conversao de coordenadas do global para o local da câmera é dada por Rt . Tinv
    //Tcam = Rt * Tinv

    // outra forma de fazer a mesma coisa seria montar a matriz inversa completa
    GLfloat Tcam[16] = {
        i_.x, i_.y, i_.z, -olho.prodEscalar(i_),
        j_.x, j_.y, j_.z, -olho.prodEscalar(j_),
        k_.x, k_.y, k_.z, -olho.prodEscalar(k_),
         0,    0,    0,        1
    };
    // GUI::glMultTransposeMatrixf(Tcam);
}

void global2Cam_usandoForward(Vetor3D olho, Vetor3D centro, Vetor3D up) {
    Vetor3D f = (centro - olho); //f significa "forward" ( f = -k_ )
    f.normaliza();
    Vetor3D s = f.prodVetorial(up); //s significa "side" ( s = i_ )
    s.normaliza();
    Vetor3D u = s.prodVetorial(f); //u significa "up" ( u = j_ )
    u.normaliza();

    // monta a matriz de rotacao inversa/transposta
    GLfloat Rt[16] = {
        s.x, s.y, s.z, 0,
        u.x, u.y, u.z, 0,
       -f.x,-f.y,-f.z, 0,
         0,   0,   0,  1
    };
    //mas como o OpenGL usa matrizes coluna-major,
    //para aplicar a matriz corretamente, como mostrado acima,
    //precisamos transpor a matriz para considerar como linha-major
    
    //por isso aparece "MultTranspose", para compensar a forma como o OpenGL armazena as matrizes
    GUI::glMultTransposeMatrixf(Rt);
    glTranslatef(-olho.x, -olho.y, -olho.z);
    //como a matriz de conversao de coordenadas do local para o global é dada por T . R,
    //entao a matriz inversa de conversao de coordenadas do global para o local da câmera é dada por Rt . Tinv
    //Tcam = Rt * Tinv

    // outra forma de fazer a mesma coisa seria montar a matriz inversa completa
    GLfloat Tcam[16] = {
        s.x, s.y, s.z, -olho.prodEscalar(s),
        u.x, u.y, u.z, -olho.prodEscalar(u),
       -f.x,-f.y,-f.z,  olho.prodEscalar(f),
         0,   0,   0,       1
    };
    // GUI::glMultTransposeMatrixf(Tcam);
}

void cenario() {


    // configura a iluminacao
    GUI::setLight(0, 3.0, 2.0, 5.0, true, false);

    // desenha o sistema de coordenadas global (eixos e chao)
    GUI::drawOrigin(0.5);

    GUI::setColor(0.8,0.8,0.8, 1, true);
    GUI::drawFloor(5,5, 0.03,0.03);




    //chama as transformacoes paramétricas de translacao, rotacao e escala
    t.apply();

    // cubo de teste
    GUI::drawOrigin(0.5);

    //GUI::glShearXf(t.pos.x,0.0); //cisalhamento em X com Y fixo
    //GUI::glShearYf(t.pos.y,0.0); //cisalhamento em Y com X fixo
    //GUI::glShearXf(t.pos.x,t.pos.y); //cisalhamento em X e em Z com Y fixo
    // GUI::glShearXYf(t.pos.x,t.pos.y); //cisalhamento em X e Y com Z fixo

    GUI::setColor(0.8,0.8,0.8, 1, true);
    // GUI::drawBox(-0.5,0.0,-0.5, 0.5,1.0,0.5);
    // GUI::drawBox(0.0,0.0,0.0, 1.0,1.0,1.0);
    GUI::drawSphere(0,0,0, 0.3);

    // esqueleto
    // GUI::drawOrigin(0.5);
    // glTranslatef(0,0.4,0);

    // glScalef(1,1,1);
    // glRotatef(90,1,0,0);
    // glTranslatef(0,0,0);

    // glScalef(0.01,0.01,0.01);
    // esqueleto.draw(true);
}

void desenha() {
    GUI::displayInit();

    //vp 1
    glViewport(0,0, glutGUI::width, glutGUI::height);

    glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
    glLoadIdentity();
    // monta a matriz Tcam de transformacao da camera (global para camera)
    global2Cam_usandoForward(glutGUI::cam->e, glutGUI::cam->c, glutGUI::cam->u);

    cenario();


    //vp 2
    // GUI::glScissoredViewport(0, glutGUI::height/2, glutGUI::width/2, glutGUI::height/2);

    // glMatrixMode(GL_MODELVIEW); // Tcam . Tobj
    // glLoadIdentity();
    // // monta a matriz Tcam de transformacao da camera (global para camera)
    // gluLookAt(0,10,20,  0,0,0,  0,1,0);

    // cenario();




    //atualiza os parâmetros das transformacoes com base no movimento do mouse
    t.updateByMouse();


    GUI::displayEnd();
}

void teclado(unsigned char key, int x, int y) {
    GUI::keyInit(key,x,y);

    switch (key) {
    case ' ':
        glutGUI::trans_obj = !glutGUI::trans_obj;
        break;
    case 'l':
        glutGUI::trans_luz = !glutGUI::trans_luz;
        break;

    case 'i':
        t.reset();
        break;

    // case 'a':
    //     px -= 0.1;
    //     break;
    // case 'd':
    //     px += 0.1;
    //     break;
    // case 's':
    //     py -= 0.1;
    //     break;
    // case 'w':
    //     py += 0.1;
    //     break;
    }
}

int main() {
    cout << "Hello World!" << endl;
    // GUI gui = GUI(800,600);
    GUI gui = GUI(800,600,desenha,teclado);
}


//-----------------------
//inicializando OpenGL
//while(true) {
//    desenha();
//    interacaoUsuario();
//    //if () {
//    //    break;
//    //}
//}

