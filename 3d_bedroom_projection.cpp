#include <GL/glut.h>
int viewMode = 0; 
// 0: Default, 1: Plan View, 2: Front View, 3: Side View, 4: Isometric, 5: Dimetric, 6: Trimetric, 7: 1 titik hilang, 8: 2 titik hilang, 9: 3 titik hilang

// Posisi cahaya dan properti material
GLfloat light0_position[] = {0.0f, 5.0f, 3.0f, 1.0f};  
GLfloat light1_position[] = {-3.0f, 2.0f, -2.0f, 1.0f}; 
GLfloat light2_position[] = {5.0f, 0.5f, 5.0f, 1.0f};  

// Warna dan intensitas cahaya
GLfloat white_light[] = {0.7f, 0.7f, 0.7f, 1.0f};
GLfloat soft_light[] = {0.3f, 0.3f, 0.3f, 1.0f};
GLfloat warm_light[] = {0.6f, 0.5f, 0.4f, 1.0f};
GLfloat ambient_light[] = {0.2f, 0.2f, 0.2f, 1.0f};

// Material properti
GLfloat no_mat[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat no_shininess[] = {0.0f};
GLfloat low_shininess[] = {5.0f};
GLfloat mid_shininess[] = {25.0f};
GLfloat high_shininess[] = {100.0f};

void setMaterial(float r, float g, float b, float shininess) {
    GLfloat mat_ambient[] = {r * 0.3f, g * 0.3f, b * 0.3f, 1.0f};
    GLfloat mat_diffuse[] = {r, g, b, 1.0f};
    GLfloat mat_specular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    GLfloat shine[] = {shininess};
    
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shine);
}
void drawCube(float sx, float sy, float sz) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}
void drawKarpet() {
    glPushMatrix();
    glTranslatef(-0.1f, 0.01f, 0.0f);  
    
    // Material untuk karpet oval
    setMaterial(0.7f, 0.5f, 0.3f, 5.0f); 
    
    glScalef(2.0f, 0.05f, 1.8f);      
    glutSolidSphere(1.0f, 50, 50);     
    glPopMatrix();
}

