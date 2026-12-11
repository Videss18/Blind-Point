# Blind-Point (Proyecto Final - Graficación por Computadora)

Videojuego interactivo 3D de sigilo en **C**, **OpenGL** y **FreeGLUT** inspirado en "Luz verde, luz roja" y Daredevil, con cinemática, selector de dificultad y escenarios, muros con cobertura, lingotes de oro y deformación facial dinámica.

## Autor
- **Jesús Antonio Martínez Benavides** (`Videss18` / `benabytes`)

## Estructura del repositorio
- `src/`: código fuente en C y cabeceras (`main.c`, módulos de estados, cámara/luz, rostro, escena/ladrón, reglas y cinemática).
- `assets/`: recursos visuales y texturas (`cuerorojo.jpeg`).
- `doc/`: documento final en PDF y diagramas de arquitectura.
- `bin/`: ejecutable compilado (`bin/juego`) y scripts de compilación.

## Dependencias (Ubuntu / WSL)
```bash
sudo apt update
sudo apt install build-essential freeglut3-dev libglu1-mesa-dev libx11-dev