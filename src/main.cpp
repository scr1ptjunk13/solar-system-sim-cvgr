#include <GL/glut.h>
#include <cstdio>
#include <cmath>
#include <cstring>

#include "../include/camera.h"
#include "../include/solar_system.h"

Camera camera;
SolarSystem* solar_system = nullptr;

float simulation_speed = 1.0f;
bool paused = false;
bool show_help = true;
bool stereoscopic_mode = false;

int window_width = 1280;
int window_height = 720;

int last_mouse_x = 0;
int last_mouse_y = 0;
bool mouse_left_down = false;
bool mouse_right_down = false;

float last_time = 0.0f;

void init_opengl() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    
    glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
    
    GLfloat light_position[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat light_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat light_diffuse[] = { 1.0f, 0.95f, 0.8f, 1.0f };
    GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    
    glShadeModel(GL_SMOOTH);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
}

void render_text(float x, float y, const char* text, void* font = GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(font, *text);
        text++;
    }
}

void render_hud() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, window_width, 0, window_height);
    
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    
    char buffer[128];
    
    sprintf(buffer, "Speed: %.1fx %s", simulation_speed, paused ? "[PAUSED]" : "");
    render_text(10, window_height - 20, buffer);
    
    int sel = solar_system->get_selected_index();
    if (sel >= 0) {
        sprintf(buffer, "Selected: %s", solar_system->get_planet_name(sel));
        render_text(10, window_height - 40, buffer);
    }
    
    if (stereoscopic_mode) {
        render_text(10, window_height - 60, "VR Mode: ON (Stereoscopic)");
    }
    
    if (show_help) {
        glColor3f(0.8f, 0.8f, 0.0f);
        render_text(10, 180, "=== CONTROLS ===", GLUT_BITMAP_HELVETICA_18);
        glColor3f(0.9f, 0.9f, 0.9f);
        render_text(10, 160, "Mouse Drag: Rotate camera");
        render_text(10, 145, "Scroll/+/-: Zoom in/out");
        render_text(10, 130, "1-8: Select planet");
        render_text(10, 115, "0: Deselect / View Sun");
        render_text(10, 100, "F: Follow selected planet");
        render_text(10, 85, "O: Toggle orbit paths");
        render_text(10, 70, "SPACE: Pause/Resume");
        render_text(10, 55, "[ / ]: Slow down / Speed up");
        render_text(10, 40, "V: Toggle VR stereoscopic mode");
        render_text(10, 25, "R: Reset camera");
        render_text(10, 10, "H: Toggle help | ESC: Exit");
    } else {
        glColor3f(0.6f, 0.6f, 0.6f);
        render_text(10, 10, "Press H for help");
    }
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void render_scene() {
    camera.apply();
    
    GLfloat light_position[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    
    solar_system->render();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    if (stereoscopic_mode) {
        float eye_sep = 5.0f;
        
        glViewport(0, 0, window_width / 2, window_height);
        glPushMatrix();
        glTranslatef(eye_sep / 2, 0, 0);
        render_scene();
        glPopMatrix();
        
        glViewport(window_width / 2, 0, window_width / 2, window_height);
        glPushMatrix();
        glTranslatef(-eye_sep / 2, 0, 0);
        render_scene();
        glPopMatrix();
        
        glViewport(0, 0, window_width, window_height);
    } else {
        render_scene();
    }
    
    render_hud();
    
    glutSwapBuffers();
}

void update(int value) {
    float current_time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    float dt = current_time - last_time;
    last_time = current_time;
    
    if (!paused) {
        solar_system->update(dt * simulation_speed * 50.0f);
    }
    
    int sel = solar_system->get_selected_index();
    if (sel >= 0) {
        Planet* p = solar_system->get_planet(sel);
        if (p) {
            camera.set_target(p->get_x(), p->get_y(), p->get_z());
        }
    }
    
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void reshape(int w, int h) {
    window_width = w;
    window_height = h;
    
    if (h == 0) h = 1;
    
    glViewport(0, 0, w, h);
    camera.set_aspect_ratio((float)w / (float)h);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27:
            exit(0);
            break;
        case ' ':
            paused = !paused;
            break;
        case 'h':
        case 'H':
            show_help = !show_help;
            break;
        case 'o':
        case 'O':
            solar_system->toggle_orbits();
            break;
        case 'v':
        case 'V':
            stereoscopic_mode = !stereoscopic_mode;
            break;
        case 'r':
        case 'R':
            camera.reset();
            solar_system->select_planet(-1);
            break;
        case 'f':
        case 'F':
            break;
        case '[':
            simulation_speed /= 2.0f;
            if (simulation_speed < 0.125f) simulation_speed = 0.125f;
            break;
        case ']':
            simulation_speed *= 2.0f;
            if (simulation_speed > 64.0f) simulation_speed = 64.0f;
            break;
        case '+':
        case '=':
            camera.zoom(1.0f);
            break;
        case '-':
        case '_':
            camera.zoom(-1.0f);
            break;
        case '0':
            solar_system->select_planet(-1);
            camera.set_target(0, 0, 0);
            break;
        case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8':
            solar_system->select_planet(key - '1');
            break;
    }
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        mouse_left_down = (state == GLUT_DOWN);
    }
    if (button == GLUT_RIGHT_BUTTON) {
        mouse_right_down = (state == GLUT_DOWN);
    }
    
    if (button == 3) {
        camera.zoom(1.0f);
    } else if (button == 4) {
        camera.zoom(-1.0f);
    }
    
    last_mouse_x = x;
    last_mouse_y = y;
}

void motion(int x, int y) {
    int dx = x - last_mouse_x;
    int dy = y - last_mouse_y;
    
    if (mouse_left_down) {
        camera.rotate(dx * 0.5f, -dy * 0.5f);
    }
    
    last_mouse_x = x;
    last_mouse_y = y;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(window_width, window_height);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Interactive 3D Solar System Simulator - CGVR Lab Project");
    
    init_opengl();
    
    solar_system = new SolarSystem();
    
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutTimerFunc(0, update, 0);
    
    printf("\n");
    printf("============================================================\n");
    printf("    INTERACTIVE 3D SOLAR SYSTEM SIMULATOR\n");
    printf("    CGVR Lab Project - CS3731A\n");
    printf("============================================================\n");
    printf("\n");
    printf("Controls:\n");
    printf("  Mouse Drag     - Rotate camera\n");
    printf("  Scroll/+/-     - Zoom in/out\n");
    printf("  1-8            - Select planet\n");
    printf("  0              - View Sun (deselect)\n");
    printf("  O              - Toggle orbit paths\n");
    printf("  SPACE          - Pause/Resume\n");
    printf("  [ / ]          - Adjust simulation speed\n");
    printf("  V              - Toggle VR stereoscopic mode\n");
    printf("  R              - Reset camera\n");
    printf("  H              - Toggle help overlay\n");
    printf("  ESC            - Exit\n");
    printf("\n");
    printf("Starting simulation...\n");
    printf("\n");
    
    last_time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    
    glutMainLoop();
    
    delete solar_system;
    
    return 0;
}
