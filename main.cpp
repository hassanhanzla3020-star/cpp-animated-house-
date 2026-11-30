
#define GL_SILENCE_DEPRECATION
#include <iostream>
#include <math.h>
#include <GLUT/glut.h>

//------>  task 2

// ---------- حالة التحويلات ----------
GLfloat px = 0, py = 0;      // Translation
GLfloat angle = 0;           // Rotation
GLfloat scaleF = 1.0f;       // Scaling (Zoom)
bool reflectX = false;       // Reflection

// مركز البيت (البيت من x:100..400 و y:0..400)
const GLfloat CX = 250, CY = 200;

void mydisplay_310()
{
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();                       // مهم جداً: نبدأ من الصفر كل مرة

    glTranslatef(px, py, 0);                // 3) نقل
    glTranslatef(CX, CY, 0);                // 2) نرجع المركز مكانه
    glRotatef(angle, 0, 0, 1);              //    دوران حوالين المركز
    glScalef(scaleF, reflectX ? -scaleF : scaleF, 1);  // 1) تكبير + انعكاس على محور X
    glTranslatef(-CX, -CY, 0);              //    ننقل المركز للأصل

    // جسم البيت (أزرق)
    glColor3f(0.15f, 0.62f, 1.0f);
    glBegin(GL_POLYGON);
        glVertex2f(100, 0);
        glVertex2f(100, 250);
        glVertex2f(400, 250);
        glVertex2f(400, 0);
    glEnd();

    // السقف
    glBegin(GL_POLYGON);
        glColor3f(0.95f, 0.15f, 0.1f);  glVertex2f(100, 250);
        glColor3f(1.0f, 0.35f, 0.0f);   glVertex2f(250, 400);
        glColor3f(0.95f, 0.15f, 0.1f);  glVertex2f(400, 250);
    glEnd();

    // الباب
    glColor3f(0.42f, 0.20f, 0.05f);
    glBegin(GL_POLYGON);
        glVertex2f(200, 0);
        glVertex2f(200, 100);
        glVertex2f(300, 100);
        glVertex2f(300, 0);
    glEnd();

    // الشباك الأيسر
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2f(150, 150);
        glVertex2f(150, 200);
        glVertex2f(200, 200);
        glVertex2f(200, 150);
    glEnd();

    // الشباك الأيمن
    glBegin(GL_POLYGON);
        glVertex2f(300, 150);
        glVertex2f(300, 200);
        glVertex2f(350, 200);
        glVertex2f(350, 150);
    glEnd();

    glutSwapBuffers();
}

void onkeypress(unsigned char key, int, int)
{
    switch (key)
    {
        case 'w': case 'W': py += 5; break;     // فوق
        case 's': case 'S': py -= 5; break;     // تحت
        case 'a': case 'A': px -= 5; break;     // شمال
        case 'd': case 'D': px += 5; break;     // يمين

        case 'r': case 'R': angle += 5; break;  // لف عكس عقارب الساعة
        case 'l': case 'L': angle -= 5; break;  // لف مع عقارب الساعة

        case '+': case '=': scaleF *= 1.1f; break;   // Zoom In
        case '-': case '_': scaleF /= 1.1f; break;   // Zoom Out

        case 'x': case 'X': reflectX = !reflectX; break;  // انعكاس

        case 27: exit(0);
    }
    glutPostRedisplay();
}

// اختياري: الأسهم تحرك البيت كمان
void onspecialkeypress(int key, int, int)
{
    switch (key)
    {
        case GLUT_KEY_LEFT:  px -= 5; break;
        case GLUT_KEY_RIGHT: px += 5; break;
        case GLUT_KEY_UP:    py += 5; break;
        case GLUT_KEY_DOWN:  py -= 5; break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("project");

    // الـ Projection لازم في وضعه الصحيح
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(mydisplay_310);
    glutKeyboardFunc(onkeypress);
    glutSpecialFunc(onspecialkeypress);

    glutMainLoop();
    return 0;
}
