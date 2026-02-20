# Taller Segmentación

Proyecto de ejemplo para el taller de segmentación: incluye dos partes:

- Parte A: Frame Differencing (`parte_a`) — detección por diferencia de fondo.
- Parte B: Modelado Gaussiano de Pixeles (GMM) (`parte_b`) — sustractor MOG2.

Estructura del proyecto

```
taller_segmentacion/
├── CMakeLists.txt
├── include/
│   ├── frame_diff.h
│   └── gmm_segmenter.h
├── src/
│   ├── main_frame_diff.cpp
│   ├── frame_diff.cpp
│   ├── main_gmm.cpp
│   └── gmm_segmenter.cpp
└── data/
    └── video.mp4
```

Compilación

```bash
mkdir -p build
cd build
cmake ..
make -j4
```

Ejecución

```bash
./parte_a ../data/video.mp4   # o ./parte_a 0 para usar la cámara
./parte_b ../data/video.mp4   # parte B aplica MOG2 y muestra fondo estimado
```

Contribuir / Subir a GitHub

1. Inicializar repo local (ya hay un commit inicial en este repo):

```bash
git remote add origin <URL-del-repo>
git branch -M main
git push -u origin main
```

2. Si usas HTTPS, Git pedirá usuario/contraseña (o token). Si usas SSH, asegúrate de tener tu clave pública en GitHub.

Licencia

Elige la licencia apropiada (MIT, Apache-2.0, etc.) y colócala en `LICENSE`.
