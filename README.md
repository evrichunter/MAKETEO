# MAKETEO By @EVRICHUNTER

Channel strip vocal todo en uno para grabar y maquetear. VST3, Windows 64 bits, JUCE 8, C++17. Todo el DSP es propio.

![Interfaz](docs/interfaz.png)

## Instalar

1. En GitHub: **Actions → Build VST3 (Windows x64)** → la última corrida en verde → descargar `MAKETEO-VST3-Windows-x64`.
2. Descomprimir y copiar la carpeta `.vst3` a `C:\Program Files\Common Files\VST3\`.
3. En FL Studio: **Options → Manage plugins → Find installed plugins**.

## Grabar en cuatro pasos

1. Poné MAKETEO en el canal del mixer donde entra el micrófono. Si la voz sale de un solo lado, abrí **ENTRADA** y cambiá **Stereo** por **Left** o **Right**.
2. Tocá **CALIBRAR** y cantá cinco segundos a tu volumen normal. Ajusta la entrada para que compresores, rider y de-esser trabajen en su punto.
3. Elegí **tono y escala** del tema en el Autotune.
4. Elegí un preset. No cambia tu tono ni tu calibración.

## La pantalla

- **Arriba**, tu cadena principal en orden. El punto prende o apaga el módulo; el nombre lo abre.
- **En el centro**, el módulo abierto con sus controles esenciales. **MÁS CONTROLES** muestra todos.
- **Abajo**, los seis paralelos: una perilla de mezcla cada uno. Clic en la tarjeta para abrirlo.
- **A los costados**, nivel de entrada y de salida. El nombre del preset abre la lista y permite guardar.

## Latencia

MAKETEO reporta **0 samples** al DAW y no usa lookahead ni oversampling.

| Etapa | Retardo real |
|---|---|
| Todos los módulos menos Autotune | 0 samples |
| Autotune, respiraciones y consonantes | 4 samples (0,08 ms a 48 kHz) |
| Autotune, corrigiendo una nota | entre 0,1 ms y un ciclo de la nota. Promedio medido: 4,3 ms en 110 Hz, 2,1 ms en 250 Hz, 1,3 ms en 400 Hz |

Un afinador no puede tener retardo cero mientras corrige: necesita un ciclo de la nota para poder estirarla. El pie de la ventana muestra el valor en vivo.

A eso se suma **la latencia de la placa de audio**, que depende del buffer y no del plugin. Para monitorear cómodo: driver ASIO y buffer de 64 o 128 samples.

## Señal

```
MIC → canal → input → gate → AUTOTUNE → RIDER → HOLLYWOOD → U47 → REVIVAL → EQ 8 bandas → DE-ESS HIGH → DE-ESS LOW
    → 1176 → LA-2A → SSL 4000 J → MAAG EQ4 → VOZ PRINCIPAL → (+ paralelos) → output → safety
                                                  ├ REVERB, DELAY, NEW YORK, DOUBLER: se suman como retornos de consola
                                                  └ BRIGHTNESS, TUBE: crossfade a igual volumen
```

Con MIX en 0 % la voz principal es idéntica bit a bit. Brightness y Tube llevan la misma voz que el canal principal; sumarlas la duplicaría y subiría hasta 6 dB, por eso hacen crossfade.

## Código

| Archivo | Contenido |
|---|---|
| `Source/Params.h` | Tabla única de los 220 parámetros. De ahí salen DSP, automatización, interfaz y documentación |
| `Source/DSP/Pitch.h` | Detector de afinación y desplazador sincronizado al período |
| `Source/DSP/Autotune.h` | Elección de nota, retune, humanize, flex, vibrato y formantes |
| `Source/DSP/Dynamics.h` | Gate, rider, de-essers, 1176, LA-2A, New York, safety |
| `Source/DSP/Tone.h` | Preamps, EQs, exciter, aire, válvulas |
| `Source/DSP/TimeFx.h` | Reverb, delay, doubler |
| `Source/DSP/Engine.h` | Ruteo, suavizado de parámetros, medidores |
| `Source/PluginProcessor.*` | Capa del DAW: estado, presets, calibración |
| `Source/UI/`, `Source/PluginEditor.*` | Interfaz |
| `Tests/` | Pruebas de DSP (sin JUCE) y del plugin completo |

**Autotune.** El detector actualiza una autocorrelación en cada muestra con ventanas de poco más de un ciclo. El desplazador lee la voz a la velocidad corregida y, antes de quedarse sin audio, salta exactamente un período con un fundido entre dos ciclos en fase. No hay granos ni ventanas fijas.

**Saturación.** `tanh(x)` se separa en `x + (tanh(x) − x)` y solo la parte no lineal pasa por el anti-alias, así la señal limpia no pierde agudos.

## Compilar

```
cmake -B build -A x64
cmake --build build --config Release --target Maketeo_VST3 mk_dsp_test
ctest --test-dir build -C Release -j 4
```

`mk_dsp_test cpu` mide el consumo. `mk_dsp_test --docs` regenera [la referencia de parámetros](docs/PARAMETERS.md). El workflow corre los tests, valida el VST3 con pluginval y publica el artifact.

## Límites conocidos

- El Autotune es monofónico: con dos voces o mucho sonido de fondo pierde la nota. Reconoce una nota unos 13 ms después del ataque, y hasta ahí la voz pasa sin corregir.
- 1176, LA-2A, U47, SSL, Maag y válvulas están inspirados en el comportamiento general de esos equipos. No son modelos de circuito ni copias.
- Las saturaciones no usan oversampling, para no sumar latencia. El alias está reducido, no eliminado.
- Los presets se calibraron con mediciones sobre voz sintética y una toma de voz hablada. Ajustalos a tu voz y tu micrófono.
- Falta la prueba de sesión larga en FL Studio con una placa real.

Tipografías Chakra Petch y Barlow Condensed, licencia OFL (`Assets/Fonts`).
