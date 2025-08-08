/*  Dilvonei Alves Lacerda Junior - Matrícula: 182050095
    Rafael Cardoso Ferreira - Matrícula: 182050092
    Trabalho de Computação Gráfica - Parte 2
    Curso: Ciências da Computação - UFSJ (Universidade Federal de São João del Rei) */

/*uma cena de suspense, onde uma luz azul que atinge fora da sala da destaque a ela
mostrnado que ha algo de estranho nela, e ao entrar na sala uma luz vermelha sobre a mesa 
da destaque a uma garrafa, mostrando que ha algo suspeito nela */

#include <stdlib.h>
#include <stdio.h>
#include <GL/glut.h>

// Definição de constantes para identificação das listas de exibição
#define MESA 1
#define CHAO 2
#define GARRAFA 3
#define CADEIRA 4

// Variável global para armazenar o modo de visualização atual
int viewMode = 4; 
GLboolean useGouraudShading = GL_TRUE; // Variável global para controlar o modo de sombreamento


//uma luz pontual branca, que simula uma luz padrão da sala, como se fosse uma lampada
void initPointLight(void) {
    
    // Luz ambiente (branca para uma aparência mais neutra)
    GLfloat luzAmbiente[] = {0.5, 0.5, 0.3, 1.0}; // Leve tom de branco com toque de amarelo
    
    // Luz difusa: gradiente de branco para amarelo
    GLfloat luzDifusa[] = {1.0, 1.0, 0.7, 1.0};   // Mais branco com um toque de amarelo (reduzir o componente azul)
    
    // Luz especular: reflexo ligeiramente amarelado
    GLfloat luzEspecular[] = {1.0, 1.0, 0.7, 1.0}; // Reflexo branco com um tom sutil de amarelo
    
    // Posição da luz (como uma luz pontual)
    GLfloat posicaoLuz[] = {0.0, 15.0, 5.4, 1.0}; // '1.0' no w para indicar uma luz pontual
    
    // Atenuação da luz (para luzes pontuais)
    GLfloat atenuacaoConstante = 1.0; // atenuação cnonstante em todas as direçoes
    GLfloat atenuacaoLinear = 0.02; // atenuação linear que a luz diminui em relaçao a distancia de forma linear
    GLfloat atenuacaoQuadratica = 0.01; // atenuação quadratica onde tambem e relacionada com a distancia
    
    // Configura a luz pontual com as propriedades da luz, sua cor ambiente,difusa, especular e sua posição
    glLightfv(GL_LIGHT1, GL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luzDifusa);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luzEspecular);
    glLightfv(GL_LIGHT1, GL_POSITION, posicaoLuz);
    
    // aplicando as atenuações 
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, atenuacaoConstante);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, atenuacaoLinear);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, atenuacaoQuadratica);
    
     // Habilita luz 1
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT1);  
    glEnable(GL_DEPTH_TEST);
}

//uma luz spot light vermelha sobre a a garrafa e a mesa, dando destaque a ambas, principalmente a garrafa
void spotLuz(void) {
    
    GLfloat luzAmbiente[] = {0.5, 0.0, 0.0, 1.0}; // Luz ambiente vermelha
    GLfloat luzDifusa[] = {1.0, 0.0, 0.0, 1.0};    // Vermelho saturado
    GLfloat luzEspecular[] = {1.0, 0.0, 0.0, 1.0}; // Reflexo vermelho
    
    // Posição da luz (acima da mesa e a garrafa)
    GLfloat posicaoLuz[] = {0, 11.0,3.0, 1.0};
    
    // Direção do spotlight (para baixo, no eixo Y negativo)
    GLfloat direcaoLuz[] = {0.0, -1.0, 0.0};

    // Ângulo do cone do spotlight
    GLfloat anguloCorte = 45.0; // Ângulo menor para foco mais estreito
    GLfloat anguloSuavizacao = 1.0; // Ajuste a suavização da spot light
    
    // Configura a luz
    glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular);
    
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);
    glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, direcaoLuz);
    glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, anguloCorte); // Ângulo de corte
    glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, anguloSuavizacao); // Ângulo de suavização

    // aplicando as atenuações em relação a distancia da luz
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.8);  // Atenuação constante
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.02);    // Atenuação linear
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.001); // Atenuação quadrática

    
    glEnable(GL_LIGHTING);  // Habilita iluminação
    glEnable(GL_LIGHT0);    // Habilita luz 0
    glEnable(GL_DEPTH_TEST);  // Habilita teste de profundidade
}

