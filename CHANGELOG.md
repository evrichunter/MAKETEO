# Changelog

## 2.0.0

Reescritura del motor de sonido y de la interfaz. Los proyectos y presets de 1.x cargan (mismos IDs), pero suenan distinto.

**Corregido**
- **Latencia del Autotune: de 27 ms (15 a 39 según la voz) a 0 samples reportados.** Motor nuevo, ver README.
- **Voz apagada.** El anti-alias de las saturaciones filtraba también la señal limpia: el preset DEFAULT perdía 5,7 dB en 10 kHz y 14 dB en 15 kHz. Ahora es plano.
- Las perillas Attack y Release del 1176 estaban al revés de lo que mostraban.
- Tube y Brightness sumaban una copia de la voz y subían el volumen. Ahora mezclan por crossfade a igual volumen.
- Los presets cambiaban el tono de la canción. Ahora tono, escala, tipo de voz y nivel de micrófono no se tocan.
- El Autotune venía apagado y en Do mayor. Ahora viene encendido en cromático.
- El workflow fallaba en Windows (desborde de pila en los tests) y no generaba el plugin.

**Nuevo**
- Calibrar Mic, canal de entrada (para micrófonos que salen de un solo lado), Gate y Safety de salida.
- EQ que respeta la curva analógica hasta 20 kHz, reverb más densa, doubler que sigue la nota.
- Interfaz minimalista en una sola pantalla: la cadena como línea de señal, un módulo a la vez con lo esencial y seis paralelos con una perilla cada uno.
- Reverb con 8 modos, 3 colores y controles separados de ataque, difusión, graves, agudos y modulación. Reemplazan a Damping, Color y Color Mode.
- Delay con velocidad de modulación.
- Un coeficiente solo se recalcula si su perilla se mueve.

## 1.1
- Interfaz de tres páginas, latencia del Autotune reducida entre 9 y 11 %.
