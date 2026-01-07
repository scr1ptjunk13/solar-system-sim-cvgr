#ifndef CAMERA_H
#define CAMERA_H

#include <GL/glut.h>
#include <cmath>

class Camera {
private:
    float radius;
    float theta;
    float phi;
    
    float target_x, target_y, target_z;
    float position_x, position_y, position_z;
    
    float fov;
    float aspect_ratio;
    float near_plane;
    float far_plane;

public:
    Camera() {
        radius = 500.0f;
        theta = 45.0f;
        phi = 30.0f;
        
        target_x = target_y = target_z = 0.0f;
        
        fov = 60.0f;
        near_plane = 1.0f;
        far_plane = 10000.0f;
        aspect_ratio = 16.0f / 9.0f;
        
        update_position();
    }
    
    void update_position() {
        float phi_rad = phi * M_PI / 180.0f;
        float theta_rad = theta * M_PI / 180.0f;
        
        position_x = target_x + radius * cos(phi_rad) * cos(theta_rad);
        position_y = target_y + radius * sin(phi_rad);
        position_z = target_z + radius * cos(phi_rad) * sin(theta_rad);
    }
    
    void apply() {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(fov, aspect_ratio, near_plane, far_plane);
        
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(position_x, position_y, position_z,
                  target_x, target_y, target_z,
                  0.0f, 1.0f, 0.0f);
    }
    
    void rotate(float d_theta, float d_phi) {
        theta += d_theta;
        phi += d_phi;
        
        if (phi > 89.0f) phi = 89.0f;
        if (phi < -89.0f) phi = -89.0f;
        
        update_position();
    }
    
    void zoom(float delta) {
        radius -= delta * 20.0f;
        if (radius < 50.0f) radius = 50.0f;
        if (radius > 3000.0f) radius = 3000.0f;
        update_position();
    }
    
    void set_target(float x, float y, float z) {
        target_x = x;
        target_y = y;
        target_z = z;
        update_position();
    }
    
    void set_aspect_ratio(float ratio) {
        aspect_ratio = ratio;
    }
    
    void reset() {
        radius = 500.0f;
        theta = 45.0f;
        phi = 30.0f;
        target_x = target_y = target_z = 0.0f;
        update_position();
    }
    
    float get_x() { return position_x; }
    float get_y() { return position_y; }
    float get_z() { return position_z; }
};

#endif