// directional light azul, em que sua direção simula uma luz como se estivesse vindo fora da sala
void initDirectionalLight(void) {
    // Definindo as propriedades da luz direcional
    GLfloat luzAmbiente[] = {0.1, 0.1, 0.2, 1.0}; // Cor ambiente, com leve tom azulado
    GLfloat luzDifusa[] = {0.29, 0.0, 0.51, 1.0};   // Azul índigo como luz difusa
    GLfloat luzEspecular[] = {0.29, 0.0, 0.51, 1.0}; // Reflexo em azul índigo

    // Definindo a direção da luz direcional
    GLfloat direcaoLuz[] = {0.0,0.0,1.0}; // Direção da luz que percorre on eixo z positivo onde normais como no eixo Y nao sao afetadas

    // Configura a luz direcional
    glLightfv(GL_LIGHT2, GL_AMBIENT, luzAmbiente);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, luzDifusa);
    glLightfv(GL_LIGHT2, GL_SPECULAR, luzEspecular);
    
    // Luz direcional é posicionada na direção especificada
    // A posição da luz deve ter w = 0 para luz direcional
    GLfloat posicaoLuz[] = {direcaoLuz[0], direcaoLuz[1], direcaoLuz[2], 0.0};
    glLightfv(GL_LIGHT2, GL_POSITION, posicaoLuz);

    glEnable(GL_LIGHTING);  // Habilita a iluminação
    glEnable(GL_LIGHT2);    // Habilita a luz 2 (direcional)
    glEnable(GL_DEPTH_TEST);  // Habilita o teste de profundidade
}

/*funções com as propriedades de materiais para cada objeto da cena
onde serão usadas na funçõa display */

void setMaterialMesa(void) {
   
    GLfloat mat_ambient[] = { 0.2, 0.1, 0.0, 1.0 };  // cor ambiente do material, Cor marrom escuro 
    GLfloat mat_diffuse[] = { 0.6, 0.3, 0.1, 1.0 };   // cor difusa do material (marrom claro) para a iluminação direta
    GLfloat mat_specular[] = { 0.7, 0.7, 0.7, 1.0 };   //cor especular do material (cinza claro) para o brilho especular
    GLfloat mat_shininess[] = { 80.0 };     // Define o grau de brilho do material          

     //aplicação dos propriedades dos materiais
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
}

void setMaterialChao(void) {
    GLfloat mat_ambient[] = { 0.3, 0.3, 0.3, 1.0 };   // Cinza claro para reflexão ambiente   
    GLfloat mat_diffuse[] = { 0.7, 0.7, 0.7, 1.0 };   // Cinza claro para reflexão difusa 
    GLfloat mat_specular[] = { 0.9, 0.9, 0.9, 1.0 };  // Reflexo especular elevado, quase branco
    
    // Alto brilho para destacar as áreas refletivas 
    GLfloat mat_shininess[] = { 100.0 };  
    
    // Aplicando o material para frente e verso do chão
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
}


void setMaterialGarrafa(void) {
    GLfloat mat_ambient[] = { 0.0, 0.3, 0.0, 1.0 };  //cor ambiente do material,verde escuro para reflexos indiretos.
    GLfloat mat_diffuse[] = { 0.0, 0.7, 0.0, 1.0 };  //cor difusa do material, verde médio para a iluminação direta.
    GLfloat mat_specular[] = { 0.99, 0.99, 0.99, 1.0 }; // cor especular do material, branco quase puro para o brilho especular.
    GLfloat mat_shininess[] = { 5.0 };    // Define o grau de brilho do material

    //aplicação dos propriedades dos materiais
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
}

