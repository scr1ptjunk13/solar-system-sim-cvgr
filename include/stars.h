#ifndef STARS_H
#define STARS_H

#include <GL/glut.h>
#include <vector>
#include <cstdlib>

struct Star {
    float x, y, z;
    float brightness;
};

class StarField {
private:
    std::vector<Star> stars;
    int count;
    float field_size;
    GLuint display_list;

public:
    StarField(int star_count = 5000, float size = 8000.0f)
        : count(star_count), field_size(size), display_list(0) {
        generate();
        create_display_list();
    }
    
    void generate() {
        stars.clear();
        stars.reserve(count);
        
        for (int i = 0; i < count; i++) {
            Star star;
            star.x = (((float)rand() / RAND_MAX) - 0.5f) * field_size;
            star.y = (((float)rand() / RAND_MAX) - 0.5f) * field_size;
            star.z = (((float)rand() / RAND_MAX) - 0.5f) * field_size;
            star.brightness = 0.5f + ((float)rand() / RAND_MAX) * 0.5f;
            stars.push_back(star);
        }
    }
    
    void create_display_list() {
        display_list = glGenLists(1);
        glNewList(display_list, GL_COMPILE);
        
        glDisable(GL_LIGHTING);
        glPointSize(1.5f);
        
        glBegin(GL_POINTS);
        for (const auto& star : stars) {
            glColor3f(star.brightness, star.brightness, star.brightness * 0.95f);
            glVertex3f(star.x, star.y, star.z);
        }
        glEnd();
        
        glEnable(GL_LIGHTING);
        glEndList();
    }
    
    void render() {
        glDepthMask(GL_FALSE);
        glCallList(display_list);
        glDepthMask(GL_TRUE);
    }
};

#endif