void drawLaci() {
    glPushMatrix();
    glTranslatef(-1.2f, 0.6f, -2.0f);  
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f); 
    
    // Material untuk badan laci
    setMaterial(0.5f, 0.35f, 0.2f, 10.0f);

    // Badan Laci
    drawCube(1.0f, 1.2f, 0.8f);

    // Gambar 3 laci
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(0.0f, -0.4f + i * 0.4f, 0.41f); 
        
        // Material untuk permukaan laci
        setMaterial(0.7f, 0.6f, 0.5f, 15.0f);
        
        drawCube(0.9f, 0.35f, 0.05f); 
        glPopMatrix();

        // Gagang laci
        glPushMatrix();
        glTranslatef(0.0f, -0.4f + i * 0.4f, 0.46f);
        
        // Material untuk gagang (lebih mengkilap)
        setMaterial(0.2f, 0.2f, 0.2f, 40.0f);
        
        glutSolidSphere(0.03f, 20, 20);
        glPopMatrix();
    }
    glPopMatrix();
}
void drawLampu() {
    glPushMatrix();
    glTranslatef(-2.8f, 0.0f, -1.0f);  

    // Tiang Lampu
    glPushMatrix();
    setMaterial(0.15f, 0.15f, 0.15f, 30.0f);
    glTranslatef(1.7f, 1.0f, 2.4f);  
    glScalef(0.05f, 2.0f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Tutup lampu
    glPushMatrix();
    glTranslatef(1.7f, 2.2f, 2.4f);
    setMaterial(0.3f, 0.3f, 0.3f, 25.0f);
    glutSolidSphere(0.05f, 10, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.7f, 2.0f, 2.4f);
    
    // Material dengan emissive untuk efek cahaya
    setMaterial(1.0f, 0.95f, 0.6f, 50.0f);
    GLfloat lamp_emission[] = {0.5f, 0.45f, 0.3f, 1.0f};
    glMaterialfv(GL_FRONT, GL_EMISSION, lamp_emission);
    
    glutSolidSphere(0.2f, 20, 20);
    
    // Reset emission
    GLfloat no_emission[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_EMISSION, no_emission);
    
    glPopMatrix();
    glPopMatrix();  
}

void drawBed() {
    glPushMatrix();
    // Karpet
    drawKarpet();
    
    // Kasur
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);  
    setMaterial(0.92f, 0.89f, 0.85f, 5.0f); // Kasur tidak terlalu mengkilap
    drawCube(2.5f, 0.5f, 2.5f);     
    glPopMatrix();
    
    // Selimut
    glPushMatrix();
    glTranslatef(0.5f, 0.72f, 0.0f); 
    setMaterial(0.800f, 0.169f, 0.322f, 2.0f);
    drawCube(1.2f, 0.08f, 2.5f);     
    
    glPushMatrix();
    glTranslatef(-0.01f, -0.2f, 0.7f);  
    setMaterial(0.800f, 0.169f, 0.322f, 2.0f);
    drawCube(1.2f, 0.5f, 1.3f);       
    glPopMatrix();
    
    // Lipatan selimut di bagian atas
    glPushMatrix();
    glTranslatef(-0.2f, 0.04f, 0.07f); 
    setMaterial(0.686f, 0.090f, 0.251f, 2.0f);
    drawCube(0.8f, 0.2f, 2.5f);     
    glPopMatrix();
    glPopMatrix();
        
    // Bantal
    glPushMatrix();
    glTranslatef(-1.0f, 0.7f, -0.6f);  // posisi di atas kasur
    setMaterial(0.824f, 0.624f, 0.502f, 3.0f);
    glRotatef(50.0f, 0.0f, 0.0f, 1.0f);
    drawCube(0.3f, 0.5f, 0.8f);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(-1.0f, 0.7f, 0.6f);  // posisi di atas kasur
    setMaterial(0.824f, 0.624f, 0.502f, 3.0f);
    glRotatef(50.0f, 0.0f, 0.0f, 1.0f);
    drawCube(0.3f, 0.5f, 0.8f);
    glPopMatrix();
    
    // Sandaran Kepala
    glPushMatrix();
    glTranslatef(-1.2f, 0.9f, 0.0f);  
    setMaterial(0.376f, 0.274f, 0.322f, 10.0f);
    drawCube(0.2f, 1.0f, 2.4f);    
    glPopMatrix();
    
    // Kaki Kasur
    float kakiY = 0.2f;
    float kakiH = 0.4f;
    setMaterial(0.376f, 0.274f, 0.322f, 15.0f);   
    
    // Kaki Belakang Kiri
    glPushMatrix();
    glTranslatef(-1.2f, kakiY, -1.1f);
    drawCube(0.1f, kakiH, 0.1f);
    glPopMatrix();
    
    // Kaki Belakang Kanan
    glPushMatrix();
    glTranslatef(-1.2f, kakiY, 1.1f);
    drawCube(0.1f, kakiH, 0.1f);
    glPopMatrix();
    
    // Kaki Depan Kiri
    glPushMatrix();
    glTranslatef(1.1f, kakiY, -1.1f);
    drawCube(0.1f, kakiH, 0.1f);
    glPopMatrix();
    
    // Kaki Depan Kanan
    glPushMatrix();
    glTranslatef(1.1f, kakiY, 1.1f);
    drawCube(0.1f, kakiH, 0.1f);
    glPopMatrix();
    glPopMatrix();
}