void setMaterialCadeira(void) {
    // Transição entre roxo escuro e marrom
    GLfloat mat_ambient[] = { 0.2, 0.1, 0.3, 1.0 };   // Predominância de roxo escuro na luz ambiente
    GLfloat mat_diffuse[] = { 0.4, 0.2, 0.3, 1.0 };   // Mistura entre roxo e marrom
    GLfloat mat_specular[] = { 0.5, 0.4, 0.3, 1.0 };  // Especular refletindo transição suave entre as cores
    GLfloat mat_shininess[] = { 70.0 };               // Brilho moderado para suavidade na transição
    
    //aplicação dos propriedades dos materiais
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
}


//  Função para inicializar a mesa
/*  Cada componente da mesa (tampo e pernas) é desenhado usando o primitivo glutWireCube(1.0), 
    permitindo visualizar a estrutura básica da mesa em forma de linhas.*/
void initMesa(void) {
    
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  // Configura o modo de renderização das faces dos polígonos (somente linhas)

    //normalização das normais
    glEnable(GL_NORMALIZE);
    //Inicializa a lista de exibição para a mesa
    glNewList(MESA, GL_COMPILE);

    

    /* Desenha o Tampo da Mesa:
    Um cubo é usado para representar o tampo da mesa.
    O tampo é posicionado na origem e escalado para ficar com 15 unidades de comprimento, 
    1 de espessura e 9 de largura (glScalef(15.0, 1.0, 9.0)).*/
    glPushMatrix();
    glTranslatef(0.0, 0.0, 0.0);  // Posiciona o tampo na altura correta
    glScalef(15.0, 1.0, 9.0);     //scala o cubo para as dimensões do tampo
    glutSolidCube(1.0);             // Desenha o cubo que representa o tampo
    glPopMatrix();

    /*Pernas da Mesa:
    As quatro pernas da mesa são desenhadas individualmente, cada uma sendo um cubo posicionado 
    e escalado para representar as dimensões de uma perna.
    Cada perna é posicionada em relação ao tampo da mesa com as seguintes traduções e escalas:*/

    // Perna frontal esquerda
    glPushMatrix();
    glTranslatef(-7.0, -5.0, -4.0);  // Posiciona a perna na frente, à esquerda
    glScalef(0.7, 9.0, 0.7);         // Escala o cubo para as dimensões da perna
    glutSolidCube(1.0);              // Desenha o cubo que representa a perna
    glPopMatrix();

    //Perna frontal direita
    glPushMatrix();
    glTranslatef(7.0, -5.0, -4.0);   // Posiciona a perna na frente, à direita
    glScalef(0.7, 9.0, 0.7); 
    glutSolidCube(1.0);
    glPopMatrix();

    // Perna traseira esquerda
    glPushMatrix();
    glTranslatef(-7.0, -5.0, 4.0);    // Posiciona a perna atrás, à esquerda
    glScalef(0.7, 9.0, 0.7); 
    glutSolidCube(1.0);
    glPopMatrix();

    // Perna traseira direita
    glPushMatrix(); 
    glTranslatef(7.0, -5.0, 4.0);    // Posiciona a perna na frente, à direita
    glScalef(0.7, 9.0, 0.7); 
    glutSolidCube(1.0);
    glPopMatrix();

    glEndList();

    
}

