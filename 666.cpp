// g++ 666.cpp -o 666 -lSOIL -lGL -lGLU -lglut

#include <GL/glut.h>
#include <SOIL/SOIL.h>
#include <cmath>

float angle = 0.0f;
GLuint catTexture;

// Função para carregar textura
GLuint loadTexture(const char* filename) {
    GLuint texID = SOIL_load_OGL_texture(
        filename,
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_INVERT_Y
    );

    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return texID;
}

void drawPentagram(float radius) {
    glColor3f(1.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 5; i++) {
        float theta = 2.0f * M_PI * (i * 2 % 5) / 5.0f;
        float x = radius * cosf(theta);
        float y = radius * sinf(theta);
        glVertex3f(x, 0.0f, y);
    }
    glEnd();
}

// Desenha o gato como textura em um quad
void drawCatImage() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, catTexture);

    float width  = 0.3f; // metade da largura (ajuste conforme imagem)
    float height = 0.5f; // altura aproximada do gato anterior

    glColor3f(1.0f, 1.0f, 1.0f); // mantém cor da textura
    glBegin(GL_QUADS);
        // frente voltada para a câmera (plano Y)
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-width, 0.0f, 0.0f);   // canto inferior esquerdo
        glTexCoord2f(1.0f, 0.0f); glVertex3f( width, 0.0f, 0.0f);   // canto inferior direito
        glTexCoord2f(1.0f, 1.0f); glVertex3f( width, height, 0.0f); // canto superior direito
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-width, height, 0.0f); // canto superior esquerdo
    glEnd();

    glDisable(GL_TEXTURE_2D);
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0.0, 1.0, 3.0,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);

    glRotatef(angle, 0.0f, 1.0f, 0.0f);

    drawPentagram(1.0f);
    drawCatImage();

    glutSwapBuffers();
}

void update(int value) {
    angle += 1.0f;
    if (angle > 360) angle -= 360;
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 0.1f, 100.0f);

    glMatrixMode(GL_MODELVIEW);
}

void initOpenGL() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);

    // Carregar textura do gato
    catTexture = loadTexture("images/cat.png");
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gato Preto no Pentagrama (com PNG)");

    initOpenGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}
