# EM Spire VST3
Sintetizador tipo Spire: 10 modulos, 42 perillas, 2 paneles de 6 sliders verticales, 300 presets (70 leads, 60 plucks, 50 bajos, 50 superwaves, 70 pads).
## Compilar en GitHub
1. Crea un repositorio nuevo en github.com (boton + > New repository), nombre EM-Spire, Public o Private.
2. Descomprime este ZIP en tu telefono/PC.
3. En el repo: Add file > Upload files, arrastra TODO el contenido descomprimido (CMakeLists.txt, Source, .github) y pulsa Commit changes.
   IMPORTANTE: la carpeta .github debe subir, ahi esta la compilacion automatica. Si no sube desde el telefono, crea el archivo a mano: Add file > Create new file, nombre .github/workflows/build.yml y pega el contenido de ese archivo.
4. Ve a la pestana Actions, espera que termine "Compilar VST3 Windows" (5 a 10 min, marca verde).
5. Entra a esa ejecucion y descarga el artefacto EM-Spire-VST3-Windows.
6. Descomprime: copia la carpeta EM Spire.vst3 a C:\Program Files\Common Files\VST3 y abre tu DAW (FL Studio, Cubase, Reaper, Ableton). El .exe es la version Standalone.