// Função para inicializar a cadeira
void initCadeira(void) {
    //glClearColor(0.0, 0.0, 0.0, 0.0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    //normalização das normais
    glEnable(GL_NORMALIZE);
    
    glNewList(CADEIRA, GL_COMPILE);



/*  As pernas da cadeira são representadas por cubos alongados(glutWireCube). 
    Cada perna é desenhada separadamente, posicionada e escalada de acordo com as dimensões necessárias*/
    glPushMatrix();
    glTranslatef(0.0,0.0,0.0);  
    glScalef(0.7, 7.0, 0.7);         
    glutSolidCube(1.0);
    glPopMatrix();



    glPushMatrix();
    glTranslatef(0.0,0.0,4.0);  
    glScalef(0.7, 7.0, 0.7);         
    glutSolidCube(1.0);
    glPopMatrix();

    

    glPushMatrix();
    glTranslatef(4.0,0.0,0.0);  
    glScalef(0.7, 7.0, 0.7);         
    glutSolidCube(1.0);
    glPopMatrix();



    glPushMatrix();
    glTranslatef(4.0,0.0,4.0);  
    glScalef(0.7, 7.0, 0.7);         
    glutSolidCube(1.0);
    glPopMatrix();


    /* Madeiras do Apoio
    São adicionadas peças verticais que conectam as 
    pernas traseiras e dão suporte ao encosto da cadeira.
    também utilizando glutWireCube */
    glPushMatrix();
    glTranslatef(0.0,8.0,0.0);  
    glScalef(0.7, 9.0, 0.7);        
    glutSolidCube(1.0);
    glPopMatrix();


    glPushMatrix();
    glTranslatef(0.0,8.0,4.0);  
    glScalef(0.7, 9.0, 0.7);        
    glutSolidCube(1.0);
    glPopMatrix();


    glPushMatrix();
    glTranslatef(0.0,11.0,2.0);  
    glScalef(0.7,0.8,3.3);        
    glutSolidCube(1.0);
    glPopMatrix();


/*  Acento
    Para simular uma estrutura de madeira em torno do assento, são desenhados cubos finos e 
    largos que contornam as laterais do assento.
    Estes cubos são escalados para que fiquem finos, 
    mas suficientemente largos para envolver o assento  */
    glPushMatrix();
    glTranslatef(2.0,3.7,0.0);  
    glScalef(4.8,0.7, 0.7);         
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(2.0,3.7,4.0);  
    glScalef(4.8,0.7, 0.7);         
    glutSolidCube(1.0);
    glPopMatrix();


    glPushMatrix();
    glTranslatef(0.0,3.7,2.0);  
    glScalef(0.7,0.8,4.7);         
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(4.0,3.7,2.0);  
    glScalef(0.7,0.8,4.7);         
    glutSolidCube(1.0);
    glPopMatrix();

    /* Malha para o assento
    O assento é representado por uma malha de triângulos desenhados dentro das bordas de madeira.
    A malha é criada dividindo a área do assento em várias pequenas seções e desenhando triângulos 
    entre os vértices dessas seções. O loop for cria esses triângulos com glBegin(GL_TRIANGLES) e glEnd().*/
    glPushMatrix();
    glTranslatef(0.39, 3.7, 0.33);  // Ajustar a posição inicial para dentro das bordas de madeira
    glScalef(0.9,2.28,0.92); 
    int numDivisoes = 10;  // Número de divisões na malha
    GLfloat passoX = 3.6 / numDivisoes;  // Largura do assento
    GLfloat passoZ = 3.6 / numDivisoes;  // Profundidade do assento

    for (int i = 0; i < numDivisoes; i++) {
        for (int j = 0; j < numDivisoes; j++) {
            
            glBegin(GL_TRIANGLES);

             // Definindo as normais dos quadrados, pois diferente do solidcube e outros, as mesmas nao sao geradas automaticamentes
            glNormal3f(0.0, 1.0, 0.0);

            glVertex3f(i * passoX, 0.0, j * passoZ);
            glVertex3f((i + 1) * passoX, 0.0, j * passoZ);
            glVertex3f(i * passoX, 0.0, (j + 1) * passoZ);

            glVertex3f(i * passoX, 0.0, (j + 1) * passoZ);
            glVertex3f((i + 1) * passoX, 0.0, j * passoZ);
            glVertex3f((i + 1) * passoX, 0.0, (j + 1) * passoZ);

            glEnd();
        }
    }
    glPopMatrix();

    /* Malha para o encosto
    O encosto da cadeira também é uma malha de triângulos, similar ao assento, mas posicionado verticalmente.
    A malha do encosto é desenhada usando um processo similar ao do assento, 
    mas os triângulos são distribuídos ao longo da altura e profundidade do encosto.*/
    glPushMatrix();
    glTranslatef(0.0, 4.1, 0.32);  // Ajustar a posição inicial para dentro das bordas de madeira
    glScalef(0.7,2.24,0.92); 
    GLfloat passoY = 2.9 / numDivisoes;  // Altura do encosto
    passoZ = 3.6 / numDivisoes;  // Mesma profundidade do assento

    for (int i = 0; i < numDivisoes; i++) {
        for (int j = 0; j < numDivisoes; j++) {
            glBegin(GL_TRIANGLES);

            // Definindo as normais dos quadrados, pois diferente do solidcube e outros, as mesmas nao sao geradas automaticamentes
            glNormal3f(1.0, 0.0,0.0);

            glVertex3f(0.0, i * passoY, j * passoZ);
            glVertex3f(0.0, (i + 1) * passoY, j * passoZ);
            glVertex3f(0.0, i * passoY, (j + 1) * passoZ);

            glVertex3f(0.0, i * passoY, (j + 1) * passoZ);
            glVertex3f(0.0, (i + 1) * passoY, j * passoZ);
            glVertex3f(0.0, (i + 1) * passoY, (j + 1) * passoZ);
            glEnd();
        }
    }
    glPopMatrix();

    glEndList();
}
    /*Inicializa o chão
    configura a renderização para exibir o chão como um wireframe, 
    ou seja, apenas com as linhas das arestas visíveis. 
    O chão é desenhado usando um cubo escalado e posicionado corretamente na cena*/
