# Autódromo 3D — OpenGL

Projeto desenvolvido para a disciplina de **Computação Gráfica** (UFC — Campus de Quixadá) utilizando C++, OpenGL, GLU e FreeGLUT sobre a base do framework `GLUTdoZero`.

A aplicação consiste em uma pista de corrida 3D onde o usuário controla um carro, com física baseada em tempo delta (`dt`), câmera de perseguição, minimapa ortográfico, sombras projetadas no chão e obstáculos com colisão.

## Funcionalidades

* **Veículo (`bib/Carrinho.h` / `bib/Carrinho.cpp`):**
  * Modelado com primitivas do framework (`drawBox`, `gluClosedCylinder`) e polígonos customizados (para-brisa e vidro traseiro inclinados com normais calculadas via `Vetor3D::prodVetorial`).
  * Hierarquia de transformações com `glPushMatrix` / `glPopMatrix` para esterçamento das rodas dianteiras, rotação das 4 rodas, giro do radar no teto e inclinação lateral da carroceria (`rollZ`) nas curvas.
* **Cenário e Física (`bib/Cenario.h` / `bib/Cenario.cpp`):**
  * Pista asfaltada com faixas centrais, zebras internas e externas, arquibancada, postes de luz, árvores, pórtico de largada/chegada com textura quadriculada e rampa inclinada funcional.
  * Leitura contínua de teclas (`glutKeyboardUpFunc` + `glutIgnoreKeyRepeat`) usando `dt` para movimentação suave.
  * Colisão com muretas, ilha central, pilares do pórtico e cones (que são arremessados e tombam no impacto), além de partículas de faísca e tremor na câmera.
  * Projeção planar de sombra no solo (`GUI::shadowMatrixYk`) acompanhando a posição da luz `GL_LIGHT0`.
* **Câmeras e Viewports (`main.cpp`):**
  * Câmera de perseguição em 3ª pessoa com interpolação suave e alternância para câmera orbital livre.
  * Minimapa superior em projeção ortográfica no canto superior direito (`GUI::glScissoredViewport`).
  * Alternância entre janela e tela cheia.

## Estrutura de Arquivos

```text
├── main.cpp                 # Loop principal, cálculo de dt, câmeras, viewports e entrada
├── bib/
│   ├── Carrinho.h / .cpp    # Modelagem e física do carro
│   ├── Cenario.h / .cpp     # Pista, obstáculos, colisões, partículas e sombra
│   ├── Camera*.h / .cpp     # Classes de câmera do framework
│   ├── Desenha.h / .cpp     # Primitivas geométricas auxiliares
│   └── Vetor3D.h / .cpp     # Operações vetoriais
├── gui_glut/                # Configuração de janela, luz e texturas (GLUTdoZero)
├── textures/                # Arquivos de textura
└── run/                     # Executável compilado
```

## Controles

Os comandos de direção foram mapeados no padrão **`ESDF`**:

| Tecla | Ação |
| :--- | :--- |
| `E` | Acelerar |
| `D` | Frear / ré |
| `S` | Virar à esquerda |
| `F` | Virar à direita |
| `T` | Alternar entre janela (`1000x700`) e tela cheia |
| `V` | Alternar entre câmera de perseguição e câmera livre |
| `M` | Mostrar / ocultar minimapa |
| `R` | Resetar posição do carro e reerguer os cones |
| `L` | Ativar / desativar movimentação da luz com o mouse |
| `O` / `o` | Alternar projeção (perspectiva, ortográfica e oblíqua) |

## Como Compilar e Executar

No terminal (PowerShell ou CMD), a partir da pasta raiz do projeto:

```bash
g++ -o run/GLUTdoZero20261.exe main.cpp bib/Carrinho.cpp bib/Cenario.cpp bib/Camera.cpp bib/CameraDistante.cpp bib/CameraJogo.cpp bib/Desenha.cpp bib/Model3D.cpp bib/Vetor3D.cpp bib/Transform.cpp gui_glut/extra.cpp gui_glut/gui.cpp gui_glut/OpenTextures.cpp -I bib -I gui_glut -lopengl32 -lglu32 -lfreeglut -lIL -lassimp
```

Para executar:

```bash
.\run\GLUTdoZero20261.exe
```

## Autoria

* Maria Beatriz Rodrigues de Sousa Fernandes — Computação Gráfica, UFC Campus de Quixadá