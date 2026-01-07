#ifndef CELESTIAL_BODY_H
#define CELESTIAL_BODY_H

#include <GL/glut.h>
#include <string>
#include <cmath>
#include <vector>

struct Color {
    float r, g, b;
    Color(float r = 1.0f, float g = 1.0f, float b = 1.0f) : r(r), g(g), b(b) {}
};

class CelestialBody {
protected:
    std::string name;
    float radius;
    float position_x, position_y, position_z;
    Color color;
    float rotation_angle;
    float rotation_speed;
    int slices, stacks;

public:
    CelestialBody(const std::string& n, float r, Color c)
        : name(n), radius(r), position_x(0), position_y(0), position_z(0),
          color(c), rotation_angle(0.0f), rotation_speed(1.0f), slices(32), stacks(32) {}
    
    virtual ~CelestialBody() {}
    
    virtual void update(float dt) {
        rotation_angle += rotation_speed * dt;
        if (rotation_angle > 360.0f) rotation_angle -= 360.0f;
    }
    
    virtual void render() {
        glPushMatrix();
        
        glTranslatef(position_x, position_y, position_z);
        glRotatef(rotation_angle, 0.0f, 1.0f, 0.0f);
        
        glColor3f(color.r, color.g, color.b);
        glutSolidSphere(radius, slices, stacks);
        
        glPopMatrix();
    }
    
    void set_position(float x, float y, float z) {
        position_x = x; position_y = y; position_z = z;
    }
    
    float get_x() const { return position_x; }
    float get_y() const { return position_y; }
    float get_z() const { return position_z; }
    float get_radius() const { return radius; }
    const std::string& get_name() const { return name; }
};

class Sun : public CelestialBody {
private:
    float glow_size;

public:
    Sun() : CelestialBody("Sun", 40.0f, Color(1.0f, 0.9f, 0.2f)), glow_size(1.3f) {
        rotation_speed = 0.5f;
        slices = 48;
        stacks = 48;
    }
    
    void render() override {
        glPushMatrix();
        glTranslatef(position_x, position_y, position_z);
        
        glDisable(GL_LIGHTING);
        
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glColor4f(1.0f, 0.7f, 0.0f, 0.15f);
        glutSolidSphere(radius * glow_size, slices, stacks);
        glColor4f(1.0f, 0.8f, 0.2f, 0.2f);
        glutSolidSphere(radius * 1.15f, slices, stacks);
        glDisable(GL_BLEND);
        
        glRotatef(rotation_angle, 0.0f, 1.0f, 0.0f);
        glColor3f(color.r, color.g, color.b);
        glutSolidSphere(radius, slices, stacks);
        
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }
};

class Planet : public CelestialBody {
private:
    float orbital_radius;
    float orbital_period;
    float orbital_angle;
    float orbit_center_x, orbit_center_y, orbit_center_z;
    bool show_orbit;
    bool has_ring;
    float ring_inner, ring_outer;
    
    std::vector<Planet*> moons;

public:
    Planet(const std::string& n, float r, Color c, float orb_radius, float orb_period)
        : CelestialBody(n, r, c), orbital_radius(orb_radius), orbital_period(orb_period),
          orbital_angle(0.0f), orbit_center_x(0), orbit_center_y(0), orbit_center_z(0),
          show_orbit(true), has_ring(false), ring_inner(0), ring_outer(0) {
        
        orbital_angle = (rand() % 360);
        rotation_speed = 10.0f;
    }
    
    void update(float dt) override {
        float angular_speed = 360.0f / orbital_period;
        orbital_angle += angular_speed * dt;
        if (orbital_angle > 360.0f) orbital_angle -= 360.0f;
        
        float rad = orbital_angle * M_PI / 180.0f;
        position_x = orbit_center_x + orbital_radius * cos(rad);
        position_z = orbit_center_z + orbital_radius * sin(rad);
        position_y = orbit_center_y;
        
        CelestialBody::update(dt);
        
        for (auto* moon : moons) {
            moon->set_orbit_center(position_x, position_y, position_z);
            moon->update(dt);
        }
    }
    
    void render() override {
        if (show_orbit) {
            render_orbit();
        }
        
        glPushMatrix();
        glTranslatef(position_x, position_y, position_z);
        glRotatef(rotation_angle, 0.0f, 1.0f, 0.0f);
        
        GLfloat mat_ambient[] = { color.r * 0.3f, color.g * 0.3f, color.b * 0.3f, 1.0f };
        GLfloat mat_diffuse[] = { color.r, color.g, color.b, 1.0f };
        GLfloat mat_specular[] = { 0.3f, 0.3f, 0.3f, 1.0f };
        GLfloat mat_shininess[] = { 20.0f };
        
        glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
        glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
        
        glColor3f(color.r, color.g, color.b);
        glutSolidSphere(radius, slices, stacks);
        
        if (has_ring) {
            render_ring();
        }
        
        glPopMatrix();
        
        for (auto* moon : moons) {
            moon->render();
        }
    }
    
    void render_orbit() {
        glDisable(GL_LIGHTING);
        glColor3f(0.3f, 0.3f, 0.4f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 100; i++) {
            float angle = 2.0f * M_PI * i / 100;
            float x = orbit_center_x + orbital_radius * cos(angle);
            float z = orbit_center_z + orbital_radius * sin(angle);
            glVertex3f(x, orbit_center_y, z);
        }
        glEnd();
        glEnable(GL_LIGHTING);
    }
    
    void render_ring() {
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        
        glRotatef(15.0f, 1.0f, 0.0f, 0.0f);
        
        glColor4f(0.8f, 0.7f, 0.5f, 0.6f);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 60; i++) {
            float angle = 2.0f * M_PI * i / 60;
            float x_in = ring_inner * cos(angle);
            float z_in = ring_inner * sin(angle);
            float x_out = ring_outer * cos(angle);
            float z_out = ring_outer * sin(angle);
            glVertex3f(x_in, 0.0f, z_in);
            glVertex3f(x_out, 0.0f, z_out);
        }
        glEnd();
        
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }
    
    void set_orbit_center(float x, float y, float z) {
        orbit_center_x = x; orbit_center_y = y; orbit_center_z = z;
    }
    
    void add_moon(Planet* moon) {
        moons.push_back(moon);
    }
    
    void set_ring(float inner, float outer) {
        has_ring = true;
        ring_inner = inner;
        ring_outer = outer;
    }
    
    void toggle_orbit() { show_orbit = !show_orbit; }
    bool is_orbit_visible() const { return show_orbit; }
};

#endif