void initChao(void){
    glClearColor(0.0, 0.0, 0.0, 0.0);
    // Define o modo de renderização do polígono para exibir apenas as linhas (wireframe)
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    //normalização das normais
    glEnable(GL_NORMALIZE);

    glNewList(CHAO, GL_COMPILE);

     // Desenha o chão, representado por um cubo escalado e posicionado corretamente
    glPushMatrix();
    glTranslatef(0.0,-10.0, 0.0);  
    glScalef(40.0, 1.0,40.0);     
    glutSolidCube(1.0);
    glPopMatrix();

    glEndList();

}

void initGarrafa(void) {
    GLUquadric* quad = gluNewQuadric();  // Cria um novo objeto quadrático
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glNewList(GARRAFA, GL_COMPILE);  // Define um número único para a lista de exibição da garrafa

    // GARRAFA FEITA POR 3 CILINDROS
    // Cilindro inferior (base da garrafa)
    glPushMatrix();
    glTranslatef(0.0, 0.5, 0.0);  // Posiciona o cilindro na base
    glRotatef(-90.0, 1.0, 0.0, 0.0);  // Roda o cilindro para que fique na orientação vertical
    gluCylinder(quad, 0.6, 0.6, 5.0, 20, 20);  // Raio inferior, raio superior, altura, segmentos
    glPopMatrix();

    // Cilindro do meio (parte intermediária da garrafa)
    glPushMatrix();
    glTranslatef(0.0, 5.5, 0.0);  // Posiciona o cilindro sobre a base (no eixo Z)
    glRotatef(-90.0, 1.0, 0.0, 0.0);  // Roda o cilindro para que fique na orientação vertical
    gluCylinder(quad, 0.6, 0.2, 0.7, 20, 20);  // Raio inferior igual ao raio superior do cilindro inferior, raio superior menor, altura menor
    glPopMatrix();

    // Cilindro superior (pescoço da garrafa)
    glPushMatrix();
    glTranslatef(0.0, 6.2, 0.0);  // Posiciona o cilindro sobre a parte intermediária (no eixo Z)
    glRotatef(-90.0, 1.0, 0.0, 0.0);  // Roda o cilindro para que fique na orientação vertical
    gluCylinder(quad, 0.2, 0.2, 3.0, 20, 20);  // Raio inferior igual ao raio superior do cilindro do meio, altura
    glPopMatrix();

    //TAMPA USANDO TORUS

    // Desenhar a tampa da garrafa usando glutWireTorus
     glPushMatrix();
    glTranslatef(0.0, 6.2 + 2.9, 0.0);  // Posiciona a tampa no topo do pescoço (no eixo Z)
    glRotatef(-90.0, 1.0, 0.0, 0.0);  // Roda o cilindro para que fique na orientação vertical
    glutWireTorus(0.09, 0.16, 15, 15);  // Raio interno ajustado para 0.1 e raio externo ajustado para 0.2
    glPopMatrix();
    
    glEndList();

    gluDeleteQuadric(quad);  // Libera o objeto quadrático
}


