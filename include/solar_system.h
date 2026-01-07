#ifndef SOLAR_SYSTEM_H
#define SOLAR_SYSTEM_H

#include "celestial_body.h"
#include "asteroid_belt.h"
#include "stars.h"
#include <vector>

class SolarSystem {
private:
    Sun* sun;
    std::vector<Planet*> planets;
    AsteroidBelt* asteroid_belt;
    StarField* star_field;
    int selected_planet_index;

public:
    SolarSystem() : sun(nullptr), asteroid_belt(nullptr), star_field(nullptr), 
                    selected_planet_index(-1) {
        create();
    }
    
    ~SolarSystem() {
        delete sun;
        for (auto* p : planets) delete p;
        delete asteroid_belt;
        delete star_field;
    }
    
    void create() {
        sun = new Sun();
        
        planets.push_back(new Planet("Mercury", 2.0f, Color(0.7f, 0.7f, 0.7f), 60, 88));
        planets.push_back(new Planet("Venus", 4.5f, Color(0.9f, 0.7f, 0.4f), 90, 225));
        
        Planet* earth = new Planet("Earth", 5.0f, Color(0.2f, 0.5f, 0.9f), 130, 365);
        Planet* moon = new Planet("Moon", 1.5f, Color(0.8f, 0.8f, 0.8f), 12, 27);
        earth->add_moon(moon);
        planets.push_back(earth);
        
        planets.push_back(new Planet("Mars", 3.0f, Color(0.9f, 0.4f, 0.2f), 170, 687));
        
        asteroid_belt = new AsteroidBelt(200, 260, 6000);
        
        Planet* jupiter = new Planet("Jupiter", 18.0f, Color(0.9f, 0.8f, 0.6f), 320, 4333);
        planets.push_back(jupiter);
        
        Planet* saturn = new Planet("Saturn", 15.0f, Color(0.9f, 0.8f, 0.5f), 420, 10759);
        saturn->set_ring(18.0f, 28.0f);
        planets.push_back(saturn);
        
        planets.push_back(new Planet("Uranus", 8.0f, Color(0.6f, 0.8f, 0.9f), 520, 30687));
        planets.push_back(new Planet("Neptune", 7.5f, Color(0.3f, 0.4f, 0.9f), 600, 60190));
        
        star_field = new StarField(6000, 9000.0f);
    }
    
    void update(float dt) {
        sun->update(dt);
        for (auto* planet : planets) {
            planet->update(dt);
        }
        asteroid_belt->update(dt);
    }
    
    void render() {
        star_field->render();
        sun->render();
        asteroid_belt->render();
        
        for (auto* planet : planets) {
            planet->render();
        }
        
        if (selected_planet_index >= 0 && selected_planet_index < (int)planets.size()) {
            render_selection(planets[selected_planet_index]);
        }
    }
    
    void render_selection(Planet* planet) {
        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 0.0f);
        glLineWidth(2.0f);
        
        glPushMatrix();
        glTranslatef(planet->get_x(), planet->get_y(), planet->get_z());
        
        float r = planet->get_radius() * 1.8f;
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 36; i++) {
            float angle = 2.0f * M_PI * i / 36;
            glVertex3f(r * cos(angle), 0, r * sin(angle));
        }
        glEnd();
        
        glPopMatrix();
        glLineWidth(1.0f);
        glEnable(GL_LIGHTING);
    }
    
    void select_planet(int index) {
        if (index >= 0 && index < (int)planets.size()) {
            selected_planet_index = index;
        } else {
            selected_planet_index = -1;
        }
    }
    
    void toggle_orbits() {
        for (auto* planet : planets) {
            planet->toggle_orbit();
        }
    }
    
    Planet* get_planet(int index) {
        if (index >= 0 && index < (int)planets.size()) {
            return planets[index];
        }
        return nullptr;
    }
    
    int get_planet_count() const { return planets.size(); }
    int get_selected_index() const { return selected_planet_index; }
    
    const char* get_planet_name(int index) {
        if (index >= 0 && index < (int)planets.size()) {
            return planets[index]->get_name().c_str();
        }
        return "None";
    }
};

#endif
