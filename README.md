# Interactive 3D Solar System Simulator

**CGVR Lab Project - CS3731A (Computer Graphics and Virtual Reality)**

An interactive 3D simulation of our solar system built using OpenGL and GLUT, demonstrating key concepts from computer graphics including geometric transformations, hierarchical modeling, lighting, and VR stereoscopic rendering.

## Features

- **Complete Solar System**: Sun + 8 planets (Mercury to Neptune) with accurate relative sizes
- **Earth-Moon System**: Demonstrates hierarchical transformations
- **Saturn's Rings**: Rendered with transparency blending
- **Asteroid Belt**: 6000+ particles between Mars and Jupiter
- **Star Background**: 6000 randomly placed background stars
- **Orbital Camera**: Smooth rotation and zoom controls
- **Planet Selection**: Click 1-8 to focus on any planet
- **Orbit Visualization**: Toggle orbital paths on/off
- **Time Controls**: Pause, speed up, slow down simulation
- **VR Stereoscopic Mode**: Side-by-side rendering for VR viewing
- **Interactive HUD**: On-screen help and status display

## Learning Outcomes Demonstrated

| Unit | Topic | Implementation |
|------|-------|----------------|
| Unit-I | OpenGL programming, display lists | Sphere rendering, star field |
| Unit-II | Input devices, event-driven programming | Mouse/keyboard controls |
| Unit-III | Geometric transformations | Planet rotation, orbital motion |
| Unit-IV | 3D transformations, viewing, projections | Camera system, perspective |
| Unit-V | VR concepts | Stereoscopic rendering mode |

## Prerequisites

- Linux (Ubuntu/Debian) or Windows with MinGW
- OpenGL development libraries
- FreeGLUT

### Install Dependencies (Ubuntu/Debian)

```bash
sudo apt-get update
sudo apt-get install build-essential freeglut3-dev libgl1-mesa-dev
```

## Building

```bash
# Build the project
make

# Run the simulator
make run

# Clean build files
make clean
```

## Controls

| Key | Action |
|-----|--------|
| **Mouse Drag** | Rotate camera around scene |
| **Scroll / +/-** | Zoom in/out |
| **1-8** | Select planet (Mercury=1, Neptune=8) |
| **0** | Deselect / View Sun |
| **F** | Follow selected planet |
| **O** | Toggle orbit paths |
| **SPACE** | Pause/Resume simulation |
| **[ / ]** | Slow down / Speed up time |
| **V** | Toggle VR stereoscopic mode |
| **R** | Reset camera |
| **H** | Toggle help overlay |
| **ESC** | Exit |

## Project Structure

```
cgvr-solar-system/
├── include/
│   ├── camera.h           # Orbital camera system
│   ├── celestial_body.h   # Sun, Planet classes
│   ├── asteroid_belt.h    # Particle system
│   ├── stars.h            # Star background
│   └── solar_system.h     # Scene manager
├── src/
│   └── main.cpp           # Main application
├── textures/              # (Optional) Planet textures
├── Makefile
└── README.md
```

## Technical Details

### Transformations Used
- **Translation**: Planet orbital positions
- **Rotation**: Planet self-rotation, camera orbiting
- **Scaling**: Planet sizes
- **Hierarchical**: Moon orbits Earth which orbits Sun

### OpenGL Features Used
- `glPushMatrix()` / `glPopMatrix()` - Matrix stack
- `glTranslatef()`, `glRotatef()`, `glScalef()` - Transformations
- `gluLookAt()` - Camera positioning
- `gluPerspective()` - Perspective projection
- `glutSolidSphere()` - Sphere primitives
- `GL_LIGHTING`, `GL_LIGHT0` - Lighting from Sun
- `GL_BLEND` - Transparency for rings and glow
- Display Lists - Optimized star rendering

### Planet Data (Scaled)

| Planet | Radius | Orbital Radius | Period (days) |
|--------|--------|----------------|---------------|
| Mercury | 2.0 | 60 | 88 |
| Venus | 4.5 | 90 | 225 |
| Earth | 5.0 | 130 | 365 |
| Mars | 3.0 | 170 | 687 |
| Jupiter | 18.0 | 320 | 4333 |
| Saturn | 15.0 | 420 | 10759 |
| Uranus | 8.0 | 520 | 30687 |
| Neptune | 7.5 | 600 | 60190 |

## Screenshots

*[Add screenshots of your running application here]*

## Future Enhancements

- Texture mapping for realistic planet surfaces
- Additional moons for Jupiter, Saturn
- Comet with particle trail
- Planet information popup
- Real VR headset support

## Authors

- Student Name - Roll Number

## Course Information

- **Course**: CS3731A - Computer Graphics and Virtual Reality
- **Semester**: VII
- **Lab Component**: 50 Marks

## License

Academic project for educational purposes.