/*  display(void):
    Cada objeto da cena, como a mesa, o chão, a garrafa e as cadeiras, 
    é desenhado em suas posições apropriadas usando listas de exibição. 
    As cadeiras são posicionadas e orientadas de forma específica através 
    de transformações de tradução e rotação. Finalmente, a função troca os 
    buffers para exibir o novo conteúdo renderizado na tela.*/
void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);  // Configura o modo de renderização para preenchimento

    /* foi adicionado os materiais antes da matriz dos objetos serem desenhadas, 
    tirando a necessidade de implementar os materiais dentro da função dos objetos
    onde cada objeto tem seu respectivo material */


    glPushMatrix();
    setMaterialMesa();
    glCallList(MESA);
    glPopMatrix();

    glPushMatrix();
    setMaterialChao();
    glCallList(CHAO);
    glPopMatrix();

    glPushMatrix();
    setMaterialGarrafa();
    glCallList(GARRAFA);
    glPopMatrix();

    glPushMatrix();
    setMaterialCadeira();
    glTranslatef(-9.0, -6.0, -2.0);
    glCallList(CADEIRA);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(9.0, -6.0, 2.0);
    glRotatef(-180.0, 0.0, 1.0, 0.0);
    glCallList(CADEIRA);
    glPopMatrix(); 

    glutSwapBuffers(); 
}


/*
Essa função setView(int mode) define diferentes modos de visualização da cena 3D, 
dependendo do valor de mode passado como argumento. Cada modo corresponde a uma perspectiva da câmera:

Modo 1: (Front view): Para ver de frente (aperte 1 no teclado).
Modo 2: (Top view): Para ver de cima (aperte 2 no teclado).
Modo 3: (Left view): Para ver da esquerda (aperte 3 no teclado).
Modo 4: (Perspective view): Para uma visão em perspectiva (aperte 4 no teclado).
Modo 5: (back view): para ver atras (aperte 4 no teclado).*/


