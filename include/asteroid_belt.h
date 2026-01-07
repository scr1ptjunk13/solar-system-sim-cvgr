#ifndef ASTEROID_BELT_H
#define ASTEROID_BELT_H

#include <GL/glut.h>
#include <vector>
#include <cstdlib>
#include <cmath>

struct Asteroid {
    float orbital_radius;
    float orbital_angle;
    float orbital_speed;
    float y_offset;
    float size;
    float gray;
};

class AsteroidBelt {
private:
    std::vector<Asteroid> asteroids;
    float inner_radius;
    float outer_radius;
    int count;

public:
    AsteroidBelt(float inner_r, float outer_r, int particle_count)
        : inner_radius(inner_r), outer_radius(outer_r), count(particle_count) {
        generate();
    }
    
    void generate() {
        asteroids.clear();
        asteroids.reserve(count);
        
        for (int i = 0; i < count; i++) {
            Asteroid ast;
            
            float t = (float)rand() / RAND_MAX;
            ast.orbital_radius = inner_radius + t * (outer_radius - inner_radius);
            ast.orbital_angle = ((float)rand() / RAND_MAX) * 360.0f;
            ast.orbital_speed = 5.0f + ((float)rand() / RAND_MAX) * 10.0f;
            ast.y_offset = (((float)rand() / RAND_MAX) - 0.5f) * 8.0f;
            ast.size = 0.5f + ((float)rand() / RAND_MAX) * 1.0f;
            ast.gray = 0.4f + ((float)rand() / RAND_MAX) * 0.3f;
            
            asteroids.push_back(ast);
        }
    }
    
    void update(float dt) {
        for (auto& ast : asteroids) {
            float angular_speed = ast.orbital_speed / ast.orbital_radius;
            ast.orbital_angle += angular_speed * dt;
            if (ast.orbital_angle > 360.0f) ast.orbital_angle -= 360.0f;
        }
    }
    
    void render() {
        glDisable(GL_LIGHTING);
        glPointSize(2.0f);
        
        glBegin(GL_POINTS);
        for (const auto& ast : asteroids) {
            float rad = ast.orbital_angle * M_PI / 180.0f;
            float x = ast.orbital_radius * cos(rad);
            float z = ast.orbital_radius * sin(rad);
            
            glColor3f(ast.gray, ast.gray, ast.gray * 0.9f);
            glVertex3f(x, ast.y_offset, z);
        }
        glEnd();
        
        glEnable(GL_LIGHTING);
    }
};

#endif
