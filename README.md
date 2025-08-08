# openGL_room_all_lights_and_shadings
# 💡 OpenGL Project – Sala3

This project renders a **3D scene** of a room ("sala") using OpenGL and GLUT. It features models like chairs, tables, and walls, along with different **lighting types**, **materials**, and **basic shading** to simulate a realistic environment.

---

## 🏗️ Models

The scene includes the following hardcoded models:

- **Chairs**: Multiple instances placed in the room.
- **Table**: Central table with material that simulates plastic.
- **Floor and Walls**: Surrounding the room to give context and spatial depth.

Each model is built manually using OpenGL primitives such as `glPushMatrix`, `glTranslatef`, and `glScalef`.

---

## 🎨 Materials

Materials are defined using `glMaterialfv` with ambient, diffuse, specular, and shininess parameters. Each object uses different materials to simulate real-world surfaces:

| Object     | Material Type | Characteristics                         |
|------------|----------------|------------------------------------------|
| Chairs     | Blue plastic    | Glossy, specular highlights              |
| Table      | Plastic         | Semi-gloss with medium shininess         |
| Floor      | Pink matte      | Diffuse, low shininess                   |
| Walls      | Neutral plastic | Balanced ambient and diffuse             |

---

## 💡 Lights

The project includes **three types of lights**, and you can toggle between them using the keyboard.

| Key | Light Type       | Description                                   |
|-----|------------------|-----------------------------------------------|
| `q` | Spotlight         | Saturated red spotlight aimed at the table    |
| `w` | Directional Light | Simulates sunlight from one direction         |
| `e` | Point Light       | A bulb-like point source in the room center   |
| `r` | All Lights        | Activates all lights at the same time         |

Only the **point light** is active by default.

---

## ✨ Shading

- The shading model used is **Gouraud shading**, as defined by `glShadeModel(GL_SMOOTH)`.
- This allows for smooth interpolation of light across surfaces, giving a more realistic appearance.
- It is possible to switch between flat shading and Gouraud shading, both are in the code.

---

## 🎮 Program Controls

### 🧭 Lighting Controls

| Key         | Action                                 |
|-------------|----------------------------------------|
| `q`         | Enable only the spotlight              |
| `w`         | Enable only the directional light      |
| `e`         | Enable only the point light            |
| `r`         | Enable all lights                      |

### 🕹️ Camera Controls

| Key             | Action                                |
|-----------------|----------------------------------------|
| `1`             | left view                              |
| `2`             | top  view                                |
| `3`             | overview                                |
| `4`             | front                                   |
| `5`             | right   view                             |


### ❌ Exit

| Key     | Action         |
|---------|----------------|
| `x`     | Exit program   |
| `ESC`   | Exit program   |

---

## 🛠️ How to Compile and Run

Ensure you have **GCC** and the necessary OpenGL libraries installed. Then, compile the project using:

```bash
gcc sala3.c -o sala3 -lGL -lGLU -lglut -lm