void setView(int mode) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    switch (mode) {
        case 1: // Front view
            glOrtho(-20.0, 20.0, -20.0, 20.0, 1.0, 100.0);
            gluLookAt(0.0, 0.0, 20.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
            glutPostRedisplay();
            break;
        case 2: // Top view
            glOrtho(-20.0, 20.0, -20.0, 20.0, 1.0, 100.0);
            gluLookAt(0.0, 20.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0);
            glutPostRedisplay();
            break;
        case 3: // Left view
            glOrtho(-20.0, 20.0, -20.0, 20.0, 1.0, 100.0);
            gluLookAt(-20.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
            glutPostRedisplay();
            break;
        case 4: // Perspective view
        default:
            gluPerspective(60.0, 1.0, 1.0, 100.0);
            gluLookAt(20.0, 20.0, 20.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
            glutPostRedisplay();
            break;
        case 5: // Back view 
            glOrtho(-20.0, 20.0, -20.0, 20.0, 1.0, 100.0);
            gluLookAt(0.0, 0.0, -20.0,  
                      0.0, 0.0, 0.0,    
                      0.0, 1.0, 0.0);
                glutPostRedisplay();   
            break;
    }

    glMatrixMode(GL_MODELVIEW);
}



/*  Essa função reshape(int w, int h) é chamada sempre que a 
    janela de visualização é redimensionada. Ela ajusta o tamanho 
    do espaço de renderização para coincidir com o novo tamanho da janela*/
void reshape(int w, int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    setView(viewMode);
}

// funçao que alterna entre o flat shading e gouraund
void toggleShadingMode(void) {
    if (useGouraudShading) {
        glShadeModel(GL_FLAT); // Altere para flat shading
    } else {
        glShadeModel(GL_SMOOTH); // Altere para Gouraud shading
    }
    useGouraudShading = !useGouraudShading; // Alterna entre os modos
    glutPostRedisplay(); // Solicita a atualização da tela
}

/*
    Essa função keyboard lida com a entrada de teclas do usuário. 
    Dependendo da tecla pressionada sem o capslock, ela muda a visualização da cena:

    ESC (case 27): Fecha o programa.
    Tecla '1': Muda para a visão frontal.
    Tecla '2': Muda para a visão de cima.
    Tecla '3': Muda para a visão lateral (esquerda).
    Tecla '4': Muda para a visão em perspectiva.
    Tecla '5': Muda para a visão de tras.
    Tecla 'f': Muda entre flat shading e gouraud shading.
    Tecla 'q': ativa apenas a spotlight.
    Tecla 'w': ativa apenas a directional light.
    Tecla 'e': ativa apenas a point light.
    Tecla 'r': ativa todas as luzes.
    Tecla 't': ativa a visao atimosferica( spot e directional light).*/

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27: // ESC key
            exit(0);
            break;
        case '1': // Front view
            viewMode = 1;
            setView(viewMode);
            glutPostRedisplay();
            break;
        case '2': // Top view
            viewMode = 2;
            setView(viewMode);
            glutPostRedisplay();
            break;
        case '3': // Left view
            viewMode = 3;
            setView(viewMode);
            glutPostRedisplay();
            break;
        case '4': // Perspective view
            viewMode = 4;
            setView(viewMode);
            glutPostRedisplay();
            break;
        case '5': // back view
            viewMode = 5;
            setView(viewMode);
            glutPostRedisplay();
            break;
        case 'f': // muda shading
            viewMode = 5;
            toggleShadingMode();
            break;
        case 'q': // Ativa apenas o spotlight (GL_LIGHT0)
            glDisable(GL_LIGHT1); // Desativa point light
            glDisable(GL_LIGHT2); // Desativa directional light
            glEnable(GL_LIGHT0);  // Ativa spotlight
            glutPostRedisplay();
            break;
        case 'w': // Ativa apenas a luz direcional (GL_LIGHT2)
            glDisable(GL_LIGHT0); // Desativa spotlight
            glDisable(GL_LIGHT1); // Desativa point light
            glEnable(GL_LIGHT2);  // Ativa directional light
            glutPostRedisplay();
            break;
        case 'e': // Ativa apenas a point light (GL_LIGHT1)
            glDisable(GL_LIGHT0); // Desativa spotlight
            glDisable(GL_LIGHT2); // Desativa directional light
            glEnable(GL_LIGHT1);  // Ativa point light
            glutPostRedisplay();
            break;
        case 'r': // Ativa todas as luzes
            glEnable(GL_LIGHT0);  // Ativa spotlight
            glEnable(GL_LIGHT1);  // Ativa point light
            glEnable(GL_LIGHT2);  // Ativa directional light
            glutPostRedisplay();
            break;
        case 't': // a spot light e a directional light ficam ativadas juntas sem a point light(cena atimosferica)
            glEnable(GL_LIGHT0);  // Ativa spotlight
            glEnable(GL_LIGHT2);  // Ativa directional light
            glDisable(GL_LIGHT1); // Desativa point light
            glutPostRedisplay();
            break;
    }
}


/*configura e inicializa o ambiente OpenGL para renderizar uma cena em 3D, 
    definindo o modo de exibição, o tamanho da janela e a posição na tela, além 
    de habilitar o teste de profundidade para garantir uma renderização correta. 
    Ela cria uma janela chamada "Mesa" e inicializa os objetos da cena, como a mesa, 
    o chão, a garrafa e as cadeiras. Funções de callback são definidas para lidar com a 
    exibição, redimensionamento da janela e entrada do teclado*/
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(400, 300);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Mesa");

    glEnable(GL_DEPTH_TEST);

    // por padrão todas as luzes sao ativadas
    initPointLight();
    initDirectionalLight();
    spotLuz();

    initMesa();
    initChao();
    initGarrafa();
    initCadeira();
    initCadeira();

     
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();

    return 0;
}
