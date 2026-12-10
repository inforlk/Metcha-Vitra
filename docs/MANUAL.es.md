# Metcha Vitra: Manual de usuario

*English: [MANUAL.md](MANUAL.md)*

![Panel de Metcha Vitra](../res/preview.png)

## Índice

1. [Descripción general](#1-descripción-general)
2. [Instalación](#2-instalación)
3. [Distribución del panel](#3-distribución-del-panel)
4. [Entradas, salidas, LEVEL y MIX](#4-entradas-salidas-level-y-mix)
5. [La red plexus](#5-la-red-plexus)
6. [SKEW](#6-skew)
7. [SEND y CV OUT](#7-send-y-cv-out)
8. [Luces](#8-luces)
9. [Entradas de CV](#9-entradas-de-cv)
10. [Ideas de patch](#10-ideas-de-patch)
11. [Referencia técnica](#11-referencia-técnica)
12. [Solución de problemas](#12-solución-de-problemas)

---

## 1. Descripción general

Metcha Vitra es un **texturizador espacial estéreo** para VCV Rack 2. Pasa de
forma continua de una reverb densa a un eco multi-tap y a un eco limpio, sin
modos ni conmutadores: todo el rango de cada control está siempre disponible.

Dentro hay una **red "plexus"** de líneas de retardo realimentadas (cuatro por
lado). Los controles deciden cuántas rutas hay y cuánto se mezclan entre sí
(PLEXUS), el tiempo entre ellas (SIZE), cuánto dura el sonido dentro (DECAY),
cómo se suaviza (DIFFUSE), cómo cambia su timbre con el tiempo (COLOR) y
cuánto se mezclan los lados izquierdo y derecho (COUPLE).

- 16 HP, marca **Metcha**.
- Estéreo, con normalizaciones mono en la entrada y la salida L.
- Ocho entradas de CV, cuatro de ellas con atenuversor.
- Gate SEND para "inyectar" sonido en la red solo cuando quieras.
- Salida CV OUT con un seguidor de envolvente.
- Monofónico (una voz por cable).

## 2. Instalación

1. Ve a la [página de Releases](https://github.com/inforlk/Metcha-Vitra/releases/latest)
   y descarga el `.vcvplugin` de tu sistema:
   - `win-x64`: Windows
   - `lin-x64`: Linux
   - `mac-x64`: macOS con procesador Intel
   - `mac-arm64`: macOS con Apple Silicon (M1, M2, M3…)
2. En Rack, abre *Help → Open user folder*.
3. Copia el `.vcvplugin` en la carpeta `plugins-<sistema>-<cpu>`
   (por ejemplo `plugins-win-x64`).
4. Reinicia Rack. El módulo aparece en el navegador como **Metcha Vitra**,
   marca **Metcha**.

Para actualizar, copia el nuevo `.vcvplugin` en la misma carpeta y reinicia
Rack.

## 3. Distribución del panel

| Zona | Qué hay |
|---|---|
| **Arriba a la izquierda** | Entradas L[M] y R, y el knob LEVEL. |
| **Arriba en el centro** | Knob MIX (dry / wet) y la ventana de SIZE (cuatro barras de luz). |
| **Arriba a la derecha** | Salidas L[M] y R, y debajo la entrada de CV de MIX (recuadro blanco). |
| **Centro** | El knob grande SIZE con su atenuversor (⊖ ⊕) y su entrada de CV. DIFFUSE con su CV a la derecha y COUPLE con su CV a la izquierda. |
| **Fila de knobs** | PLEXUS, DECAY y COLOR, cada uno con su atenuversor debajo. |
| **Fila inferior** | Entradas de CV de PLEXUS, DCY (DECAY) y COLOR, la salida CV OUT, la entrada SEND, el pad SKEW y las dos luces. |

Los **recuadros blancos** marcan las entradas de CV. Las flechas pequeñas
junto a SIZE, PLEXUS y COLOR recuerdan que son los tres parámetros a los que
afecta el SKEW.

## 4. Entradas, salidas, LEVEL y MIX

| Control | Descripción |
|---|---|
| **IN L[M]** | Entrada izquierda. Si **R** no está conectada, L alimenta los dos lados (entrada mono). |
| **IN R** | Entrada derecha. |
| **OUT L[M]** | Salida izquierda. Si **OUT R** no está conectada, OUT L da la **suma mono** de los dos lados. |
| **OUT R** | Salida derecha. |
| **LEVEL** | Ganancia de entrada. La **ganancia unidad está a las 2:30** (75 %). Por encima amplifica hasta +5 dB y satura suavemente, útil para señales flojas o para ensuciar a propósito. Para la mayoría de señales empieza entre las 12:00 y la 1:00. |
| **MIX** | Mezcla entre la señal seca y la red plexus, con ley de potencia constante. Todo a la izquierda: solo seco. Todo a la derecha: solo efecto. |

Así puedes trabajar mono → mono, mono → estéreo, estéreo → mono o
estéreo → estéreo. Las salidas se limitan suavemente a ±10 V.

## 5. La red plexus

### 5.1 PLEXUS

Es el control principal. Decide **cuántas rutas de realimentación** hay y
**cuánto se enredan**:

| Posición | Comportamiento |
|---|---|
| Todo a la izquierda | Cuatro rutas por lado con tiempos no armónicos, totalmente mezcladas entre sí: **reverb densa**. |
| Centro | Las rutas se mezclan menos y sus tiempos se acercan a múltiplos de SIZE: reverb con ecos que se distinguen. |
| Las 2:00 a las 4:00 | Las rutas son casi independientes y van desapareciendo: **eco multi-tap** con repeticiones a 1×, 2×, 3× y 4× SIZE. |
| Todo a la derecha | Queda **una sola ruta**: un eco limpio que se repite cada SIZE. |

El cambio es continuo, así que modular PLEXUS con CV hace que el espacio pase
de reverb a eco sin saltos.

### 5.2 SIZE

Marca el **tiempo entre rutas**, de **3 ms a 1 s** (escala exponencial; en
el centro unos 55 ms).

- Con PLEXUS bajo funciona como **tamaño de sala**.
- Con PLEXUS alto es el **tiempo de repetición** del eco.

SIZE es continuo y se mueve con un pequeño suavizado, así que al girarlo el
sonido que ya está dentro **cambia de tono**, como al variar la velocidad de
una cinta. El atenuversor (⊖ ⊕) escala la entrada de CV de SIZE.

### 5.3 DECAY

Cuánto tiempo **circula el sonido** dentro de la red.

- Con PLEXUS bajo es un tiempo de reverb (RT60) de unos **0,15 s a 22 s**.
- Con PLEXUS alto es la cantidad de realimentación por repetición, hasta casi el 100 %.
- En el último 5 % del recorrido (la flecha hacia **∞**) es **super-infinito**:
  la red se mantiene sola e incluso crece un poco, hasta su saturador interno.
  El sonido no se apaga mientras DECAY siga ahí.

### 5.4 DIFFUSE

Combina **primeras reflexiones y filtrado**. Suaviza o afila el resultado:

- **Por debajo de las 11:00**: **afila**. Cerca de cero la entrada va directa a la red, y la
  salida tiene un realce de agudos (más fuerte cuanto más a la izquierda), para
  que los ataques y las repeticiones suenen definidos.
- **Subiendo**: unos difusores (allpass) emborronan los ataques, otro difusor
  dentro de la realimentación hace que cada repetición sea más suave que la
  anterior, y la salida se oscurece un poco (de 18 kHz a 3 kHz al máximo).

### 5.5 COLOR

Es una red de filtros **dentro de la realimentación**, así que su efecto se
acumula con cada vuelta: el sonido cambia de timbre **con el tiempo**.

- **A la 1:00**: neutro.
- **A la izquierda de la 1:00**: oscurece. Cada vuelta pierde agudos (paso bajo
  de 16 kHz hasta 450 Hz).
- **A la derecha de la 1:00**: aclara. Cada vuelta pierde graves (paso alto de
  15 Hz hasta 825 Hz), así que la cola se va quedando con los agudos.

COLOR nunca realza frecuencias dentro de la realimentación, así que con DECAY
por debajo de la zona super-infinita la cola siempre se acaba apagando.

### 5.6 COUPLE

Controla la **imagen estéreo**, es decir, cuánto se aíslan o se mezclan los
lados izquierdo y derecho dentro de la red.

- **Todo a la izquierda**: **dual mono**. Lo que entra por L se queda en L.
- **Girando a la derecha**: las rutas de L y R se entrelazan cada vez más y el
  sonido viaja de un lado a otro.

## 6. SKEW

SKEW reparte los valores de **PLEXUS, SIZE y COLOR** entre los lados
izquierdo y derecho, para abrir o desestabilizar la imagen estéreo.

**Ajustar la cantidad.** Mantén pulsado el pad SKEW y **gira PLEXUS, SIZE o
COLOR**. Mientras lo mantienes, el giro no cambia el knob sino la cantidad de
skew de ese parámetro (hasta ±50 %). Al soltar el pad, el knob vuelve a donde
estaba.

**Modos** (luz junto al pad):

| Luz | Modo | Efecto |
|---|---|---|
| Apagada | Sin skew | L y R usan los mismos valores. |
| **Amarilla** | Inverso | L resta el skew y R lo suma: los dos lados se separan. |
| **Verde** | En tándem | Se mantiene la cantidad, pero los dos lados se mueven en el mismo sentido. |

- Un **toque corto** cambia entre amarillo y verde.
- Al ajustar una cantidad con la luz apagada, se enciende en amarillo.
- **Mantener 1 s sin girar nada** borra el skew y apaga la luz.

El skew y el modo se guardan con el patch.

## 7. SEND y CV OUT

### SEND

Entrada de gate que decide **si la entrada entra en la red plexus**.

- Sin cable está **normalizada a alto**: siempre entra.
- Gate alto (1 V o más): la entrada entra en la red.
- Gate bajo: no entra nada nuevo, pero la cola sigue sonando.
- No cambia la mezcla dry / wet: la señal seca sigue pasando según MIX.
- Las transiciones tienen una rampa de 2 ms para no hacer clics.

Sirve para técnicas de dub, para dar ritmo al espacio con una secuencia de
gates o una división del reloj, y para "congelar" una textura con DECAY en
super-infinito.

### CV OUT

**Seguidor de envolvente** de las salidas: da una tensión de 0 a 10 V que
sigue el volumen actual de Vitra (ataque de unos 4 ms, caída de unos 150 ms).
Conéctala a otros módulos, o a las propias entradas de Vitra para que el
espacio reaccione a sí mismo. La luz roja junto a CV OUT la muestra.

## 8. Luces

| Luz | Qué indica |
|---|---|
| **Ventana de SIZE** (4 barras) | Cuántas barras se encienden, de abajo arriba, indica el SIZE (media de L y R). El color va de cian (sala pequeña) a verde, ámbar y rojo (eco largo). El brillo sigue la actividad de la salida. |
| **Roja** (junto a CV OUT) | Nivel de CV OUT. |
| **Amarilla / verde** (junto a SKEW) | Modo de skew: amarillo = inverso, verde = en tándem, apagada = sin skew. |

## 9. Entradas de CV

| Entrada | Escala |
|---|---|
| **MIX**, **DIFFUSE**, **COUPLE** | Se suman al knob: 1 V = 10 % del recorrido (±10 V lo recorren entero). |
| **SIZE**, **PLEXUS**, **DCY** (DECAY), **COLOR** | Pasan por su atenuversor (⊖ ⊕). Con el atenuversor al máximo, ±5 V recorren todo el rango; en el centro no hacen nada; a la izquierda invierten el CV. |
| **SEND** | Gate: alto a partir de 1 V. |

El resultado de knob + CV siempre se limita al rango del control.

## 10. Ideas de patch

- **Reverb tipo placa:** PLEXUS bajo, SIZE hacia las 11:00, DECAY a la 1:00, DIFFUSE a las 2:00 y COLOR un poco a la izquierda de la 1:00.
- **Eco multi-tap rítmico:** PLEXUS hacia las 3:00, SIZE a gusto y DIFFUSE a cero. Secuencia SEND con una división del reloj para mandar solo algunas notas.
- **Eco dub:** PLEXUS todo a la derecha (un solo eco), DECAY alto y una secuencia de gates en SEND. Mueve SIZE a mano para conseguir los cambios de tono de cinta.
- **Pad congelado:** DECAY al máximo (super-infinito) y luego SEND a bajo para mantener la textura mientras tocas encima con la señal seca.
- **Estéreo ancho desde mono:** conecta solo IN L, pon COUPLE hacia las 12:00 y añade skew inverso (amarillo) en SIZE.
- **Automodulación:** CV OUT → CV de PLEXUS o de COLOR, con el atenuversor un poco en negativo, para que el espacio reaccione a su propio volumen.

### Patch de ejemplo

[`patches/Vitra Basic.vcv`](https://github.com/inforlk/Metcha-Vitra/raw/main/patches/Vitra%20Basic.vcv) usa solo módulos
Fundamental y Metcha Vitra: SEQ 3 → VCO (sierra) → VCF → VCA (envolvente
corta de ADSR) → Metcha Vitra → Audio, en estéreo. Ábrelo con
**File > Open** y elige tu dispositivo de audio en el módulo AUDIO.

### Ejemplos de audio

La carpeta [`demos/`](../demos) tiene siete ejemplos WAV generados con el DSP de Vitra (reverb de sala, oscura y brillante, eco multi-tap, eco dub, skew estéreo y super-infinito). El README indica los ajustes de cada uno.

## 11. Referencia técnica

| Parámetro | Valor |
|---|---|
| Ancho | 16 HP |
| Líneas de retardo | 4 por lado (8 en total), lectura con interpolación Hermite |
| SIZE | 3 ms – 1 s, exponencial, suavizado de unos 80 ms |
| Relación entre rutas | Reverb: 0,61 / 0,75 / 0,88 / 1,0 × SIZE. Eco: 1 / 2 / 3 / 4 × SIZE |
| Rutas que desaparecen | 4.ª entre el 55 % y el 70 % de PLEXUS, 3.ª entre el 70 % y el 85 %, 2.ª entre el 85 % y el 100 % |
| Mezcla entre rutas | Householder completo con PLEXUS a 0, ninguna a partir del 71 % |
| DECAY | RT60 de 0,15 s a 22 s (reverb), realimentación hasta 0,985 (eco), super-infinito por encima del 95 % |
| COLOR | Neutro al 58,3 % (la 1:00). Paso bajo de 16 kHz a 450 Hz, o paso alto de 15 Hz a 825 Hz. Sin realces dentro de la realimentación |
| DIFFUSE | 4 allpass de entrada (1,4–4,7 ms), 1 allpass por ruta, paso bajo de salida de 18 kHz a 3 kHz, realce de agudos de salida (hasta +4 dB por encima de 3 kHz) por debajo del 40 % |
| COUPLE | Rotación entre las rutas L y R de 0° a 45° |
| LEVEL | Ganancia = (knob / 0,75)², unidad al 75 %, máximo ×1,78 (+5 dB), saturación suave |
| Salidas | ±10 V con limitación suave |
| CV OUT | 0–10 V, ataque 4 ms, caída 150 ms |
| Retardo máximo por línea | 5 s |

La red tiene un saturador suave en cada línea, así que ninguna combinación
de controles puede hacer que se dispare: las pruebas de `make test` lo
comprueban con 216 combinaciones extremas, y comprueban también que la cola
nunca crece con DECAY por debajo del 95 %. `make demo` genera ejemplos de
audio en WAV de cada zona (reverb, eco, skew, super-infinito).

## 12. Solución de problemas

| Problema | Qué hacer |
|---|---|
| No suena el efecto | Comprueba que MIX no esté todo a la izquierda y que SEND no tenga un gate bajo conectado. |
| La cola no se acaba | DECAY está en la zona super-infinita (el último 5 %). Bájalo un poco. |
| Suena metálico | Sube DIFFUSE o baja un poco PLEXUS. Los SIZE muy cortos con PLEXUS alto dan resonancias tipo "comb", que es lo esperado. |
| Al mover SIZE cambia el tono | Es lo normal: SIZE estira el tiempo de lo que ya está en la red, como una cinta. |
| Solo sale por un lado | Con COUPLE a cero y solo IN R conectada, la izquierda no recibe nada. Usa IN L[M] para mono, o sube COUPLE. |
| La salida suena mono | Si OUT R no está conectada, OUT L da la suma mono. Conecta las dos salidas. |
| El knob vuelve a su sitio al soltar SKEW | Es lo esperado: mientras mantienes SKEW, el knob solo ajusta la cantidad de skew. |
| El módulo no aparece en el navegador | Comprueba que el `.vcvplugin` es el de tu sistema, que está en la carpeta `plugins-<sistema>-<cpu>` y reinicia Rack. |