// Proyeksi Orthographic
void setOrthographicProjection(int w, int h) {
    float viewSize = 3.5f;
    float aspectRatio = (float)w / (float)h;
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    if (w <= h) {
        glOrtho(-viewSize, viewSize, 
                -viewSize / aspectRatio, viewSize / aspectRatio, 
                -20.0, 20.0);
    } else {
        glOrtho(-viewSize * aspectRatio, viewSize * aspectRatio, 
                -viewSize, viewSize, 
                -20.0, 20.0);
    }
    glMatrixMode(GL_MODELVIEW);
}
// Proyeksi Perspektif
void setPerspectiveProjection(int w, int h) {
    float aspectRatio = (float)w / (float)h;
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspectRatio, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    // Set projection 
    if (viewMode == 0 || viewMode >= 7) { 
        setPerspectiveProjection(w, h);
        
        if (viewMode == 0) { // Standard 
            gluLookAt(4.0, 3.0, 6.0, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);
    		}
        else if (viewMode == 7) { // 1 titik hilang
            // Menghadap langsung ke arah tempat tidur dengan satu titik hilang
            gluLookAt(0.0, 1.5, 8.0,  
                     0.0, 0.5, 0.0,   
                     0.0, 1.0, 0.0);  
        }
        else if (viewMode == 8) { // 2 titik hilang
            // Melihat dari sudut dengan dua titik hilang
            gluLookAt(5.0, 2.0, 5.0, 
                     0.0, 0.0, 0.0,
                     0.0, 1.0, 0.0);  
        }
        else if (viewMode == 9) { // 3 titik hilang
            // Posisi terletak rendah dan di sudut sehingga terlihat tiga titik hilang
            gluLookAt(8.0, 12.0, 6.0,   
                     0.0, 0.0, 0.0,    
                     0.2, 0.9, 0.1);   
        }
    } 
    else { // Orthographic 
        setOrthographicProjection(w, h);
        
        if (viewMode == 1) // Plan View
            gluLookAt(0.0, 10.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0);
        else if (viewMode == 2) // Front View
            gluLookAt(0.0, 0.5, 10.0, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);
        else if (viewMode == 3) // Side View
            gluLookAt(10.0, 0.5, 0.0, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);
        else if (viewMode == 4) // Isometric 
            gluLookAt(5.77, 5.77, 5.77, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);
        else if (viewMode == 5) // Dimetric 
            gluLookAt(2.0, 1.5, 2.0, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);
        else if (viewMode == 6) // Trimetric 
            gluLookAt(6.0, 4.0, 2.0, 0.0, 0.5, 0.0, 0.0, 1.0, 0.0);
    }
    // Atur posisi lampu sebelum menggambar objek
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);
    glLightfv(GL_LIGHT1, GL_POSITION, light1_position);
    glLightfv(GL_LIGHT2, GL_POSITION, light2_position);

    drawBed();
    drawLaci();
    drawLampu();

    glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glColor3f(0.0f, 0.0f, 0.0f);
    glRasterPos2i(10, 10);
    
    char* viewText;
    switch(viewMode) {
        case 0: viewText = "Default"; break;
        case 1: viewText = "Orthographic - Plan View"; break;
        case 2: viewText = "Orthographic - Front View"; break;
        case 3: viewText = "Orthographic - Side View"; break;
        case 4: viewText = "Orthographic - Isometric"; break;
        case 5: viewText = "Orthographic - Dimetric"; break;
        case 6: viewText = "Orthographic - Trimetric"; break;
        case 7: viewText = "Perspective - 1 Titik Hilang"; break;
        case 8: viewText = "Perspective - 2 Titik Hilang"; break;
        case 9: viewText = "Perspective - 3 Titik Hilang"; break;
    }
    for (char* c = viewText; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    
    glEnable(GL_LIGHTING);
    glutSwapBuffers();
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.8f, 0.9f, 1.0f, 1.0f);
    
    // Aktifkan pencahayaan
    glEnable(GL_LIGHTING);
    
    // Setup Light 0 (cahaya utama, dari atas)
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white_light);
    glLightfv(GL_LIGHT0, GL_SPECULAR, white_light);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient_light);
    
    // Setup Light 1 (cahaya dari samping, lebih lembut)
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_POSITION, light1_position);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, soft_light);
    glLightfv(GL_LIGHT1, GL_SPECULAR, soft_light);
    glLightfv(GL_LIGHT1, GL_AMBIENT, no_mat);
    
    // Setup Light 2 (cahaya hangat dari sudut lain)
    glEnable(GL_LIGHT2);
    glLightfv(GL_LIGHT2, GL_POSITION, light2_position);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, warm_light);
    glLightfv(GL_LIGHT2, GL_SPECULAR, soft_light);
    glLightfv(GL_LIGHT2, GL_AMBIENT, no_mat);
    
    // Aktifkan normalisasi normal vector (penting untuk lighting)
    glEnable(GL_NORMALIZE);
    
    // Smooth shading
    glShadeModel(GL_SMOOTH);
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    
    if (viewMode == 0 || viewMode >= 7) {
        setPerspectiveProjection(w, h);
    } else {
        setOrthographicProjection(w, h);
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case '0': viewMode = 0; break; // Perspective (default)
        case '1': viewMode = 1; break; // Plan View
        case '2': viewMode = 2; break; // Front View
        case '3': viewMode = 3; break; // Side View
        case '4': viewMode = 4; break; // Isometric
        case '5': viewMode = 5; break; // Dimetric
        case '6': viewMode = 6; break; // Trimetric
        case '7': viewMode = 7; break; // 1 Titik Hilang
        case '8': viewMode = 8; break; // 2 Titik Hilang
        case '9': viewMode = 9; break; // 3 Titik Hilang
    }
    
    // Resize to update projection
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    reshape(w, h);
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Tempat Tidur 3D");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}

