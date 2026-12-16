# TNRP's Declassified Recomp Survival Guide

*The Nimbus Recompilation Project · Primera edición, diciembre de 2026*

Un libro de texto gratuito sobre recompilación estática, escrito a partir del código y los registros de The Nimbus Recompilation Project. Esta es la edición Markdown para lectores de IA y herramientas de texto. El lector de páginas está en https://nimbusrecomp.org/textbook/es/ y el PDF en https://nimbusrecomp.org/textbook/es/TNRP-Declassified-Recomp-Survival-Guide-es.pdf.

## Contenido

- Parte I · Fundamentos
  - Capítulo 1: Por qué la recompilación estática: lo que puede ser un juego nativo
  - Capítulo 2: Deja atrás la caja: por qué un emulador recompilado va lento
- Parte II · Poner un juego en marcha
  - Capítulo 3: Del disco al primer combate jugable
  - Capítulo 4: Cómo acelerar un núcleo elevado
  - Capítulo 5: Cero tirones por shaders
- Parte III · Imagen y sonido
  - Capítulo 6: Cómo crear paquetes de texturas HD
  - Capítulo 7: Sonido y cinemáticas
- Parte IV · Publicación
  - Capítulo 8: Cómo llevar en línea un juego recompilado
  - Capítulo 9: Publicar sin romper los juegos anteriores
  - Capítulo 10: De una app a tres

---

> **Aviso**
>
> TNRP's Declassified Recomp Survival Guide. Primera edición, diciembre de 2026. © 2026 The Nimbus Recompilation Project.
>
> Los títulos de juegos mencionados en este libro son marcas comerciales de sus respectivos propietarios. Este libro y el proyecto no están afiliados a ellos ni cuentan con su respaldo. No se incluye ni se distribuye ningún dato de los juegos.
>
> Los listados de código son extractos de los árboles de código fuente del proyecto, impresos sin cambios con sus rutas de archivo y sus números de línea. Las mediciones proceden de los propios registros de trabajo y de publicación del proyecto, y se indican junto con lo que se midió y dónde.

---

*Prefacio*

## Acerca de este libro

Este libro reúne lo que el Nimbus Recompilation Project aprendió al convertir juegos de consola en programas nativos. Los juegos proceden de cuatro consolas, GameCube, Game Boy Advance, PSP y PlayStation 2, y todos se ejecutan sobre un único motor compartido: un renderizador, un host por consola y un lanzador. El propio código de cada juego se eleva por adelantado a código nativo y emite comandos tipados directamente a ese renderizador. Nada se emula.

Cada capítulo se escribió a partir del código y los registros del proyecto. Cuando un capítulo da un número, ese número se midió en uno de los juegos del propio proyecto, y el capítulo dice qué se midió y en qué. Cuando imprime código, el código está sin cambios y se indican su archivo y sus números de línea.

### Cómo está organizado el libro

**Parte I · Fundamentos.** Por qué recompilar, y la única regla que decide si el resultado es rápido: dejar atrás el hardware de la consola.

**Parte II · Poner un juego en marcha.** De un disco o una ROM a un núcleo que combate, y luego a un núcleo rápido y un renderizador con cero tirones por shaders.

**Parte III · Imagen y sonido.** Paquetes de texturas HD construidos a partir de un inventario estático del juego, y el audio y las cinemáticas que lo rodean.

**Parte IV · Publicación.** Juego en línea entre plataformas, versiones que nunca rompen los juegos ya publicados y un solo motor publicado como varias apps.

### Cómo está construido cada capítulo

Todos los capítulos tienen el mismo esqueleto, para que puedas encontrar el mismo tipo de material en el mismo lugar: un mapa del capítulo y un diagrama, las secciones que enseñan el método, **Trampas que costaron horas reales** (los errores que le costaron tiempo al proyecto, con el lugar donde ocurrió cada uno), **Lo que puedes copiar ya mismo** (las ideas para llevar a tu propio proyecto) y código de referencia impreso línea por línea.

### Convenciones

Las etiquetas indican la consola de la que trata un pasaje: [GC] [GBA] [PSP] [PS2]. "The Nimbus Lifter" es el lifter del proyecto para las cuatro consolas. Las rutas son relativas al árbol de código fuente. Las tasas de fotogramas son sin límite, salvo que un pasaje indique lo contrario.

---

*TNRP's Declassified Recomp Survival Guide*

# Parte I · Fundamentos

Por qué recompilar, y la única regla que decide si un port es rápido: nada emulado.

---

<!-- Capítulo 1: Por qué la recompilación estática: lo que puede ser un juego nativo -->

*Capítulo 1 · Fundamentos*

# Por qué la recompilación estática: lo que puede ser un juego nativo

El primer núcleo estático de este proyecto iba a 57 fps mientras el emulador del que partió iba a 267. Quien ve esa cifra pregunta: ¿para qué hacer esto? Este capítulo responde con los propios registros del proyecto. Un juego que es código nativo sobre un motor compartido funciona en tres plataformas desde un solo árbol, se juega en línea entre todas ellas, gana modos multijugador que nunca tuvo, admite mods porque su código es tuyo, recibe paquetes de texturas construidos a partir del propio juego y, una vez fuera la caja, supera al emulador por detrás del cual empezó. El capítulo 2 explica cómo llegar ahí; este explica por qué vale la pena el viaje.

72 compilaciones · Juego cruzado en línea · Multijugador añadido · Mods y paquetes · De los registros del proyecto · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## La pregunta: 57 contra 267

En su primer día medido, un núcleo de GameCube totalmente elevado dio 57 fps en una escena en la que el emulador sin modificar daba 267 en el mismo portátil. El capítulo 2 explica por qué: sus gráficos todavía pasaban por la ruta de un emulador. Pero la cifra plantea una pregunta justa para cualquiera que empiece un port. Un emulador ya ejecuta el juego. ¿Por qué reconstruirlo como código nativo?

Porque un emulador solo puede ser la consola. Un juego nativo sobre un motor compartido puede ser más de lo que la consola fue nunca. El resto de este capítulo es la lista, con cada elemento tomado de los registros del proyecto:

*Figura 1 — Lo que gana un juego cuando se convierte en código nativo sobre un motor compartido.*

> Etiquetas del diagrama: UN MOTOR NATIVO · LO QUE GANA CADA JUEGO · ALCANCE · Linux, Windows, · Android desde un árbol; · un renderizador para · cuatro consolas · EN LÍNEA · Todas las plataformas · en una partida; salas, · Quick Match, amigos · MODOS NUEVOS · 2 jugadores locales, · juegos de dos consolas · en una pantalla, vistas · completas en línea · MODS · Cámaras, reglas de HUD, · efectos de energía, tinta · cel, 60 reales, 16:9 · PAQUETES · Enumerados desde el · juego, cinco niveles, · formatos GPU, vinculados · en el lanzador · Nada de esto necesita que la consola exista en tiempo de ejecución. Todo necesita que el código del juego sea tuyo.

*Sección 02 · Alcance*

## Alcance: 24 juegos, 3 plataformas, 72 compilaciones

Un port es código nativo, así que se compila para cualquier plataforma para la que se compile el motor. Un solo árbol produce paquetes de Linux x86-64, Windows x64 y Android arm64 para cada juego. La app multijuego reúne 16 juegos de cuatro consolas; tres apps independientes reúnen el resto. Si se cuenta como dos el cartucho que contiene dos juegos, son 24 juegos en tres plataformas: 72 compilaciones de juegos a partir de un solo motor.

| Consola | Juegos de la app multijuego |
|---|---|
| [GameCube] | Budokai, Budokai 2, Sagas |
| [GBA] | Supersonic Warriors, Taiketsu |
| [PSP] | Tenkaichi Tag Team, Shin Budokai, Shin Budokai – Another Road, Ridge Racer 2, Gundam vs. Gundam NEXT PLUS, Bleach: Heat the Soul 7 |
| [PS2] | Infinite World, Super Dragon Ball Z, Budokai Tenkaichi 3, Ultimate Ninja 5, Yu Yu Hakusho Forever |
| [Independientes] | Tres apps de GBA: A Link to the Past with Four Swords y The Minish Cap; tres juegos de Sonic Advance; dos juegos de Kirby |

**Un renderizador, byte a byte.** La comprobación de publicación de la última versión candidata encontró el renderizador compartido idéntico byte a byte en las 22 copias empaquetadas de las tres plataformas. Cuatro consolas muy distintas dibujan a través de un solo binario.

**Cada fila en cada plataforma.** El registro de publicación de la app multijuego cuenta 48 de 48 filas: 16 juegos por el paquete de Linux, el paquete de Android y el paquete de Windows. Un juego no se publica en una plataforma y "llega más tarde" a otra.

*Sección 03 · En línea*

## Todas las plataformas juegan juntas

Cada juego de la app multijuego tiene un registro de juego cruzado, y todas las plataformas juegan juntas en línea. Un teléfono, una consola portátil, un portátil Linux y un equipo de escritorio Windows pueden estar en la misma partida, porque cada uno ejecuta el mismo núcleo nativo y la capa de netplay compara el propio estado del juego.

| Ejecución registrada | Resultado |
|---|---|
| **Yu Yu Hakusho, dos consolas portátiles Android** | 14,538 campos por LAN y 8,605 por el relay, 0 desincronizaciones |
| **Yu Yu Hakusho, un equipo de escritorio Windows contra un PC Linux** | 11,342 campos, 0 desincronizaciones |
| **Yu Yu Hakusho, una desincronización entre portátil y consola portátil** | Detectada en el campo 11,280, resincronizada en 1.2 segundos, la partida siguió hasta el K.O. |
| **Four Swords, cuatro jugadores en cuatro máquinas** | Dos Linux, dos Windows; cada dispositivo ejecuta las cuatro consolas: 3,070+ campos, 0 desincronizaciones, 59.6 fps |

La app multijuego usa lockstep; las apps independientes usan rollback (capítulo 8). Ambos funcionan solo porque cada dispositivo ejecuta el mismo código nativo hasta el mismo estado.

*Sección 04 · Modos nuevos*

## Multijugador que los juegos nunca tuvieron

Un emulador reproduce la consola, así que reproduce sus límites: un juego con cable link necesita dos consolas, un juego ad hoc necesita dos consolas portátiles y un juego en pantalla dividida sigue dividido. Un port nativo puede cambiar eso, porque el host, el renderizador y el lanzador son tuyos.

| Juego | El original | Lo que añade el port |
|---|---|---|
| **Todos los juegos con modo de dos jugadores** | Dos mandos en una consola, donde la consola los tenía | LOCAL 2 PLAYERS funciona en todos los juegos; los cinco juegos de PS2 leen el segundo mando (antes, solo uno lo hacía) |
| **Juegos de GBA con cable link** | Dos GBA y un cable | Ambas consolas en una ventana, lado a lado; en línea, cada jugador ve y oye su propia GBA |
| **Juegos ad hoc de PSP** | Dos consolas portátiles en la misma habitación | Dos consolas lado a lado en un equipo de escritorio; en línea, una consola por dispositivo en el propio modo de red del juego |
| **Four Swords** | 2–4 GBA enlazadas, solo multijugador | 2–4 jugadores en una pantalla dividida en 2×2 a 59.7 fps; cuatro jugadores en línea entre plataformas |
| **Budokai Tenkaichi 3** | Versus solo como pantalla dividida en un televisor | En línea, cada dispositivo muestra su propio luchador a pantalla completa |
| **Ridge Racer 2** | Wireless Battle ad hoc para 2–8 consolas portátiles | Salas privadas en línea que se abren en el propio menú Wireless Battle del juego, además de 2 jugadores locales |

> **Cómo funciona la vista a pantalla completa sin cambiar el juego**
>
> El lifter coloca hooks en tres funciones propias del juego: la que elige a qué jugador favorece la cámara, la que decide si se dibuja un personaje y la que dibuja la superposición cegadora. Cuando el juego no da prioridad a ningún lado, el hook responde con el jugador de este dispositivo. La simulación queda intacta y los cortes de cámara conservan la respuesta del propio juego. Como ahora las imágenes difieren a propósito, la comprobación de desincronización calcula el hash del estado del combate en lugar de la memoria de dibujo, y un host rechaza un núcleo sin los hooks.

*Sección 05 · Mods*

## Mods, porque el código es tuyo

En un port nativo, las funciones del juego tienen nombres y direcciones en tu árbol, y sus imágenes pasan por tu renderizador. Un mod se convierte en una fila de tabla, un hook o una opción de shader, construido una vez y ofrecido por juego.

**Ridge Racer 2: una cámara de persecución.** El host invierte una sola vez la palabra de preferencia de cámara del propio juego, justo después de la escritura que hace el juego al arrancar, de modo que la carrera empieza en tercera persona y el botón del jugador sigue alternándola. Un ajuste de persecución de 1, 2 o 3 escala la distancia de persecución que el juego carga en cada carrera y ajusta su inclinación y su balanceo. Tras un cambio en vivo, el registro del jugador y el objeto de persecución eran idénticos byte a byte a los de una carrera cargada con ese ajuste.

**Ridge Racer 2: reglas de HUD en el renderizador.** Una tabla por juego nombra las texturas del HUD de carrera por dirección y hash de téxel. En cada fotograma, el renderizador conserva, oculta o mueve cada grupo; el juego en sí nunca se toca. Un aspecto mejorado añade bloom, gradación de color y un desenfoque de velocidad que empieza a 120 km/h reales.

**Juegos de lucha de PSP: efectos de energía.** El tratamiento de la energía de un juego de lucha (centro caliente, bandas, borde brillante) se aplica a cada dibujado aditivo y se ofrece en todos los juegos de lucha de PSP de la app.

**GameCube: efectos anime y tinta cel.** Los dibujados de efectos se etiquetan en el renderizador y se dibujan como un borde duro alrededor de un centro casi blanco en su propio tono, con líneas de velocidad, acentos de impacto, iluminación de energía y efectos de mundo opcionales. Sagas, el único juego de GameCube sin cel shading, recibe tinta de personaje en la copia de pantalla. Los dos juegos que ya lo tenían conservan el suyo.

**Juegos de lucha de GBA: un nivel cel.** Los dos juegos de lucha de GBA reciben un nivel cel de 0 a 11, 3 por defecto, elegido en el shader de composición según el número de bandas de color de los sprites (listado 1).

**60 reales, panorámico, HUD nítido.** Sagas ejecuta su bucle de juego una vez cada varios fotogramas de video, según un byte de su memoria; el host mantiene ese byte en 1, y el juego simula y dibuja 60 veces por segundo a la misma velocidad de juego. Los juegos de GameCube se muestran en 16:9 cuando dibujan en panorámico. Los HUD de doce juegos se dibujan a resolución interna, y una compuerta lo comprueba.

*Sección 06 · Paquetes de texturas*

## Paquetes de texturas construidos a partir del juego

Con un emulador, un paquete de reemplazo suele construirse a partir de lo que alguien volcó mientras jugaba. Un port nativo puede hacerlo mejor, porque los propios decodificadores del juego están en tu árbol: enumera cada textura de forma estática y luego reescala. La regla actual: primero enumera y extrae todos los gráficos del disco o de la ROM, captura el alfa antes de cualquier reescalado y después construye los másteres 4x y los paquetes. Una partida jugada nunca es el inventario, y una cobertura inferior al 96.5% de todo el inventario estático falla.

### Ejemplo resuelto: Ridge Racer 2

| Paso | Resultado |
|---|---|
| **Decodificación estática** | El archivo de datos del juego, decodificado con la propia rutina de compresión del juego: 5,445 claves, más 7,130 decoraciones generadas a partir de ellas, 12,265 claves en total |
| **Claves que pide el renderizador** | Las propias funciones de clave y de decodificación del renderizador reproducen las 5,445; un registro de claves de una carrera real resolvió 334 de 334 |
| **Frente a un volcado de juego** | 540 texturas volcadas mientras se jugaba: 341 exactas, 125 recortes, 73 paletas en tiempo de ejecución, 1 paleta y 0 encontradas solo en el volcado |
| **Alfa** | Se conserva por imagen a partir de los datos del juego; 4,856 claves totalmente opacas |

**Cinco paquetes, formatos de GPU.** PC 2x, 3x y 4x en BC7; un paquete Android 2x-lite; un paquete Android completo en ASTC. Cada uno es DDS con cadenas de mip ya generadas; una carga útil PNG o WebP hace fallar la compuerta. Las consolas portátiles reciben solo el paquete 2x-lite.

**Precarga del paquete completo, donde es la norma.** Los tres juegos más nuevos (Ultimate Ninja 5, Gundam vs. Gundam, Bleach) cargan todo el paquete comprimido antes de jugar. En Gundam vs. Gundam: una carga útil de 624.6 MiB, un pico de 1.31 GiB de memoria de GPU frente a 9.76 GiB sin comprimir, y cero lecturas o subidas HD durante el juego.

**Carga elegida por juego.** Como el cargador es tuyo, cada juego recibe la carga que le conviene: un nivel completo precargado con un respaldo bajo demanda si se supera el presupuesto, una subida asíncrona con un presupuesto de bytes por fotograma, o la creación justo antes del primer uso.

**Vinculado en el lanzador, repartido en carpetas en disco.** Un paquete solo se carga cuando está vinculado en el lanzador; el arranque elimina cualquier anulación por variable de entorno. Los archivos se reparten en 256 carpetas, nunca más de 1,000 por carpeta: en el almacenamiento de una consola portátil, escribir 12,000 archivos en una sola carpeta tardó 23.7 s, y los mismos archivos a 250 por carpeta, 0.78 s.

*Sección 07 · Velocidad*

## Más rápido que su punto de partida

La respuesta a "57 contra 267" es el final de la misma historia. Una vez fuera la caja (capítulo 2), el núcleo final de GameCube ejecutó la misma escena en el mismo portátil a 301–317 fps a 1x y a 172 a 5x, frente a los 297–305 y 135–136 del emulador sin modificar. En la carrera de la versión publicada anterior: 297.0 frente a 263.8 a 1x y 165.7 frente a 86.8 a 5x, casi el doble de rápido.

| Comparación | Nosotros | Ellos |
|---|---|---|
| **GameCube, núcleo final frente a emulador sin modificar, 1x / 5x** | 301–317 / 172 fps | 297–305 / 135–136 fps |
| **Juego de lucha de PS2 frente a un port nativo público, equipo de escritorio, 2x** | 215.2 fps de mediana | 144.3 fps de mediana |
| **Lo mismo, en una consola portátil Android, 2x, con límite de 30** | 29.97 fps | 27.6–28.8 fps (16.4–17.2 a 3x) |

A 4x en el equipo de escritorio, ambos ports estaban limitados por la GPU y terminaron igualados (74.4 frente a 73.4). Los registros no contienen ninguna comparación medida frente a un emulador en Android, y este capítulo no afirma ninguna.

*Sección 08 · El precio*

## Lo que hace falta

Nada de esto es gratis. Esto es lo que un proyecto debe prever:

**Trabajo por juego.** Cada juego necesita su elevación, sus ajustes de host, estados iniciales, un inventario de texturas, filas de shader cosechadas y sus compuertas. El motor es compartido; el conocimiento de cada juego, no.

**Cada juego paga el siguiente.** Un método probado en un juego es el punto de partida del siguiente: la precompilación de shaders en el arranque, los estados iniciales, los inventarios estáticos de texturas y el rollback empezaron en un juego y se convirtieron en herramientas para cada juego posterior.

**Pruebas en dispositivos reales.** Cada afirmación de este capítulo procede de una ejecución en hardware real a través de la app real: partidas entre plataformas, tasas de fotogramas en consolas portátiles, cargas de paquetes. Esas pruebas forman parte de lo que cuesta cada publicación.

**Empieza bien o empieza de nuevo.** Los núcleos optimizados antes de llevar dentro sus hooks en línea tuvieron que desecharse junto con la versión candidata construida sobre ellos (capítulo 2). Decide al inicio del port lo que un juego necesita de su núcleo.

*Sección 09 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Juzgar el método por el primer día** *(GameCube, primer núcleo)* 57 contra 267 parecía un método fallido. Era un port sin terminar que seguía dentro de la ruta gráfica de un emulador. Juzga por el resultado publicado.

- **2. Interpolación llamada "60 fps"** *(Juego de lucha de PS2)* Se ofrecieron imágenes intermedias donde se pedían 60 reales. No son la misma función; di cuál construiste.

- **3. Hooks que le mienten al juego** *(Pantalla completa en línea)* Los primeros intentos hicieron creer al juego que no estaba en pantalla dividida y se desincronizaron desde el primer segundo. Cambia lo que se dibuja, nunca lo que se simula.

- **4. Un paquete a partir de una partida jugada** *(Paquetes de texturas)* Un volcado solo contiene lo que se jugó. Enumera de forma estática y cuenta la cobertura frente a todo el inventario.

- **5. Una sola carpeta con todos los archivos** *(Almacenamiento de Android)* Crear archivos en una carpeta llena se volvía más lento de forma lineal en una consola portátil. Reparte los paquetes en carpetas pequeñas.

*Sección 10 · Trae tu propio juego*

## Lo que puedes copiar ya mismo

**Compila todas las plataformas desde un solo árbol.** Código nativo más un solo renderizador dan a cada juego todas las plataformas; comprueba que el renderizador sea idéntico byte a byte entre paquetes.

**Añade modos en el host, no en el juego.** Las consolas lado a lado, las vistas por dispositivo y las salas en línea viven en el host y en el lanzador; la simulación del juego queda como estaba.

**Mods como filas y hooks.** Una palabra de cámara invertida una vez, una tabla de HUD, una etiqueta de efecto: datos por juego sobre código compartido.

**Paquetes a partir de un inventario estático.** Decodifica con las propias rutinas del juego, verifica contra las claves del renderizador y luego reescala y comprime a formatos de GPU.

*Sección 11 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Dos extractos de la copia del renderizador compartido que hay en el árbol de las apps independientes, marcados con sus números de línea. No se cambió ninguna línea de código. Las rutas son relativas al árbol de código fuente.

**Listado — 1. renderer/base/native/sagas/game_visuals.hpp lines 29–40 — Un nivel cel para juegos que nunca lo tuvieron** (C++ · 12 líneas)

```cpp
// Cel level profile for the AGB host-cel titles (settings key "cel_level"):
// 0 = off, 1..11 strength, default 3. The level selects the compose shader's
// OBJ colour-band count; fewer bands = stronger cel. The legacy boolean "cel"
// key migrates without changing the picture: 1 used 12 bands (level 3) and
// any value >= 2 used 8 bands (level 7).
inline constexpr int cel_level_default=3;
inline constexpr int cel_level_max=11;
constexpr int resolve_cel_level(bool has_level,int level,bool has_legacy,int legacy,bool default_on=true) noexcept {
  if(has_level) return level<0?0:(level>cel_level_max?cel_level_max:level);
  if(has_legacy) return legacy<=0?0:(legacy==1?cel_level_default:7);
  return default_on?cel_level_default:0;
}
```

**Listado — 2. renderer/base/native/sagas/settings_menu.hpp lines 486–497 — Efectos ofrecidos por juego** (C++ · 12 líneas)

```cpp
  if(movie_pack)check("HD movies","hd_movies",1,"Upscaled movies; Classic graphics show the original ones",kIcFilm);   // every console with a linked movie pack (Sagas, Ridge Racer 2: live_graphics.cpp update_movie_override)
  if(gc){
   head("EFFECTS");
   if(native_cel)note("This game's own cel shading is kept as it is.");
   else check("Cel shading","cel",0,"Sculpted shadows and selective ink on the characters",kIcPen);   // was unreachable in the 1.x page (a dead else); the GFX button sets the same key
   check("Anime effects","afx",0,"Coloured energy, see-through auras and soft smoke",kIcSpark);
   combo("Shadows","lfx_shadows",{{0,"Original"},{1,"Hard-edged"},{2,"Sharper - characters redrawn into the shadow"}},0,"How the game's shadows are drawn",kIcDrop);
   check("Speed lines","afx_lines",0,"Bursts on energetic effects (with Anime effects)",kIcBolt,kNow,!anime_fx());
   check("Impact accents","afx_impact",0,"Short flashes on hits (with Anime effects)",kIcBolt,kNow,!anime_fx());
   slider("Impact brightness","afx_flash_max",0,40,25,"%d%%","0 switches the flash off",kIcSun);
   check("Energy lighting","lfx_kilight",0,"Coloured light from energy effects on the surroundings",kIcSun);
   check("World effects","wfx",0,"Stylised sky, water, haze and light for the surroundings",kIcLayers);
```

---

<!-- Capítulo 2: Deja atrás la caja: por qué un emulador recompilado va lento -->

*Capítulo 2 · Arquitectura*

# Deja atrás la caja: por qué un emulador recompilado va lento

Muchos proyectos de recompilación elevan la CPU y luego arrastran el resto de la consola: un decodificador para sus comandos gráficos, una copia de su memoria de video, un rasterizador por software, shaders intérpretes y un respaldo para cada fallo. El resultado es un emulador en una caja nueva. Funciona como tal, o peor, porque el costo nunca estuvo en la CPU. Este capítulo muestra adónde va el tiempo de fotograma cuando la caja viene incluida, medido en nuestros propios juegos, y cómo la vía directa y nativa lo recupera. Un núcleo elevado es el comienzo de un port, no el port.

Nada emulado · Comandos tipados directos · Un renderizador compartido · Sin ruta de respaldo · Medido en juegos publicados · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## La caja: lo que se arrastra

La recompilación estática recompila por adelantado el código máquina de un juego a código nativo. Eso elimina el intérprete de la CPU, y ahí es donde la mayoría de los proyectos deja de pensar. El juego sigue hablando con un chip gráfico, un chip de sonido, unidades vectoriales y registros mapeados en memoria. Si el port les responde como lo hacía la consola (decodificando los mismos bytes de comando, conservando la misma disposición de memoria y ejecutando el mismo pipeline por software), el hardware de la consola simplemente se ha reconstruido por software alrededor de código de CPU nativo. La CPU es rápida; todo lo que la rodea es un emulador.

La regla sobre la que se construye este proyecto: **el núcleo de un juego es el propio juego, recompilado a código nativo, que emite comandos gráficos tipados directos hacia un único renderizador compartido. No hay emulación, ni intérprete, ni hardware simulado por debajo, ni ruta de respaldo.** Si te sorprendes construyendo algo que finge ser la consola, has entendido mal el trabajo.

*Figura 1 — El núcleo elevado es el mismo en ambas filas. Todo lo que queda a su derecha decide si el port es rápido.*

> Etiquetas del diagrama: MISMO NÚCLEO ELEVADO · DOS FORMAS DE DIBUJAR UN FOTOGRAMA · LA CAJA · Código de CPU elevado · (nativo) · Bytes de comando crudos · a un decodificador · Copia de memoria de video, · registros y reloj · Raster por software, · relectura, intérprete · GPU, tardía y · poco aprovechada · LA VÍA DIRECTA · Código de CPU elevado · Llamadas tipadas: dibujados, estado, subidas, · puestas por generadores en cada llamada · Un renderizador compartido: destinos con · clave por dirección, mezcla como estado GPU · La GPU trabaja

*Sección 02 · La evidencia*

## Adónde va el tiempo de fotograma

Cada cifra de abajo se midió en uno de nuestros propios juegos y sale de su registro de trabajo. Léelas juntas y destaca un patrón: una vez elevado el código de CPU, este es una parte pequeña del fotograma, y las piezas arrastradas desde la consola son casi todo el resto.

| Juego y pieza | Qué se midió |
|---|---|
| [GC] **Primer núcleo estático, todavía dentro de un backend gráfico tomado de un emulador** | 57 fps sin límite a 1x, mientras el emulador sin modificar dibujaba 267 fps en el mismo portátil. Un hilo del host estaba saturado; el 14.5% de sus muestras era procesamiento del FIFO de comandos. La conclusión del perfil: compilar por adelantado no basta por sí solo para "convertir ese código a nivel de instrucción en algoritmos nativos y eficientes de matrices y renderizado". |
| [GC] **El mismo juego, terminado: núcleo nativo, registros tipados, renderizador compartido** | El núcleo final ejecutó la misma escena en el mismo portátil a 301–317 fps a 1x y a 172 fps a 5x, frente a los 297–305 y 135–136 del emulador sin modificar. En la carrera de publicación anterior: 297.0 frente a 263.8 fps a 1x (+12.6%) y 165.7 frente a 86.8 a 5x (+90.9%). |
| [PS2] **Unidad vectorial ejecutada por un modelo exacto** | Tiempo ocupado del hilo de trabajo para 300 fotogramas de combate: 5,619 ms. Con programas vectoriales nativos: 1,087 ms, unos 3.6 ms por fotograma. El veredicto del registro: "el modelo exacto era el fotograma". |
| [PS2] **Lecturas del framebuffer a través de un rasterizador por software** | De 1.3 a 2.2 segundos por lectura, y 192 segundos de renderizado por software en una sola ejecución. La versión directa rehecha lee en cambio el propio destino de la GPU: unos 10 a 13 ms por lectura, medidos en la GPU de un portátil. |
| [GC] **Un shader intérprete para el combinador de color de la consola** | Correcto para las 824 configuraciones cosechadas, y con un costo de relleno de 9.55 veces (variante ligera, media geométrica) a 29–34 veces (variante completa) el de los shaders por programa en la GPU de una consola portátil, en una prueba sintética de relleno. El costo "es el propio intérprete". |
| [PS2] **Un respaldo en CPU para los lotes que la ruta rápida no tomaba** | 6 de 10 lotes del escenario iban al programa de vértices en CPU: 5 MB de vértices expandidos en CPU en un fotograma de 8–10 MB. Enviados a la GPU en su lugar: 215.4 frente a 193.8 fps a 2x con 1.87 frente a 2.69 núcleos, y 449 KB frente a 2,326 KB de datos de fotograma por campo. |
| [PS2] **Sombreado genérico en una consola portátil** | Cada pasada usaba variantes genéricas, con 13.6 copias de instantánea por fotograma para la prueba de alfa de destino de la consola. Con framebuffer fetch: de 24.99 a 28.56 fps. Con filas nativas también para las pasadas del juego: 41.70, y más tarde 46.50, con unas 45 pasadas por fotograma. |
| [PS2] **El propio código de CPU elevado** | En un perfil de un combate en un equipo de escritorio, todo el código del juego elevado era el 7.83% del proceso. El hilo del renderizador funcionaba al 65% de un núcleo y el recolector gráfico al 59%. Reescribir a mano en C las funciones más calientes podía haber afectado como mucho al 1.87%. |

> **Lo que dicen los números**
>
> Elevar la CPU es necesario y está lejos de ser suficiente. El primer núcleo de arriba estaba elevado por completo y funcionaba a una quinta parte de la velocidad del emulador del que partió, porque los gráficos se seguían manejando a la manera del emulador. El port terminado del mismo juego, sin la caja, supera a ese emulador, por un 91% a 5x. Cada gran mejora de esta tabla vino de quitar una pieza de hardware de la consola que se había reconstruido por software.

*Sección 03 · Anatomía*

## Las piezas de la caja y qué sustituye a cada una

Una caja rara vez se construye a propósito. Cada pieza llega como la forma más rápida de sacar imágenes en pantalla, y cada una se queda porque quitarla obliga a reescribir la ruta. Aprende a reconocerlas:

| Pieza de la caja | Cómo reconocerla | Qué la sustituye |
|---|---|---|
| **Decodificador del flujo de comandos** | El núcleo escribe los bytes de comando crudos de la consola (un FIFO gráfico, listas de visualización, paquetes DMA) y algo los analiza en cada fotograma | Llamadas tipadas colocadas en los propios puntos de llamada gráficos del juego; cero bytes crudos analizados en tiempo de ejecución |
| **Espejo de memoria** | Una copia en la CPU de la memoria de video de la consola, con seguimiento de páginas y swizzle | Subidas inmutables y destinos de renderizado guardados como texturas de GPU, con la dirección del invitado como clave |
| **Raster por software y relectura** | Píxeles calculados en la CPU para que el juego pueda leerlos de vuelta, o para que una imagen coincida con la consola | Pasadas de GPU; las lecturas se sirven desde el propio destino de la GPU |
| **Intérprete** | Un bucle, o un uber shader, que lee los programas de la consola y los ejecuta en tiempo de ejecución | Programas compilados por adelantado; si falta uno, se produce una parada clara, y se encuentra y compila antes de publicar |
| **Ruta de respaldo** | "Si la ruta rápida falla, usa la lenta", y nadie cuenta los fallos | Ningún respaldo en una compilación de producto; un fallo es un error que se identifica a sí mismo |
| **Exactitud frente a un emulador** | El listón de publicación es "los mismos píxeles que el emulador", así que la construcción de la consola se conserva en todas partes | Una ley por juego elegida a propósito (Sección 06); los emuladores son referencias solo durante el desarrollo |

La prueba que debes aplicar a cualquier fragmento de código antes de ajustarlo: **¿está emulando hardware de la consola?** Los espejos de memoria, el swizzle y el seguimiento de páginas, y las compuertas de exactitud frente a un oráculo son las señales. Si lo está, no lo optimices. Lleva su trabajo al renderizador compartido como lo hacen las demás consolas.

*Sección 04 · Arquitectura*

## La vía directa, consola por consola

Cuatro consolas con cuatro chips gráficos muy distintos pasan por un único renderizador compartido, y la regla es la misma para cada una: las propias llamadas del juego se convierten en trabajo nativo de GPU, sin ningún chip de consola reconstruido entre medias. Así lo hace cada front end, o así se le exige hacerlo:

**GameCube: registros tipados en lugar de bytes de FIFO.** En la consola, la biblioteca gráfica escribe bytes de comando en un gather pipe y el chip los analiza. Aquí, los generadores de código dan a cada punto de escritura gráfica del núcleo elevado una bifurcación directa: las escrituras de registros, las cargas de matrices, la configuración de arrays y los dibujados se convierten en registros tipados de 32 bytes dentro de un único flujo ordenado que solo escribe el hilo de la CPU. Cada registro es el equivalente exacto del comando al que representa, así que los desplazamientos de tokens y las presentaciones quedan donde los habría puesto el FIFO. El renderizador de publicación no tiene ningún decodificador de FIFO; las listas de visualización se convierten una vez por versión.

**GBA: el host captura, nunca dibuja.** Al comienzo de cada línea visible, el host comprueba si la memoria de video, la paleta, la tabla de sprites o los registros de video cambiaron desde que empezó el tramo actual. Si cambiaron, cierra el tramo y entrega al renderizador una instantánea inmutable con su primera línea y su número de líneas. El renderizador construye el fotograma en pasadas de GPU: una resolución del fondo, los materiales de los sprites, la ventana de sprites y una pasada de composición que aplica los efectos de color de la consola a partir de sus registros. La regla de frontera aparece en la Sección 11: no se acepta ninguna imagen rasterizada en CPU.

**PS2: sin memoria gráfica, sin rasterizador.** La versión directa rehecha eliminó el espejo de 4 MB de la memoria de video, el rasterizador por software, la maquinaria de relectura y el código de swizzle. Cada subida se mantiene inmutable, y una lista por cada bloque de 256 bytes registra qué subidas lo contienen. Los destinos de renderizado son texturas de GPU con su dirección como clave. Una lectura que el juego necesita se sirve desde el destino de la GPU a través de un fotograma oculto. La mezcla, el recorte de valores y las pruebas se asignan al estado del pipeline de la GPU. Los programas de las unidades vectoriales se compilan por adelantado a código nativo.

**PSP: la misma regla, escrita como compuerta.** Un port de PSP se somete a la misma regla que los demás: ninguna decodificación de listas de visualización compilada en una compilación de publicación y, para cada juego, un registro que muestre cero bytes de comando analizados y al menos un dibujado tipado. La Sección 07 muestra cómo lo comprueba la compuerta en el código fuente y en los binarios terminados.

El patrón es el mismo para cada consola: **las propias llamadas del juego se convierten en trabajo tipado en el punto de llamada, y la GPU hace lo que hacía el chip de la consola.** Ninguna consola tiene su propio renderizador y ninguna es una excepción. Una consola nueva es la quinta del mismo tipo.

*Sección 05 · Resultados*

## Lo que se ganó al dejar la caja

Quitar la caja no hace rápido un juego por sí solo. Hace que el fotograma se pueda ajustar, porque ahora el tiempo está en pasadas nativas y en código nativo que puedes medir uno por uno.

### GameCube: de una quinta parte de la velocidad del emulador a superarlo

| Compilación | Nuestro núcleo, 1x / 5x | Emulador sin modificar, 1x / 5x |
|---|---|---|
| **C estático sobre un backend tomado de un emulador** | 57 / 57 fps | 267 / 106 fps |
| **Ajuste del núcleo en curso** | unos 185 / unos 98 | 220–300 / 87 |
| **Carrera de publicación, núcleo guiado por perfil** | 297.0 / 165.7 | 263.8 / 86.8 |
| **Registros tipados directos, sin decodificador de FIFO** | 346 / 185 | 297–305 / 136 |
| **Núcleo final** | 301–317 / 172 | 297–305 / 135–136 |

Fps sin límite en una escena en un portátil. Las filas proceden de días, compilaciones, versiones del emulador y scripts distintos, y cada una se lee con su propio registro. La dirección no deja dudas: el port empezó a una quinta parte de la velocidad del emulador mientras arrastraba la ruta gráfica del emulador, y terminó por delante en todas las escalas, casi el doble de rápido a 5x.

La ruta de GBA muestra la misma secuencia pasada a pasada.

| Paso | Resultado en una consola portátil a resolución interna 8x |
|---|---|
| **La imagen en CPU** | El primer diseño de alta resolución dibujaba la imagen N veces mayor en hilos de CPU, exacta a la consola en todas las escalas. A 4x con un paquete HD, esa imagen, y no el núcleo de CPU, era la mayor parte del tiempo de fotograma. |
| **Instantáneas y un compositor en GPU** | El host entrega instantáneas; el renderizador compone. Los temporizadores por pasada mostraron entonces que la pasada de fondo recorría de nuevo los mapas de tiles para cada uno de los 64 subpíxeles de cada píxel original: 25 ms de un fotograma de 30 ms. |
| **Resolver una vez por píxel original** | El material de cada fondo se calcula una vez a 1x y luego solo se muestrea a 8x: un menú pasó de 32 a 109–118 fps sin límite. |
| **Seis pasos en los combates** | Un tramo por fotograma con registros por línea, cachés con versiones de página como clave, captura fuera del hilo del host: los combates pasaron de 47–50 a 133–162 fps sin límite. |

Ninguno de esos pasos se podía dar mientras una imagen en CPU estorbaba. Lo mismo ocurre en PS2: sin el modelo exacto, el hilo de trabajo de las unidades vectoriales bajó a unos 3.6 ms por fotograma y el hilo de CPU elevado pasó a ser lo que más tardaba. Ahí es donde debe estar un port: el costo que queda es el propio código del juego, y las siguientes herramientas son las del capítulo 4, sobre cómo acelerar un núcleo elevado.

*Sección 06 · Ley por juego*

## La consola es una referencia, no un juez

Una caja sobrevive gracias a un argumento: "tiene que coincidir con la consola". Coincidir es una elección, y se hace por juego. Nuestros juegos publicados son idénticos en imagen porque se eligió esa ley para ellos. A un juego de lucha posterior se le dio una ley distinta (velocidad frente a los otros ports, juzgada a ojo en combates reales) cuando quedó claro que la construcción exacta a la consola le estaba costando la carrera. Los ports públicos nos habían superado en tiempo de GPU dibujando contornos, brillo y efectos de profundidad de forma nativa, en lugar de reconstruir la construcción en varias pasadas de la consola.

**Lo que sigue siendo exacto.** La lógica del juego. Los dos jugadores de una partida en línea ejecutan las mismas entradas hasta el mismo estado, y cada plataforma calcula los mismos resultados. Donde el comportamiento de la consola no está definido, por ejemplo el resultado de una división por cero, el port da la respuesta del hardware original, idéntica en todas las plataformas.

**Lo que puede cambiar.** Cómo se construye una imagen. Los efectos nativos, las pasadas fusionadas y la eliminación de pasadas propias de la disposición de la consola se permiten por juego, como opciones activadas por juego sobre código compartido, mientras los demás juegos quedan sin cambios y se demuestra que así es.

> **Los emuladores son para el laboratorio**
>
> Un emulador es una buena referencia: muestra cómo debería verse una escena y da digests para comparar durante el desarrollo. Nunca se publica, nunca se convierte en el entorno de ejecución, y "los mismos píxeles que el emulador" nunca es por defecto el listón de publicación.

*Sección 07 · Cumplimiento*

## Compuertas que mantienen fuera la caja

Una regla que no se comprueba se rompe con la siguiente fecha límite. La compuerta de publicación comprueba la regla dos veces, una en el código fuente y otra en los paquetes terminados, y los decodificadores y el intérprete se excluyen de la compilación en lugar de desactivarse.

| Comprobación | Qué hace fallar la publicación |
|---|---|
| **Código fuente, GameCube** | El código fuente del renderizador debe incluir la ruta de compilación sin FIFO, y cada compilación de publicación del renderizador debe activar la opción sin FIFO |
| **Código fuente, GBA** | La interfaz de escena por instantáneas debe existir |
| **Código fuente, PSP y PS2** | Los indicadores de compilación sin decodificador deben estar activados; ninguna llamada activa a un analizador de listas de visualización, de DMA o de paquetes; cada juego necesita un registro con cero bytes analizados |
| **Binarios terminados** | En cada renderizador y host empaquetado se buscan la marca de compilación y las cadenas de decodificador, en el paquete de cada plataforma |
| **Sin intérprete** | La ruta de producción de las unidades vectoriales nunca debe llegar al intérprete, a un respaldo rápido ni a un modo de verificación; una tabla nativa ausente o rechazada detiene el juego |
| **Cobertura** | Un programa vectorial ausente es una parada en seco, nunca un respaldo. El barrido de cobertura debe mostrar 0 fallos, 100% de cobertura y 0 trampas |

Las compilaciones de desarrollo aún pueden ejecutar un programa ausente para que una cosecha lo encuentre y lo registre, pero ese código está dentro de un bloque que una compilación de publicación nunca compila. La compuerta elimina ese bloque antes de leer los cuerpos de las funciones (listado 2).

*Sección 08 · Disciplina*

## Por qué se reconduce el trabajo

Cada paso de un port ofrece un atajo de vuelta a la caja, y las líneas de trabajo de este proyecto tomaron esos atajos una y otra vez. Cada vez, el propietario recondujo el trabajo. Las correcciones nunca fueron de estilo. Cada una tenía un motivo, y el motivo es la lección:

**Porque una caja funciona fatal.** Un núcleo elevado por completo a 57 fps frente a los 267 del emulador no es un port que nadie quiera. Nadie juega a una recompilación más lenta que el emulador al que sustituye. La velocidad es la razón misma de recompilar.

**Porque hay un solo motor.** Todos los juegos funcionan sobre el mismo renderizador, el mismo host y el mismo lanzador. Un atajo tomado para un juego se convierte en un defecto del motor que comparten todos los juegos, y un cambio en el motor se prueba frente a cada juego al que afecta. Todo lo específico de un juego va detrás de los indicadores y las tablas de ese juego.

**Porque paridad significa construido de la misma manera.** Una lista de comprobación llamó una vez "modeladas" a las unidades de sonido y de video y a eso lo llamó paridad. La paridad es ante todo arquitectura: el mismo renderizador compartido, el mismo entorno de ejecución compartido, nativo, nada emulado. Lo que tiene un juego lo tienen todos, y una corrección llega una sola vez para todos ellos.

**Porque el listón se fija fuera.** Los ports públicos de los mismos juegos, y los emuladores que los jugadores ya tienen, son aquello con lo que se mide una publicación: "todos los ojos estarán puestos en ella". Un artículo de investigación o el diseño de un emulador es un punto de partida, nunca la especificación.

**Porque un respaldo oculta la verdad.** Un respaldo convierte cada fallo en una ralentización silenciosa que nadie cuenta: ni el desarrollador, ni el revisor, ni el jugador. Un cambio envuelto en respaldos en 78,585 accesos a memoria hizo crecer el código un 6% y redujo las instrucciones en torno a un 1%; el propietario quería en su lugar el recorte estructural.

**Porque la arquitectura que se salta al principio lo cuesta todo después.** Los núcleos de un juego se optimizaron, registraron y firmaron antes de que tuvieran los hooks de sesión que necesitaba su modo en línea. Los núcleos finales y la versión candidata construida sobre ellos se descartaron y se rehicieron. Decide al comienzo del port qué necesita el juego del núcleo y luego haz la pasada del núcleo final una sola vez.

*Sección 09 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Una CPU rápida dentro de una caja lenta** *(GameCube, primer núcleo)* Un núcleo elevado por completo funcionaba a 57 fps donde el emulador del que partió funcionaba a 267, porque sus gráficos se seguían manejando a la manera del emulador. Sin la caja, el núcleo terminado superó a ese emulador en todas las escalas. Eleva la CPU y luego deja la caja.

- **2. Cero emulación solo para la CPU** *(Renderizador de PS2)* La CPU y las unidades vectoriales pasaron a ser nativas mientras el renderizador conservaba un emulador del chip gráfico. Aplica la regla a cada parte de la consola.

- **3. Ajustar la caja** *(Renderizador de PS2)* Se dedicaron horas a ajustar una ruta por software que luego se eliminó. Pregunta "¿esto emula hardware?" antes de ajustar nada.

- **4. Un respaldo que oculta sus fallos** *(Lotes del escenario en PS2)* Seis de diez lotes del escenario tomaban en silencio la ruta de CPU. Cuenta cada fallo y haz que un fallo sea un error en una compilación de producto.

- **5. Un shader genérico para cada pasada** *(PS2 en una consola portátil)* Un juego sin filas nativas ejecutaba todo su fotograma con variantes genéricas. Un dibujado sin su fila tiene que ser visible, no lento en silencio.

- **6. Un intérprete correcto** *(Combinador de GameCube)* Un shader intérprete coincidía en todas las configuraciones y costaba de 10 a 30 veces el relleno. Correcto no es lo mismo que aceptable.

- **7. Una marca de compuerta que el binario de publicación no tiene** *(Compuerta de binarios)* Una comprobación de binarios buscaba un mensaje de estadísticas que un renderizador final no imprime. Elige una marca que el binario de publicación lleve, y prueba la compuerta en una compilación de publicación.

- **8. La exactitud como opción por defecto** *(Juego de lucha)* La igualdad de píxeles con un emulador ataba un juego a la construcción de la consola mientras otros ports lo dibujaban de forma nativa. Elige la ley por juego, a propósito.

*Sección 10 · Trae tu propio juego*

## Lo que puedes copiar ya mismo

**Perfila antes de fiarte de la elevación.** Mide adónde va el fotograma una vez elevada la CPU. Si el código elevado es una parte pequeña, el trabajo está en lo que lo rodea.

**Llamadas tipadas en el punto de llamada.** Engancha las propias llamadas gráficas del juego con código generado y emite registros tipados; nunca recojas bytes de comando crudos para un decodificador.

**Memoria en la GPU, con la dirección como clave.** Mantén las subidas inmutables y los destinos en la GPU; sirve las lecturas desde el destino de la GPU, nunca desde un espejo en CPU.

**Un fallo es un error.** Ni intérprete ni respaldo en una compilación de producto; un programa ausente se detiene de forma clara y se compila antes de publicar.

**Somete a compuerta el código fuente y el binario.** Excluye los decodificadores de la compilación y luego búscalos en los paquetes terminados de cada plataforma.

**Un renderizador para todas las consolas.** Una consola nueva es otro front end hacia el mismo renderizador, construido de la misma manera que los demás.

*Sección 11 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Dos fragmentos marcados con sus números de línea. No se cambió ninguna línea de código. Las rutas son relativas al árbol de código fuente.

**Listado — 1. renderer/base/native/sagas/agb_graphics.h lines 9–25 — La instantánea que entrega el host** (C · 17 líneas)

```c
// The machine captures these immutable bytes before entering the next visible
// scanline. Submit spans in increasing scanline order when registers/memory change.
// IO BG2/BG3 references are signed28.8 screen-line-zero origins. A machine
// capturing internal references must subtract PB/PD times the effective screen
// line (first_line, rounded down to its BG mosaic group when enabled).
// No CPU raster image is accepted at this boundary.
typedef struct NimbusAgbGraphicsSnapshot {
 const uint8_t *vram, *palette, *oam, *io;
 size_t vram_bytes, palette_bytes, oam_bytes, io_bytes;
 uint64_t machine_tick;
 uint16_t first_line, line_count;
} NimbusAgbGraphicsSnapshot;
enum NimbusAgbGraphicsUnsupported {
 NAGB_INVALID=1, NAGB_BITMAP=2, NAGB_AFFINE_BG=4, NAGB_WINDOW=8,
 NAGB_BLEND=16, NAGB_MOSAIC=32, NAGB_AFFINE_SINGULAR=64,
 NAGB_ARENA_FULL=128, NAGB_OBJ_WINDOW=256
};
```

**Listado — 2. tools/releases/2.3/gate23.py lines 778–795 — Sin respaldo de intérprete en una compilación de producto** (Python 3 · 18 líneas)

```python
def no_interpreter(tree):
    # owner 2026-11-08: any build with an interpreter fallback fails
    src = (tree / 'runtime/nimbus-ps2-hle/src/ps2_vu1.c').read_text(errors='replace')
    live = re.sub(r'#ifndef NIMBUS_PS2_RELEASE.*?#endif', '', src, flags=re.S)
    def body(sig):
        i = live.find(sig)
        if i < 0: need(False, f'VU1 host has {sig}'); return ''
        j = live.index('{', i); d = 0; k = j
        while True:
            d += (live[k] == '{') - (live[k] == '}')
            if d == 0: return live[j:k + 1]
            k += 1
    run = body('static void vu1_run_main(Ps2Machine* m, uint32_t start) {')
    need(not re.search(r'\bvu1_run_fast(_from)?\s*\(', run), 'no VU1 interpreter fallback: the production VU1 path never enters the fast path / interpreter')
    top = body('void ps2_vu1_run(Ps2Machine* m, uint32_t start) {')
    need(not re.search(r'\bvu1_run_(interp|fast)\s*\(|\bvu1_verify_run\s*\(', top), 'no VU1 interpreter fallback: no interpreter or verify mode can be selected in a product build')
    aot = body('void ps2_vu1_set_aot(')
    need('refused' not in aot and 'fast path' not in aot, 'no VU1 interpreter fallback: a missing or rejected native VU1 table stops the game')
```

---

*TNRP's Declassified Recomp Survival Guide*

# Parte II · Poner un juego en marcha

De un disco o una ROM a un núcleo nativo que combate, y luego a un núcleo rápido sin tirones por shaders.

---

<!-- Capítulo 3: Del disco al primer combate jugable -->

*Capítulo 3 · Nimbus Lifter*

# Del disco al primer combate jugable

Cómo un juego completamente nuevo pasa de una imagen de disco o un volcado de cartucho a un núcleo nativo que sostiene un combate real con el Nimbus Lifter: un solo lifter, cuatro front ends de consola: la ingesta, el ejecutable, la lista de importaciones y huecos, una elevación estricta, una compilación sometida a compuerta, el bucle de arrancar y cerrar huecos, las rutas de mando deterministas y las partidas guardadas de la primera ejecución. Cada paso nombra la herramienta que lo hace y el juego publicado que lo enseñó, en cuatro consolas y 24 ports nativos.

GameCube · PowerPC · Direct GX · Game Boy Advance · ARM/Thumb · PPU · PSP · Allegrex · GE · PlayStation 2 · EE + VU · GS · Ejemplos resueltos de ports publicados · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## La ruta y las reglas que nunca se doblan

Un juego nuevo casi nunca es un proyecto de investigación. Es la ruta que siguió el último juego de su consola, recorrida en orden, con las herramientas que ya existen. El orden es el mismo en todas las consolas; solo cambian las herramientas. Cuando se saltó el orden, un juego que arrancó en noventa minutos pasó las nueve horas siguientes sin producir nada que un jugador pudiera lanzar.

Toda la elevación la hace el **Nimbus Lifter**: un solo lifter con un front end por consola, cada uno en su propia carpeta: `tools/nimbus-lifter-gc` (PowerPC), `tools/nimbus-lifter-gba` (ARM/Thumb), `tools/nimbus-lifter-psp` (Allegrex) y `tools/nimbus-lifter-ps2` (EE, unidades vectoriales y procesador de E/S). Los front ends comparten las reglas de abajo y un único contrato de runtime; solo difieren en lo que necesitan el ejecutable y el hardware de cada consola.

Elige primero tu **juego modelo**: el juego publicado más reciente de la misma consola. Su archivo de ingesta, su comando de elevación y su registro de arranque son tu plantilla. Cada sección de abajo nombra el modelo que usamos.

*Figura 1 — Los ocho pasos de la puesta en marcha. Los pasos 1–4 solo leen el disco; no se eleva nada hasta que las herramientas responden la lista de huecos y las preguntas de medios.*

> Etiquetas del diagrama: LA RUTA DE PUESTA EN MARCHA · MISMO ORDEN EN CADA CONSOLA · 01 · INGESTA · ID, archivos, contenedores, · código fuera del ejecutable · 02 · EJECUTABLE · La forma exacta que toma · el lifter; tamaños y hashes · 03 · IMPORTACIONES Y HUECOS · Lo que el juego llama y el · host aún no responde · 04 · NECESIDAD DE MEDIOS · Códecs: los deciden herramientas · que leen código y datos, no nombres · 05 · ELEVACIÓN ESTRICTA · Sin soporte = elevación fallida; · dos, idénticas byte a byte · 06 · COMPILAR CON COMPUERTA · Núcleo dev; compuerta antes · y después; origen registrado · 07 · ARRANQUE Y HUECOS · Lee la parada, ciérrala, · repite; solo paradas ruidosas · 08 · PRIMER COMBATE + PARTIDAS · Minutos de combate, cero traps; · tarjeta vacía: guarda y recarga · Registro, filas de shader, paquetes HD, juego en línea y velocidad vienen tras el primer combate, en ese orden. Son otros capítulos.

> **Reglas que nunca se doblan**
>
> 1. **Nativo, sin emulación, sin intérprete.** El código del juego se eleva de antemano a C y se compila. Nunca hay un intérprete de respaldo en una compilación de producto. Un emulador puede ejecutarse como *oráculo de referencia* para comparar; su código nunca se publica.
> 2. **Una instrucción sin soporte es una elevación fallida, no un aviso.** El lifter se niega a emitir C cuando algo alcanzado es desconocido, y dos elevaciones de las mismas entradas deben ser idénticas byte a byte.
> 3. **Nunca inventes un éxito.** Una llamada, un código de error, una disposición de estructura o un comportamiento que no hayas observado es una parada ruidosa en el código. Los modos permisivos existen para sondeos y nunca se publican.
> 4. **Una llamada que solo hace el juego nuevo vive en la tabla propia del juego nuevo**, activada por su id de juego, para que los juegos publicados nunca pasen por ella.
> 5. **Los nombres salen solo de cabeceras con licencia permisiva y de las cadenas del propio ejecutable**, nunca de tablas GPL, y nunca se copia código fuente GPL.
> 6. **Los hechos los miden herramientas, no se leen a ojo.** Un códec, un contenedor, un tamaño de partida guardada o la base de un overlay los decide la herramienta que lee código y datos, nunca un nombre de archivo ni un recuento.
> 7. **Los datos del juego nunca entran en el árbol de código fuente.** Discos, ejecutables, C elevado, núcleos, partidas guardadas e imágenes viven en una carpeta de trabajo por juego; solo se confirman informes y tablas.

### El mapa de herramientas

| Paso | Nimbus Lifter · GC | Nimbus Lifter · GBA | Nimbus Lifter · PSP | Nimbus Lifter · PS2 |
|---|---|---|---|---|
| **Ingesta** | `new_port.sh` | `agb_intake.py` | `psp_intake.py` | `isomap.py` + el `intake.py` del juego |
| **Ejecutable** | `main.dol` (+ RELs); funciones mediante `recomp discover` | La propia ROM; copias en RAM mediante `agb_ram_copies.py` | `reference_boot.py` (BOOT a cero) o `prx_reloc.py` | ELF + `islands.py`, `mwo3.py`, `irxsplit.py` |
| **Lista de huecos** | Hardware, manejador 0xC00, microcódigo DSP, `dgx_game.py` | Servicios de BIOS, filas de dispositivos | `imports_report.py` → `HLE-GAPS.tsv` | Stubs de syscall frente al switch del kernel, servidores del IOP |
| **Elevación** | Emisión con `python3 -m recomp` + etapas de la cadena | `build_native_core.sh` | `nimbus-lifter-psp/lift.py` | `nimbus-lifter-ps2/lift.py --strict` |
| **Compilación + compuerta** | `build_c19_game.sh`, `dgx_gate.sh` | el mismo script (todas las plataformas) | `build_lifted.sh` | `build_lifted.sh` + `core_gate.py` |
| **Bucle de huecos** | Arranque headless (sin ventana), opciones de traza, `stage_ee.py` | `relift_native.sh` | `relift_loop.sh` + filas de `sys_ext` | Semillas + nueva elevación, `vu1native.py` |
| **Partidas guardadas** | Imagen de tarjeta de 16 Mbit | Fila EEPROM / SRAM / Flash | Carpeta `SAVEDATA` | Tarjeta en carpeta `port0/` |

*Sección 02 · GameCube*

## GameCube: del DOL a Direct GX

En GameCube, el SDK (SO, DVD, audio, mandos, GX) se *recompila con el juego*, no se importa. Así que la "lista de huecos" no es una lista de llamadas al sistema: es el hardware al que el host debe responder, el manejador de llamadas al sistema 0xC00 y el microcódigo DSP que sube el juego. El front end de GameCube del Nimbus Lifter descubre las funciones, emite C y construye el núcleo, y las etapas de su cadena reescriben el acceso al hardware, enganchan Direct GX y gestionan las interrupciones. Se demostró equivalente en nuestros tres ports de GameCube publicados; Budokai 2 fue el juego que hizo la cadena independiente del juego, y Budokai 1 fue el tercero en pasar por ella.

**1 · Ingesta.** ```bash
bash tools/nimbus-lifter-gc/bin/new_port.sh GAMEID DISC.iso
```

Lee el disco y no cambia nada. Escribe `INTAKE.txt` (id, título, número de archivos, tamaño y hash del DOL, cadenas del SDK, middleware, pistas del motor), `FILES.tsv`, `orig/main.dol` y un `GAME_PROFILE.md` a partir de la plantilla. **Tú completas** el perfil: RELs, mapa de símbolos, fecha del SDK, las palabras del manejador 0xC00, el microcódigo DSP, el PC del bucle de espera.

**2 · Descubre las funciones.** ```bash
python3 -m recomp discover --game GAMEID --dol orig/main.dol --out DISCOVERY [--truth MAP]
```

Lee el código del DOL e identifica cada rango de funciones; con un mapa conocido como `--truth`, informa de cuánto coincide el descubrimiento. Los nombres del SDK se copian por firma (`sig_name.py`) y el middleware se nombra a partir de sus propias cadenas de error (`strref_name.py`). Los módulos REL se elevan con `--rel FILE --rel-base N`.

**3 · La lista de huecos de GameCube.** ```bash
python3 tools/nimbus-lifter-gc/chain/dgx/dgx_game.py --dol MAIN.dol --symbols SYMBOLS.txt --out dgx.json
```

Demuestra palabra por palabra que la biblioteca GX del juego coincide con la que Direct GX ya engancha, o se detiene. Después haz coincidir el manejador 0xC00 (7 palabras en un SDK, 9 con dos nops en otros) y toma la huella del microcódigo DSP. **Tú escribes** `host.conf` (bucle de espera, byte de fotograma) y `chain.json` (los puntos de cesión del cambio de hilo).

**4 · Emite y construye.** ```bash
python3 -m recomp emit --game GAMEID --dol orig/main.dol --ranges RANGES --out TREE
python3 -m recomp build --tree TREE --out CORE --game GAMEID
```

La emisión eleva el DOL (o un REL enlazado) a C compilable; la construcción lo compila con el runtime de CPU propio y registra cada entrada. Luego, las etapas de la cadena en `tools/nimbus-lifter-gc/chain` aplican la reescritura MMIO-first guiada por un perfil de fallos, los hooks de Direct GX y las salidas por interrupción, y `build_c19_game.sh GAME OUT` produce la forma de publicación.

> **Direct GX: sin FIFO en tiempo de ejecución**
>
> La capa GX del juego entrega al renderizador compartido **registros tipados de 32 bytes** en un anillo; cada registro es un equivalente exacto de lo que habría llevado la FIFO. El renderizador de publicación se construye con el decodificador de FIFO excluido de la compilación. Antes de este cambio, decodificar la FIFO costaba el 14.5% del hilo de CPU. La compuerta es `bash tools/dgx/dgx_gate.sh RENDERER.so LABEL=CORE.so`; el `replay_gate.sh` propio del juego comprueba el hash de la RAM, cada punto de control, el digest de fotograma y **cero bytes de FIFO**.

### Arranca y cierra los huecos

Arranca headless durante un minuto con la traza de DVD activada. La fase 1 termina cuando no queda ninguna línea "no native code at"; la fase 2, cuando el arranque en frío, el título, los menús, el juego con entrada y un guardado y una carga en tarjeta funcionan sin ninguna línea "unimplemented instruction". Los eventos se programan en ciclos huésped (CPU de 486 MHz, relación de base de tiempo 12); las interrupciones se atienden solo en los límites de despacho, y los hilos huésped corren sobre fibras. El audio sigue siendo código huésped recompilado; el buzón DSP del host toma la huella del microcódigo subido y lo sirve desde una implementación compartida.

### Ejemplo resuelto: los juegos Budokai

| Dato | Budokai 2 (GZ3E70) | Budokai (GD7E70) |
|---|---|---|
| Archivos del disco · `main.dol` | 6,642 · 3,035,872 B | 5,272 · 2,307,104 B |
| Funciones encontradas / en el núcleo | 6,800 / 6,821 | 5,186 / 5,207 |
| Puntos de llamada · thunks | 55,882 · 3,281 | 46,668 · 2,392 |
| Qué enseñó | Un escáner heurístico dejó 111 funciones como 29 rangos de huecos → los rangos de funciones se descubren y se comprueban contra un mapa de verdad | 21,265,451 fallos de registro durante el arranque → etapa MMIO-first, 0 fallos; livelock por interrupción dentro de un bucle → etapa EE |
| Hito | Un primer núcleo rápido llegó a una batalla sin modificaciones el 2026-10-22; el port se encargó el 2026-10-28 y se publicó el 2026-11-01 | Tercer juego en pasar por la cadena; 437 nombres del SDK copiados por firma |

*Sección 03 · Game Boy Advance*

## Game Boy Advance: del cartucho al núcleo nativo

La ruta de GBA se apoya en un **oráculo**: un emulador con licencia MIT, fijado a un commit, que se ejecuta sin conexión para registrar cada instrucción que ejecuta el juego y comparar la RAM región por región. Nunca se publica. Los ports de GBA más recientes (las apps independientes de Sonic y Kirby) son el modelo; Sonic Advance tiene el registro más limpio desde el cartucho hasta el juego.

**1 · Ingesta.** ```bash
python3 tools/nimbus-lifter-gba/agb_intake.py ARCHIVE ROOT
```

Trata el archivo comprimido como no confiable, lee la ROM en memoria y escribe una copia de solo lectura más `INTAKE.txt`: hashes, cabecera y suma de comprobación, id, y cada cadena de biblioteca de guardado (`EEPROM_V`, `SRAM_V`, `FLASH*_V`) y de biblioteca de enlace con su desplazamiento. **No decide nada**: el chip de guardado se mide en el oráculo.

**2 · Registra las rutas en el oráculo.** ```bash
agb_step ROM SAVE SCRIPT OUTDIR --to FRAME [--from STATE] [--input2 SCRIPT2]
```

Empieza desde el estado de traspaso capturado de la BIOS real, nunca desde el estado de salto de intro de un emulador. `cov_trace` registra el inicio de cada instrucción; `agb_input_walk.py OUT.in --seed N` escribe entradas aleatorias, parecidas a las de un jugador, para alcanzar código que las rutas guionizadas no tocan. **Tú escribes** los scripts de las rutas.

**3 · Eleva y construye, en cada plataforma.** ```bash
bash tools/nimbus-lifter-gba/build_native_core.sh CONF OUTDIR [linux|windows|android]
```

Descubrimiento a partir de trazas, la lista aceptada, el recompilador ARM/Thumb, una división en unidades de compilación y una sola biblioteca compartida. Una instrucción sin soporte hace fallar la compilación. **Tú escribes** el CONF del juego: hash de la ROM, trazas, entradas, copias en RAM y claves como `LZ77_IMAGES` cuando el juego desempaqueta un segundo programa en la RAM.

**4 · Cierra los huecos automáticamente.** ```bash
bash tools/nimbus-lifter-gba/relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES]
```

Cada ronda construye el núcleo, lo ejecuta headless con los scripts del CONF y convierte cada parada "missing translation at ADDR" en una entrada. Se detiene ante código en RAM que ninguna línea de copia cubre, ante un fallo o después de ROUNDS rondas; nunca adivina.

> **Dispositivos, BIOS y partidas guardadas**
>
> Todos los dispositivos (reloj, LCD, bus, DMA, temporizadores, IRQ, enlace, EEPROM, respaldo de guardado) viven en un solo runtime, cada uno con su prueba de contrato; un juego nuevo normalmente no escribe código de dispositivos. La BIOS nunca se ejecuta: sus servicios están reimplementados, se les cobra tiempo según una tabla ajustada con el oráculo y son interrumpibles. El host captura la imagen en cada línea como tramos inmutables y el renderizador compartido los compone una vez. El chip de guardado se elige con una fila por juego; mide primero con `agb_backup_trace`, que registra cada acceso a la ventana de guardado y qué IDs de Flash acepta la biblioteca del juego.

### Ejemplo resuelto: Sonic Advance (ASOE78)

| Etapa | Qué pasó |
|---|---|
| **Ingesta** | 8,388,608 B, suma de comprobación de la cabecera OK; `FLASH_V126` y una biblioteca de enlace multijugador encontradas por desplazamiento |
| **Chip de guardado** | La biblioteca acepta tres IDs de Flash y rechaza tres; el ID decide la ruta de borrado, así que la fila responde con el que presenta el oráculo |
| **Ruta** | Un script desde la selección de idioma hasta el primer acto, ejecutado hasta el fotograma 7,000 (35,564 registros de traza) |
| **Primer núcleo** | 59,171 registros, 0 sin soporte; la primera parada, en el campo 7, fue un "missing translation" en un host sin dispositivo Flash |
| **Exactitud** | 7,000 fotogramas en nativo con 0 bytes de diferencia de RAM frente al oráculo cada 500 fotogramas, y una partida guardada idéntica |
| **Desde la app** | Juego en la primera zona desde la Biblioteca; partida guardada idéntica byte a byte a la del oráculo y leída de nuevo en un segundo inicio, unos 50 minutos después de la ingesta según las marcas de tiempo de los archivos |
| **Crecimiento** | 103,688 registros en el cuarto núcleo, después de añadir el Chao Garden desempaquetado en RAM y seis trazas de paseo aleatorio |

*Sección 04 · PSP*

## PSP: ISO, importaciones y la tabla propia del juego

La ruta de PSP es la más completa, con un comando para cada paso. El modelo es el port de PSP publicado más reciente, Bleach: Heat the Soul 7, que pasó de la ingesta a una ejecución que llegó a un combate en unos 66 minutos.

**1 · Ingesta.** ```bash
python3 -I tools/psp-intake/psp_intake.py GAME.iso OUTDIR
```

Escribe los descriptores de volumen, el árbol de archivos, `PARAM.SFO`, `UMD_DATA`, las cabeceras de los módulos y una comprobación de BOOT a cero, más `FILES.tsv` con hashes. **Tú escribes** `INTAKE.md`: comprueba que los ids del UMD y del disco coinciden, y registra la forma del ejecutable, los contenedores, los medios y los overlays.

**2 · El ejecutable.** ```bash
python3 tools/nimbus-lifter-psp/prx_reloc.py IN.prx OUT.elf --base 0x08804000
```

Un `BOOT.BIN` normal se reubica. Cuando es todo ceros, una captura de referencia produce el ejecutable descifrado: ejecútala dos veces y exige volcados idénticos byte a byte. **Tú escribes** una fila en la tabla de ingesta de ejecutables del host: tamaños y ambos hashes. Una fila con un hash todo a cero se rechaza.

**3 · Importaciones y la lista de huecos.** ```bash
python3 -I tools/nimbus-lifter-psp/imports_report.py EBOOT.bin OUTDIR PSPSDK_ROOT UOFW_ROOT
```

Escribe `IMPORTS.tsv` (biblioteca, NID, nombre, stub, puntos de llamada). **Tú escribes** `HLE-GAPS.tsv`: cada NID se busca en la capa de sistema y se clasifica en "no forma parte de un port nativo" (respondido "no disponible") y "necesario para jugar".

**4 · Necesidad de medios, luego la elevación.** Una herramienta de necesidad de medios decide si el juego necesita el componente de audio que se construye por separado. Un "sí" necesita pruebas en el código *y* pruebas en los datos, y la herramienta busca dentro de los archivos comprimidos. Después registra el juego en `games.py`, crea un archivo de semillas vacío y eleva con `lift.py --main ... --imports-tsv ... --game-id ID --seeds ...`. Un `unsupported.json` no vacío significa que no hay C.

```bash
NIMBUS_PSP_INCLUDE=runtime/nimbus-cpu-psp/include GAME_ID=ID tools/nimbus-lifter-psp/build_lifted.sh LIFT/split -O1 CORE
GAME_ID=ID LIFT_ARGS="--main ... --imports-tsv ..." tools/nimbus-lifter-psp/relift_loop.sh WORKDIR
```

> **La tabla propia del juego**
>
> Las llamadas que solo importa el juego nuevo van en una tabla nueva `sys_ext<version>.c`, registrada tras una comprobación de id de juego en una sola línea, para que los juegos anteriores nunca lleguen a ella. Bleach necesitó 15 filas; la tabla completa se imprime en la Sección 10. Cada cambio en el código compartido se anota con el archivo, qué cambió y por qué los juegos publicados siguen por la misma ruta; y después se juegan los juegos publicados a través del lanzador para demostrarlo.

### Ejemplo resuelto: Bleach (NPHG00087)

| Dato | Valor |
|---|---|
| Disco | 559,153,152 B, 1,012 archivos; `BOOT.BIN` todo a cero → dos capturas de referencia de 25 segundos dieron el mismo ejecutable de 2,314,320 B |
| Importaciones | 39 bibliotecas, 348 funciones (310 con nombre, 38 desconocidas); 254 respondidas, 94 ausentes |
| Primera elevación | 7,724 funciones, nada sin soporte, sin necesidad de semillas |
| Necesidad de medios | "No": las 47 pistas de música usan el formato antiguo y simple |
| Cronología | Ingesta 16:22 · primer arranque nativo hasta los logotipos 16:38 · título y menús 16:54 · ejecución que llega al combate 17:28 |
| Prueba de combate | 18,000 campos (300.3 s de tiempo de juego), 0 importaciones sin implementar, 25,272,318 dibujados con 0 sin soporte |

*Sección 05 · PlayStation 2*

## PlayStation 2: ELF, islas, VU1 y la compuerta del núcleo

La PS2 es la que tiene más piezas móviles: la CPU principal, dos unidades vectoriales, el sintetizador gráfico y un procesador de E/S que ejecuta sus propios módulos. Cada programa de unidad vectorial se convierte de antemano en C nativo, y una compuerta se niega a compilar un núcleo que no siga a los juegos publicados. El modelo es Yu Yu Hakusho Forever, el port de PS2 más reciente.

**1 · Ingesta: disco, ELF, islas, módulos.** ```bash
python3 -I tools/un5/isomap.py GAME.iso OUT/iso --extract OUT/files
python3 -I tools/nimbus-lifter-ps2/islands.py ELF --text LO:HI
```

Mapea cada sector y luego clasifica el código que queda fuera del rango de texto: las islas que se ejecutan en su sitio se elevan con `--code`; el código que el juego copia a otra parte, no. Los overlays pasan por `mwo3.py` y los módulos de E/S empaquetados por `irxsplit.py`.

**2 · Syscalls y la lista de huecos.** Lista los stubs de syscall y compáralos con el switch del kernel y con los servidores de E/S que responde el host. La E/S en modo kernel aparece como puntos `lui 0xB000`, que significan `--io-kseg1`. **Tú escribes** las notas de huecos y cualquier fila opcional solo para este juego.

**3 · Elevación estricta.** ```bash
python3 -I tools/nimbus-lifter-ps2/lift.py --elf ELF --seeds SEEDS.tsv --out LIFT --game-id ID --code LO:HI --strict [--io-kseg1] [--overlay FILE:BASE:END]
```

`--strict` convierte cualquier instrucción desconocida en código alcanzado en una elevación fallida; el lifter se vuelve a ejecutar a sí mismo con una semilla de hash fija para que dos elevaciones sean idénticas byte a byte. Cada trap "no entry" en tiempo de ejecución significa: añade una semilla y vuelve a elevar.

**4 · Compilación sometida a compuerta.** ```bash
NIMBUS_PS2_INCLUDE=runtime/nimbus-cpu-ps2/include SONAME=libID.so bash tools/nimbus-lifter-ps2/build_lifted.sh LIFT -O2 OUT
```

La compuerta del núcleo se ejecuta antes de compilar (cada bloque de subida de unidad vectorial cubierto, la ruta GIF en bruto presente, ningún `vu1_aot.c`, `-ffp-contract=off`) y después de enlazar (ningún símbolo de intérprete; el núcleo lanza programas VU1 nativos). Si falla, el núcleo se borra.

> **Programas de unidad vectorial: C nativo, descubierto estáticamente**
>
> Encuentra las cadenas de subida en el ELF (`elfmpg.py`), construye la cobertura estática (`mkstatic_entries.py`) y genera C con `vu1native.py --dump DIR --out LIFT --efu-zero --own-entries --carry` (el modo micro de VU0 añade `--vu0`). Los destinos de salto salen de `vu1jrscan.sh`, nunca a mano. Un programa sin compilar es un trap ruidoso en tiempo de ejecución. `vu1diff.sh` compara contra el modelo exacto; añadir etiquetas de entrada a un programa ya probado volvió a segmentar una vez su temporización; de ahí `--baseline`.

### Ejemplo resuelto: Yu Yu Hakusho Forever (SLPS-25499)

| Dato | Valor |
|---|---|
| Disco | 98 archivos; ELF principal de 2,213,936 B, sin overlays; 15 módulos de E/S, cinco idénticos byte a byte a los de Ultimate Ninja 5 |
| Censo | 442,660 instrucciones, 0 desconocidas; 7,013 funciones; 168 stubs de syscall; dos islas: un parche del kernel (no elevado) y una tabla de inicializadores estáticos de 159 entradas (elevada) |
| Primera elevación | 8,013 funciones, 461,694 instrucciones, 45,231 entradas de despacho, 0 sin soporte; segunda elevación idéntica byte a byte |
| Unidades vectoriales | 20 cadenas de subida; en la candidata final, 1,590 de 1,590 programas VU1 y 3 de 3 programas VU0 vinculados, 0 fallos de búsqueda |
| Hardware nuevo | La FIFO de memoria del controlador DMA; VU0 ejecutado en el modo de coma flotante de VU como fila por juego |
| Mañana de la puesta en marcha | Un núcleo de desarrollo cargó el estado de selección de personaje con 0 traps a las 08:30; la primera partida en línea a través del lanzador fue hacia las 12:17 del mismo día |

*Sección 06 · Ejecuciones repetibles*

## Rutas de mando, estados guardados y determinismo

Una puesta en marcha es un bucle de la misma ejecución, muchas veces. Una **ruta de mando** juega desde el arranque hasta el combate sin manos; un **estado guardado** se salta los minutos previos; un **digest** demuestra que dos ejecuciones hicieron lo mismo. Cada host lee un formato de script sencillo.

| Consola | Formato de script | Ejemplo |
|---|---|---|
| [PS2] | `<frame> <buttons hex, active-low> [LX LY RX RY]`; una línea se aplica desde su fotograma en adelante; 80 en el analógico es el centro | `900 ffbf` (Cross) · `906 ffff` (soltar) |
| [PSP] | `FIELD BUTTONS [FIELDS_HELD=6] [LX LY]`; nombres o hex; `+N` es relativo | `1200 START` |
| [GameCube] | `--input "9:A,12:A,25:START"` en línea, en segundos emulados; rangos como `a-b:BTN` | `--input "9:A,25:START"` |
| [GBA] | `FROM TO KEYS`, fotogramas inclusivos, teclas unidas con `+` | `1000 1005 START` |

En PS2, un botón pulsado es un bit a 0: START `0800`, CROSS `0040`, CIRCLE `0020`, DOWN `4000`. Las rutas se pueden grabar jugando en vivo en una compilación de desarrollo y se reproducen campo a campo desde el arranque. Tras cargar un estado, el host se salta las líneas ya aplicadas, así que un mismo script sirve tanto para una ejecución desde el arranque como para una desde un estado.

### Los cuatro comandos de toda puesta en marcha

```bash
# boot headless for N frames with a route, a fresh card and digests
nimbushost-ps2 --iso GAME.iso --core libGAME.so --memcard run1/mc --pad-script route.pad --no-live-pad --frames 6300 --digest-every 1500

# save a state at frame 6000 (only at a main-loop boundary; it retries for up to 600 frames, then fails loudly)
nimbushost-ps2 ... --save-state f6000.nps2 --save-state-at 6000

# load it and run to an absolute frame
nimbushost-ps2 ... --load-state f6000.nps2 --frames 6120

# determinism: two runs, each with its own empty card, must print the same frame lines
diff <(grep '^frame ' a/out.txt | sed -E 's/ t=[0-9.]+s//') <(grep '^frame ' b/out.txt | sed -E 's/ t=[0-9.]+s//')
```

Una línea de fotograma lleva el hash de la RAM, el scratchpad, el estado de las unidades vectoriales, los recuentos de dibujados y de transferencias, y el recuento de traps. El host de PSP imprime un digest final y necesita `--rtc-base fixed`, porque su reloj por defecto es el reloj de pared. Los hosts de publicación rechazan de plano las opciones de prueba.

> **Los estados viejos arrastran fallos viejos**
>
> Un estado capturado con un núcleo anterior reproduce la memoria de ese núcleo. En la comprobación final, regenera cada estado desde el arranque con el host y el núcleo exactos que se están probando, y di en el informe si una ejecución empezó desde el arranque o desde un estado.

*Sección 07 · Prueba*

## Qué cuenta como primer combate y partidas guardadas de la primera ejecución

**Un primer combate es.** - un combate real, no un menú, un logotipo ni una demo del modo attract;
- sostenido durante minutos y detenido limpiamente;
- cero importaciones sin implementar y cero dibujados sin soporte en el informe;
- mirado: una persona confirma que la imagen es un combate 3D real antes de que la compuerta lo registre;
- por último, iniciado a través del lanzador real en la compilación real; las ejecuciones headless son solo comprobaciones de desarrollo.

**Partidas guardadas de la primera ejecución.** 1. Empieza con una tarjeta vacía.
2. Juega hasta que el juego escriba su partida guardada.
3. Un segundo inicio debe cargarla.
4. Solo entonces prueba una partida guardada suministrada, y mídela primero.

Un servicio de guardado copia lo que cabe y devuelve éxito, así que un archivo equivocado parece una carga. La partida guardada suministrada de Bleach tenía 147,472 B con 7.999 bits por byte: una partida guardada de consola cifrada. La partida guardada propia del juego tenía 147,456 B y se volvió a cargar.

| Consola | Medio de guardado que el host da al juego |
|---|---|
| [GameCube] | Una imagen de tarjeta en bruto de 16 Mbit al nivel de bytes de la interfaz de tarjeta; una tarjeta por juego |
| [GBA] | El guardado con batería del chip y el tamaño exactos, elegido por una fila por juego (EEPROM, SRAM o Flash con su ID) |
| [PSP] | Una carpeta `SAVEDATA/<ID>/<slot>/`; se rechaza una carpeta que solo contiene un archivo de parámetros cifrado |
| [PS2] | Una tarjeta en carpeta con `port0/`; una carpeta semilla con exactamente el mismo nombre que la partida guardada real se copia dentro, salvo que la tarjeta ya la contenga |

La compuerta de combate de PS2 ata todo esto a un solo núcleo: registra el hash del núcleo, rechaza una ejecución con cualquier trap o parada ruidosa, rechaza una carpeta de guardado que no sea la real del juego y necesita un `fight.ok` que solo se escribe después de que alguien haya mirado el combate. Se imprime en la Sección 10.

*Sección 08 · Manual de supervivencia*

## Trampas que costaron horas reales

Cada línea de abajo ocurrió en un port publicado. La solución es la regla que seguimos ahora.

- **1. Un códec decidido a partir de un recuento de archivos** *(PSP · Bleach)* Se interpretaron 47 pistas de música como el formato de audio más nuevo y se tomó una decisión con eso; la herramienta de necesidad indicó el formato simple 45 minutos después. Pregunta a la herramienta, que lee tanto el código como los datos.

- **2. La herramienta de necesidad nunca miraba dentro de los archivos comprimidos** *(PSP · Gundam)* Las cinemáticas estaban dentro de un archivo comprimido, así que el juego se publicó sin su componente de sonido y las compilaciones de escritorio se detenían al empezar una cinemática. Ahora la herramienta examina cada archivo.

- **3. Una partida guardada cifrada contó como cargada** *(PSP · Bleach)* El servicio copió lo que cabía y devolvió éxito. Mide primero el tamaño y la entropía; crea la partida guardada provista jugando.

- **4. Una regla compartida rompió cuatro juegos anteriores** *(PSP · Gundam)* Una barrera de precarga de paquete completo cerraba los juegos de PSP anteriores cuando se enlazaban sus paquetes. El comportamiento nuevo se selecciona en un solo lugar por id de juego, y los juegos publicados se juegan después de cada cambio compartido.

- **5. La elevación se quedó sin memoria** *(PSP · Gundam)* 56,771 funciones no cabían en unos 8 GB. `lift.py --stream-emit` escribe el C a través de un spool en disco; la salida sigue siendo idéntica byte a byte.

- **6. Una interrupción habilitada dentro de un bucle nunca se atendía** *(GameCube · Budokai)* El bucle de audio volvía a habilitar las interrupciones a mitad de cada tramo, cada tramo terminaba con ellas deshabilitadas y el juego entraba en livelock. La etapa EE sale al despachador cuando hay una interrupción pendiente.

- **7. Veintiún millones de fallos de registro en el arranque** *(GameCube · Budokai)* Se llegaba a los registros de hardware por la ruta de fallos. Un perfil de fallos guía la etapa MMIO-first, hasta llegar a cero fallos.

- **8. Rangos de huecos a los que ninguna pasada podía apuntar** *(GameCube · Budokai 2)* Un escáner heurístico fusionó 111 funciones en 29 bloques. Ahora el descubrimiento encuentra cada rango e informa de su coincidencia con un mapa de verdad.

- **9. Una disposición de estado guardado desplazada 0x60 bytes** *(GameCube · los tres)* Una definición tentativa movió una sección; las reproducciones divergieron en 870 de 6,912 fotogramas y la compuerta no lo detectó porque probaba el binario antiguo. Ahora se ejecuta una comprobación de disposición, y la compuerta apunta al binario que se está probando.

- **10. Arrancar desde el estado de salto de intro de un emulador** *(GBA · Supersonic Warriors)* Un registro DMA quedó activado, la tabla de interrupciones seguía vacía en el primer VBlank y el juego saltó a la dirección 0. Captura el estado de traspaso real.

- **11. Un segundo programa desempaquetado en RAM** *(GBA · Sonic Advance)* Tiny Chao Garden se descomprime en la RAM y reutiliza las direcciones del juego principal, así que el descubrimiento lo interpretó mal. Decláralo con `LZ77_IMAGES` y comprueba la semilla.

- **12. Las rutas guionizadas no alcanzan todo el código** *(GBA · Kirby)* Código de menú al que solo se llegaba jugando a mano detuvo el núcleo. Las semillas de paseo aleatorio de `agb_input_walk.py` lo encuentran antes que los jugadores.

- **13. El tamaño de guardado del encargo estaba mal** *(GBA · Supersonic Warriors)* La EEPROM era de 512 bytes, no de 8 KB, y cada bloque se almacena invertido. Mide el chip en el oráculo.

- **14. Pantalla negra: las escrituras al temporizador iban a la RAM** *(PS2 · Ultimate Ninja 5)* El temporizador 2 se escribía a través del espejo del segmento del kernel, así que el planificador esperaba para siempre. `--io-kseg1`; el siguiente juego lo reutilizó desde la ingesta.

- **15. Destinos de salto redescubiertos a lo largo de seis recompilaciones** *(PS2 · Yu Yu Hakusho)* Un intento nocturno depuró los bloqueos de las unidades vectoriales uno por uno y se revirtió. `vu1jrscan.sh` los encuentra todos en una sola pasada, y los indicadores de temporización del juego modelo van primero.

- **16. "Cero traps" de una ejecución que nunca llegó a un combate** *(PS2 · 1.8)* La carpeta de guardado tenía el nombre equivocado, así que la ruta nunca salió de los menús. Ahora la compuerta de combate rechaza cualquier carpeta que no sea la partida guardada real del juego.

*Sección 09 · Trae tu propio lifter*

## Lo que puedes copiar ya mismo

A los scripts de ingesta, las reproducciones deterministas de scripts de mando, los bucles automáticos de nueva elevación, las tablas HLE aisladas por juego y las compuertas binarias (`core_gate.py` / `fight_gate.py`) no les importa qué lifter emitió el C. Podrías envolver un lifter de código abierto como PS2Recomp, N64Recomp o XenonRecomp en exactamente las mismas salvaguardas y evitarte de inmediato el 90% de los quebraderos de cabeza habituales de una puesta en marcha.

**Ingesta antes de elevar nada.** `new_port.sh`, `agb_intake.py`, `psp_intake.py` y el patrón de ingesta de PS2 leen el disco o el cartucho, calculan su hash, listan cada archivo y contenedor, y no deciden nada. Apúntalos primero a tu juego; solo leen.

**Reproducciones deterministas de scripts de mando.** Un archivo de ruta, un estado guardado en un fotograma fijo y un digest por fotograma. Dos ejecuciones con tarjetas nuevas deben imprimir las mismas líneas de fotograma; cuando no es así, tu lifter o tu runtime tiene un fallo no determinista, y sabes en qué fotograma empezó.

**Bucles automáticos de nueva elevación.** `relift_native.sh` y `relift_loop.sh` convierten cada parada "missing translation" o "no entry" en una semilla nueva y vuelven a elevar, y se detienen ante cualquier cosa que no puedan explicar. Cualquier lifter que acepte puntos de entrada adicionales encaja en este bucle.

**Tablas HLE aisladas por juego.** Las llamadas que solo hace el juego nuevo van en su propia tabla, registrada tras su id de juego en una sola línea (`sys_ext23.c` y su registro). Tus juegos publicados nunca pasan por las respuestas de un juego nuevo.

**Compuertas binarias.** `core_gate.py` se niega a compilar un núcleo que rompa las reglas antes y después de enlazar: cada bloque de unidad vectorial cubierto, ningún símbolo de intérprete. `fight_gate.py` vincula una prueba de combate (cero traps, la partida guardada real del juego, un combate que alguien miró) al hash exacto del núcleo.

**Lo que todavía aportas tú.** El lifter en sí, un runtime que responda al hardware de tu consola y la ruta del renderizador. Las salvaguardas de arriba te dicen, pronto y de forma ruidosa, dónde falla cada una de esas piezas.

*Sección 10 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea, en el orden de la ruta)

Cada listado es un archivo completo del Nimbus Lifter tal como lo usan los ports publicados, salvo el extracto del script de mando, que son tres funciones completas del host de PS2. Se acortaron los comentarios que nombraban a revisores internos o carpetas de trabajo; no se cambió ninguna línea de código. Las rutas son relativas a la carpeta de la herramienta o al árbol de código fuente.

**Listado — 1. tools/nimbus-lifter-gc/recomp/frontend/rel.py — El lector de módulos REL** (Python 3 · 131 líneas)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""REL versions 1..3, based on the public WiiBrew-linked REL format.

Parsing and linking are separate. Relocation is transactional: an invalid import
or patch leaves every input module untouched.
"""
from dataclasses import dataclass
import struct
from .dol import Image,Section

def align(value,boundary):
    if boundary<=0 or boundary&(boundary-1):raise ValueError('REL alignment must be a power of two')
    return (value+boundary-1)&-boundary

@dataclass(frozen=True)
class Module:
    identifier: int
    version: int
    sections: tuple[Section,...]
    imports: tuple[tuple[int,tuple],...]
    prolog: int
    epilog: int
    unresolved: int
    base: int
    end: int

    def image(self):return Image(tuple(s for s in self.sections if s.data),self.prolog)

def load(data,base):
    if len(data)<0x40:raise ValueError('truncated REL header')
    identifier,_,_,count,table,_,_,version,bss_size,rel_offset,imports,import_size=struct.unpack_from('>12I',data)
    header={1:0x40,2:0x48,3:0x4C}.get(version)
    if header is None or len(data)<header or not identifier:raise ValueError('invalid REL version or module id')
    alignment,bss_align=struct.unpack_from('>2I',data,0x40) if version>=2 else (32,32)
    if align(base,alignment)!=base or base<0 or base+len(data)>1<<32:raise ValueError('invalid REL base')
    if table<header or table+8*count>len(data):raise ValueError('invalid REL section table')
    if import_size%8 or imports+import_size>len(data) or import_size and imports<header:raise ValueError('invalid REL import table')
    sections=[];extent=base+len(data);bss_total=0;file_intervals=[]
    for index in range(count):
        packed,size=struct.unpack_from('>2I',data,table+index*8)
        offset=packed&~1;executable=bool(packed&1)
        if not size:sections.append(Section(index,0,b'',executable,offset));continue
        if offset:
            if offset<header or offset+size>len(data):raise ValueError('REL section outside file')
            if any(offset<b and a<offset+size for a,b in file_intervals):raise ValueError('overlapping REL sections')
            file_intervals.append((offset,offset+size));address=base+offset;body=data[offset:offset+size]
        else:
            bss_total+=size
            if bss_total>bss_size:raise ValueError('REL BSS sections exceed header size')
            address=align(extent,bss_align);extent=address+size
            if extent>1<<32:raise ValueError('REL BSS address overflow')
            body=bytes(size)
        if executable and (address|size)&3:raise ValueError('unaligned REL code')
        sections.append(Section(index,address,body,executable,offset))
    if bss_total!=bss_size:raise ValueError('REL BSS size mismatch')
    entry=[]
    for j in range(3):
        index=data[0x30+j];offset=struct.unpack_from('>I',data,0x34+j*4)[0]
        if not index:entry.append(0);continue
        if index>=count or offset>=len(sections[index].data):raise ValueError('invalid REL entry point')
        entry.append(sections[index].address+offset)
    streams=[];seen=set()
    for position in range(imports,imports+import_size,8):
        module,stream=struct.unpack_from('>2I',data,position)
        if module in seen:raise ValueError('duplicate REL import')
        seen.add(module)
        if stream<rel_offset or stream<header:raise ValueError('invalid REL relocation stream')
        rows=[]
        while True:
            if stream+8>len(data):raise ValueError('unterminated REL relocations')
            row=struct.unpack_from('>HBBI',data,stream);stream+=8
            rows.append(row)
            if row[1]==203:break
        streams.append((module,tuple(rows)))
    return Module(identifier,version,tuple(sections),tuple(streams),*entry,base,extent)

def patch(buffer,offset,kind,target,place):
    if not 0<=target<1<<32:raise ValueError('REL target address overflow')
    width=2 if kind in (3,4,5,6) else 4
    if offset<0 or offset+width>len(buffer) or offset&(width-1):raise ValueError('REL patch out of bounds or unaligned')
    if kind==1:value=target
    elif kind in (3,4,5,6):
        if kind==3 and target>65535:raise ValueError('ADDR16 overflow')
        value=(target if kind in (3,4) else target>>16 if kind==5 else (target+0x8000)>>16)&65535
    elif kind in (2,7,8,9,10,11,12,13):
        relative=kind>=10
        displacement=target-place if relative else target
        displacement=(displacement+(1<<31))%(1<<32)-(1<<31)
        bits=26 if kind in (2,10) else 16
        if displacement&3 or not -(1<<(bits-1))<=displacement<(1<<(bits-1)):
            raise ValueError('REL branch relocation overflow or misalignment')
        mask=((1<<bits)-1)&~3
        previous=int.from_bytes(buffer[offset:offset+4],'big')
        value=(previous&~mask)|(displacement&mask)
        if kind in (8,9,12,13):
            prediction=(kind in (8,12)) != (displacement<0)
            value=(value&~0x200000)|(0x200000 if prediction else 0)
    else:raise ValueError(f'unsupported REL relocation {kind}')
    buffer[offset:offset+width]=value.to_bytes(width,'big')

def link(module,modules=()):
    peers={module.identifier:module}
    for other in modules:
        if other.identifier in peers:raise ValueError('duplicate REL module identifier')
        peers[other.identifier]=other
    bodies=[bytearray(s.data) for s in module.sections]
    for identifier,rows in module.imports:
        if identifier and identifier not in peers:raise ValueError(f'unresolved REL import {identifier}')
        section=None;offset=0
        for delta,kind,index,addend in rows:
            if kind==203:break
            if kind==202:
                if index>=len(bodies) or not bodies[index]:raise ValueError('invalid REL patch section')
                section=index;offset=0;continue
            offset+=delta
            if kind in (0,201):continue
            if section is None:raise ValueError('REL patch before SECTION')
            target=addend
            if identifier:
                sections=peers[identifier].sections
                if index>=len(sections) or not sections[index].data or addend>len(sections[index].data):
                    raise ValueError('invalid REL symbol section or offset')
                target+=sections[index].address
            patch(bodies[section],offset,kind,target,module.sections[section].address+offset)
    sections=tuple(Section(s.index,s.address,bytes(bodies[s.index]),s.executable,s.offset) for s in module.sections)
    return Module(module.identifier,module.version,sections,module.imports,module.prolog,module.epilog,module.unresolved,module.base,module.end)
```

**Listado — 2. tools/nimbus-lifter-gc/recomp/frontend/dol.py — El lector de DOL** (Python 3 · 67 líneas)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""DOL container, from the public WiiBrew format description (DL-1)."""
from dataclasses import dataclass
import struct

@dataclass(frozen=True)
class Section:
    index: int
    address: int
    data: bytes
    executable: bool
    offset: int = 0

    @property
    def end(self):
        return self.address + len(self.data)

@dataclass(frozen=True)
class Image:
    sections: tuple[Section, ...]
    entry: int
    bss_address: int = 0
    bss_size: int = 0

    def read(self, address, size):
        for section in self.sections:
            if section.address <= address and address + size <= section.end:
                start = address - section.address
                return section.data[start:start + size]
        raise ValueError(f"unmapped image range {address:08X}+{size:X}")

    @property
    def text(self):
        return tuple(s for s in self.sections if s.executable)

def load(data: bytes) -> Image:
    if len(data) < 256:
        raise ValueError("truncated DOL header")
    fields = struct.unpack_from(">57I", data)
    sections = []
    intervals = []
    for index in range(18):
        offset, address, size = fields[index], fields[18 + index], fields[36 + index]
        if not size:
            continue
        if offset < 256 or offset + size > len(data):
            raise ValueError(f"DOL section {index}: invalid file bounds")
        if address + size > 1 << 32:
            raise ValueError(f"DOL section {index}: address overflow")
        if index < 7 and (address | size) & 3:
            raise ValueError(f"DOL text {index}: unaligned code")
        if any(address < s.end and s.address < address + size for s in sections):
            raise ValueError("overlapping DOL virtual sections")
        if any(offset < b and a < offset + size for a, b in intervals):
            raise ValueError("overlapping DOL file sections")
        intervals.append((offset, offset + size))
        sections.append(Section(index, address, data[offset:offset + size], index < 7, offset))
    bss, bss_size, entry = fields[54:57]
    if bss + bss_size > 1 << 32:
        raise ValueError("DOL BSS address overflow")
    # BSS can cover holes between initialised sections; do not reject that layout.
    if not any(s.executable and s.address <= entry < s.end and not entry & 3 for s in sections):
        raise ValueError("DOL entry is outside executable sections")
    return Image(tuple(sorted(sections, key=lambda s: s.address)), entry, bss, bss_size)
```

**Listado — 3. tools/nimbus-lifter-gc/chain/stage_ee.py — Salir al despachador ante una interrupción pendiente** (Python 3 · 68 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""stage_ee.py SRC_TREE DST_TREE PLAN_IN PLAN_OUT: kit/chain's interrupt-enable step, for every game built from now on
(owner 2026-10-29: game-agnostic, no band-aids; existing cores - Sagas C19B, Budokai 2 c19r1-bolt - stay as they are).

On hardware an mtmsr that sets MSR[EE] while an external or decrementer interrupt is pending takes it at once. The
host (host-n6/nimbus-host-ee) only checks between dispatches, so a loop whose slices always end with EE off (Budokai 1's
audio middleware's ARAM ring: OSDisableInterrupts / count / OSRestoreInterrupts) never took it. Cores built with this step export
`nimbus_irq_pending`, which the host keeps = (PI cause & mask) || decrementer pending, and leave to the dispatcher right
after such an mtmsr (ctx->pc = the next instruction), where the host takes the interrupt.

Per function file with an mtmsr (`// ADDR: mtmsr` then `ctx->msr = ...;`):
  - the plain body (func_X_orig, no register caching, ctx->downcount live) gets after each mtmsr
      if (nimbus_irq_pending && (ctx->msr & 0x8000u)) { ctx->pc = NEXT; return; }
  - the optimised wrapper (func_X: cached registers, local downcount) runs func_X_orig instead, so no cached value is
    lost on that exit (these are the SDK's interrupt enable/disable/restore functions and exception paths: small).
  - callers see a call that did not return straight and leave to the dispatcher by their own existing path.
DST_TREE is a copy of SRC_TREE with its own paths; PLAN_OUT is PLAN_IN on DST_TREE. Exit 1 on any site it cannot place."""
import json, re, shutil, sys
from pathlib import Path

src, dst, plan_in, plan_out = (Path(a).resolve() for a in sys.argv[1:5])
if dst.exists():
    sys.exit(f'{dst} exists')
shutil.copytree(src, dst, symlinks=True)
S, D = str(src) + '/', str(dst) + '/'
for p in dst.rglob('*'):  # the copy's own paths (unity batches include funcs/ by absolute path)
    if p.is_file() and not p.is_symlink() and p.suffix in ('.c', '.h', '.json', '.tsv', '.txt'):
        t = p.read_text(errors='surrogateescape')
        if S in t:
            p.write_text(t.replace(S, D), errors='surrogateescape')

MT = re.compile(r'^\s*// ([0-9A-F]{8}): mtmsr\b')
SET = re.compile(r'^(\s*)ctx->msr = [^;]+;\s*$')
LABEL = re.compile(r'^label_([0-9A-F]{8}):')
files = sorted(f for f in (dst / 'funcs').glob('func_*.c') if 'ctx->msr = ' in f.read_text())
sites = 0; defined = False; report = []
for f in files:
    name = f.stem; L = f.read_text().split('\n')
    o0 = next((i for i, l in enumerate(L) if re.match(rf'static .*void {name}_orig\(CPUState\* ctx\) {{$', l)), None)
    w0 = next((i for i, l in enumerate(L) if l == f'void {name}(CPUState* ctx) {{'), None)
    if o0 is None or w0 is None or not o0 < w0:
        sys.exit(f'{f.name}: no {name}_orig before {name}: layout not handled')
    out = []; n = 0
    for i, l in enumerate(L):
        out.append(l)
        if o0 < i < w0 and SET.match(l) and i > 0 and MT.match(L[i - 1]):
            nxt = next((LABEL.match(x).group(1) for x in L[i + 1:w0] if LABEL.match(x)), None)
            if nxt is None:
                sys.exit(f'{f.name}:{i + 1}: no instruction after the mtmsr')
            out.append(f'{SET.match(l).group(1)}if (nimbus_irq_pending && (ctx->msr & 0x8000u)) {{ ctx->pc = 0x{nxt}u; return; }}   /* ee */')
            n += 1
        if i == w0:
            out.append(f'    {{ {name}_orig(ctx); return; }}   /* ee: this function has an mtmsr - the plain body, which can leave there */')
    mt_total = sum(1 for i, l in enumerate(L) if o0 < i < w0 and SET.match(l))
    if n == 0 or n != mt_total:
        sys.exit(f'{f.name}: {n} of {mt_total} mtmsr sites placed')
    inc = max(i for i, l in enumerate(out[:20]) if l.startswith('#include'))
    decl = 'volatile int nimbus_irq_pending = 0;   /* ee: kept by the host (nimbus-host-ee) */' if not defined else 'extern volatile int nimbus_irq_pending;'
    defined = True
    out.insert(inc + 1, decl)
    f.write_text('\n'.join(out)); sites += n; report.append(f'{name}\t{n}')

plan = json.loads(plan_in.read_text()); t = json.dumps(plan).replace(S, D).replace('"' + str(src) + '"', '"' + str(dst) + '"')
plan = json.loads(t); plan['tree_id'] = plan.get('tree_id', '') + '-ee'
plan_out.parent.mkdir(parents=True, exist_ok=True); plan_out.write_text(json.dumps(plan, indent=1) + '\n')
(dst / 'EE_SITES.tsv').write_text('function\tmtmsr sites\n' + '\n'.join(report) + '\n')
print(f'stage_ee: {len(files)} functions, {sites} mtmsr sites -> {dst}; plan {plan_out}')
```

**Listado — 4. tools/nimbus-lifter-gba/agb_intake.py — Ingesta de cartuchos no confiables** (Python 3 · 166 líneas)

```python
#!/usr/bin/env python3
"""GBA cartridge intake: the INTAKE.txt facts of a new game, from the ROM itself.

  agb_intake.py ARCHIVE ROOT [--by NAME] [--note TEXT]   write ROOT/<ID>/intake/{ARCHIVE copy, x/rom.gba, INTAKE.txt}
  agb_intake.py ARCHIVE --print                           the same facts on stdout, nothing written

ARCHIVE is a .zip holding exactly one .gba, or a bare .gba. The archive is untrusted: member names are checked (no folders, no
'..', one .gba only, at most 32 MiB), the ROM is read into memory and written by this tool into a fresh x/ folder; nothing is
extracted by the zip library. 7z and rar are refused (unpack them by hand into an empty folder and pass the .gba).

Facts, and only facts: size, sha256, sha1, crc32; the header (title, game code, maker, version, the fixed 0x96 byte, the header
checksum against the computed one); the destination letter of the game code (4th character) as printed, with the usual letter table;
every save-library string (EEPROM_V, SRAM_V, SRAM_F_V, FLASH_V, FLASH512_V, FLASH1M_V) and link-library string (MultiSio*,
MultiBoot*, RFU*; an RFU match without 'RFU_' is printed as possibly data) with its offset; every embedded cartridge header (a copy of the ROM's own
logo bytes at +4 of a 4-aligned offset other than 0: its game code, maker and the word at +0xC0, which is the multiboot entry of a
single-pak download image; the review on B8KE01). No save size, link mode or region decision is made here: the chip size is measured on the oracle
(consoles/gba.md 13.2) and the game decides its link modes. Nimbus id = game code + maker (AZLE + 01 -> AZLE01).

Taught by AZLE01 and BZME01 (hand intakes, 2026-11-28); written for the GBA sweep (SABA, KirBA), 2026-12-01.
"""
import argparse, datetime, hashlib, pathlib, re, shutil, sys, zipfile, zlib

MAX_ROM = 32 * 1024 * 1024
SAVE_LIBS = (rb'EEPROM_V\d{3}', rb'SRAM_F_V\d{3}', rb'SRAM_V\d{3}', rb'FLASH1M_V\d{3}', rb'FLASH512_V\d{3}', rb'FLASH_V\d{3}')
LINK_LIBS = (rb'MultiSio[0-9A-Za-z_]*', rb'Multi[Bb]oot[0-9A-Za-z_]*', rb'RFU[0-9A-Za-z_]*')
# The destination letter of a GBA game code, as it is printed in the Nintendo code convention. Printed beside the letter, never used to decide.
DEST = {'E': 'USA', 'P': 'Europe', 'J': 'Japan', 'D': 'Germany', 'F': 'France', 'I': 'Italy', 'S': 'Spain', 'X': 'Europe (other)',
        'Y': 'Europe (other)', 'K': 'Korea', 'C': 'China', 'U': 'Australia'}

def fail(msg):
    sys.exit(f'agb_intake: {msg}')

def read_rom(archive):
    """(member name or None, rom bytes); refuses anything but one plain .gba."""
    suffix = archive.suffix.lower()
    if suffix == '.gba':
        if archive.stat().st_size > MAX_ROM:
            fail(f'{archive}: larger than 32 MiB')
        return None, archive.read_bytes()
    if suffix in ('.7z', '.rar'):
        fail(f'{archive}: {suffix} is not read here; unpack it by hand into an empty folder and pass the .gba')
    if suffix != '.zip':
        fail(f'{archive}: not a .zip or .gba')
    with zipfile.ZipFile(archive) as z:
        infos = z.infolist()
        for i in infos:
            n = i.filename
            if n.startswith('/') or '\\' in n or '..' in n.split('/'):
                fail(f'{archive}: unsafe member name {n!r}')
        gba = [i for i in infos if not i.is_dir() and i.filename.lower().endswith('.gba')]
        if len(gba) != 1:
            fail(f'{archive}: {len(gba)} .gba members ({[i.filename for i in gba]}); exactly one is taken')
        g = gba[0]
        if '/' in g.filename:
            fail(f'{archive}: the .gba sits in a folder inside the zip ({g.filename!r}); unpack by hand')
        if g.file_size > MAX_ROM:
            fail(f'{archive}: {g.filename} declares {g.file_size} bytes, over 32 MiB')
        with z.open(g) as f:
            data = f.read(MAX_ROM + 1)
        if len(data) > MAX_ROM or len(data) != g.file_size:
            fail(f'{archive}: {g.filename} read {len(data)} bytes, declared {g.file_size}')
        return g.filename, data

def strings(data, patterns):
    out = []
    for pat in patterns:
        for m in re.finditer(pat, data):
            out.append((m.start(), m.group(0).decode('ascii')))
    return sorted(set(out))

def embedded_headers(d):
    """(offset, code, maker, word at +0xC0) for every 4-aligned copy of this ROM's own logo block (0x04-0x9F) past offset 0."""
    logo, out, at = d[0x04:0xA0], [], 1
    if len(set(logo)) < 16:
        return None   # a blank or filler logo block would match every run of filler: not scanned
    while True:
        at = d.find(logo, at)
        if at < 0:
            return out
        h = at - 4
        if h > 0 and h % 4 == 0 and h + 0xC4 <= len(d):
            out.append((h, d[h + 0xAC:h + 0xB0].decode('ascii', 'replace'), d[h + 0xB0:h + 0xB2].decode('ascii', 'replace'),
                        int.from_bytes(d[h + 0xC0:h + 0xC4], 'little')))
        at += 1

def facts(archive):
    member, d = read_rom(archive)
    if len(d) < 0xC0:
        fail(f'{archive}: {len(d)} bytes is too short for a GBA header')
    title = d[0xA0:0xAC].rstrip(b'\0').decode('ascii', 'replace')
    code = d[0xAC:0xB0].decode('ascii', 'replace')
    maker = d[0xB0:0xB2].decode('ascii', 'replace')
    if not re.fullmatch(r'[0-9A-Z]{4}', code) or not re.fullmatch(r'[0-9A-Z]{2}', maker):
        fail(f'{archive}: header code {code!r} maker {maker!r} are not a game code; no id is made up')
    computed = (-(sum(d[0xA0:0xBD]) + 0x19)) & 0xFF
    return {
        'archive': archive, 'member': member, 'rom': d,
        'archive_sha256': hashlib.sha256(archive.read_bytes()).hexdigest(),
        'size': len(d), 'sha256': hashlib.sha256(d).hexdigest(), 'sha1': hashlib.sha1(d).hexdigest(),
        'crc32': '%08x' % zlib.crc32(d),
        'title': title, 'code': code, 'maker': maker, 'version': d[0xBC],
        'fixed96': d[0xB2], 'hdr_chk': d[0xBD], 'hdr_computed': computed,
        'save': strings(d, SAVE_LIBS), 'link': strings(d, LINK_LIBS),
        'embedded': embedded_headers(d), 'id': code + maker,
    }

def lines(f, by, note, stored_archive=None):
    dest = f['code'][3]
    hdr_ok = 'ok' if f['hdr_chk'] == f['hdr_computed'] else 'MISMATCH'
    fixed_ok = 'ok' if f['fixed96'] == 0x96 else f'MISMATCH (0x{f["fixed96"]:02x})'
    src = f'source: {f["archive"]}' + (f' (copied to {stored_archive})' if stored_archive else '')
    out = [f'{f["id"]} - GBA cartridge intake by {by}, {datetime.date.today().isoformat()}, tools/nimbus-lifter-gba/agb_intake.py.',
           f'{src}; archive sha256 {f["archive_sha256"]}',
           f'member: {f["member"]!r}, one .gba, read in memory and written to x/rom.gba' if f['member'] else 'member: a bare .gba, copied to x/rom.gba',
           f'rom: {f["size"]:,} B  sha256 {f["sha256"]}  sha1 {f["sha1"]}  crc32 {f["crc32"]}',
           f'header: title {f["title"]!r}, game code {f["code"]}, maker {f["maker"]}, version {f["version"]}, fixed 0x96 {fixed_ok}, '
           f'header checksum 0x{f["hdr_chk"]:02x} computed 0x{f["hdr_computed"]:02x} {hdr_ok} -> Nimbus id {f["id"]}',
           f'destination letter: {dest!r} ({DEST.get(dest, "not in the letter table")}, by the code convention only)']
    out.append('save library: ' + (', '.join(f'{s} at 0x{o:x}' for o, s in f['save']) if f['save'] else 'NONE FOUND (no save, or a library this tool does not know: look)'))
    out.append('  (the chip size is measured on the oracle, never taken from the string: consoles/gba.md 13.2)')
    link = [f'{s} at 0x{o:x}' + ('' if s.startswith('RFU_') else ' (possibly data)' if s.startswith('RFU') else '') for o, s in f['link']]
    out.append('link library: ' + (', '.join(link) if link else 'none found'))
    emb = f['embedded']
    if emb is None:
        out.append('embedded cartridge headers: not scanned (the logo block at 0x04 is blank or filler)')
    else:
        out.append(f'embedded cartridge headers: {len(emb)}' + (': ' + ', '.join(f'0x{o:x} {c}{m} +0xC0={w:08x}' for o, c, m, w in emb) if emb else ''))
    if note:
        out.append(f'note: {note}')
    return out

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('archive', type=pathlib.Path)
    ap.add_argument('root', type=pathlib.Path, nargs='?', help='games root, e.g. ~/Games/GBA; the tool makes ROOT/<ID>/intake')
    ap.add_argument('--print', action='store_true', help='print the facts, write nothing')
    ap.add_argument('--by', default='agb_intake.py')
    ap.add_argument('--note', default='')
    a = ap.parse_args()
    f = facts(a.archive)
    if a.print or a.root is None:
        print('\n'.join(lines(f, a.by, a.note)))
        return
    intake = a.root.expanduser() / f['id'] / 'intake'
    if intake.exists() and any(intake.iterdir()):
        fail(f'{intake} exists and is not empty; an intake is written once (move it aside to redo)')
    (intake / 'x').mkdir(parents=True, exist_ok=True)
    stored = intake / a.archive.name
    shutil.copyfile(a.archive, stored)
    (intake / 'x' / 'rom.gba').write_bytes(f['rom'])
    (intake / 'x' / 'rom.gba').chmod(0o444)
    text = '\n'.join(lines(f, a.by, a.note, stored)) + '\n'
    (intake / 'INTAKE.txt').write_text(text)
    sys.stdout.write(text)
    print(f'written: {intake}/INTAKE.txt, {intake}/x/rom.gba (read only)')

if __name__ == '__main__':
    main()
```

**Listado — 5. tools/nimbus-lifter-gba/build_native_core.sh — Núcleo nativo a partir de entradas grabadas** (Bash · 69 líneas)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# build_native_core.sh CONF OUTDIR [linux|windows|android]: a GBA game's native core (agb-native-r1) from its recorded inputs, every step in
# one place, so a standalone port (AZLE01 first) or a shipped game rebuilds the same core from the same inputs.
# The recipe is the one the shipped natives were built with (Taiketsu's phase-2 core build for BDBE70, the AZLE01 relift):
#   agb_discover (trace + entries + RAM copies, no pointer scan) -> accepted list (discovered records + the trace's RAM records, BIOS records
#   dropped) -> agb_native_recomp --pipeline-development (phase model 2) -> agb_native_split_tu -> compile the split units, the CPU runtime
#   (runtime/nimbus-cpu-agb/src, hidden) and runtime/nimbus-agb/core/agb_native_module.c -> one shared library exporting the core module.
# CONF is a bash file of plain assignments:
#   GAME=AZLE01  ROM=/path/rom.gba  ROM_SHA256=<64 hex>  TRACE="/path/cov_trace.txt [more ...]"  [ENTRIES=/path/entries.txt]  [RAM_COPIES="ROMADDR:RAMADDR:LEN:THUMB ..."]
#   [ACCEPTED=/path/accepted.txt: skip discovery and emit this list as it is]  [BLOCK_SIZE=64]  [CORE_VERSION=agb-native-r1]  [OPT=-O1]
#   [LZ77_IMAGES="ROMADDR:RAMADDR ...": BIOS LZ77 streams the game unpacks into RAM and runs; a RAM_COPIES source may then lie in RAM]
#   [RAM_SEED_CHECK=1: a copy variant is seeded only with trace entries whose recorded opcode matches it (two programs at one RAM address)]
#   (both unset: discovery runs exactly as before; ASOE78 taught them: its Tiny Chao Garden is an LZ77 program entered by SoftReset)
#   [LITERAL_ENTRIES=1: agb_discover --literal-entries: stored callbacks (odd ROM literals on a Thumb push-lr) seeded to a fixed point; unset: as before.
#    B8KE01 taught it: object-state functions reached only through pointers the code stores from literal pools]
#   [RULE_SEEDS="callbacks,tables,switches,lr-returns": agb_discover --rule-seeds: the TriBA recipe for code no branch reaches (stored callbacks,
#    Thumb function-pointer tables, compiler switch tables, ARM lr-call return sites), to a fixed point; unset: as before]
# TRACE may name several cov_trace files (e.g. one per mode): they are concatenated. Relative paths in CONF are relative to the CONF file. Runtime sources: NIMBUS_SOURCE_ROOT (default: the product checkout above this mirror).
# Output in OUTDIR: the core (linux libnimbus-agb-core-GAME.so, windows nimbus-agb-core-GAME.dll, android libnimbus-agb-core-GAME-arm64.so),
# accepted.txt, native.c, unsupported.json, SOURCE.txt (sha256 of every input, tool and output, the compiler). An unsupported record stops the
# build: nothing falls back to an interpreter. Discovery needs Python with Capstone 5.0.9 (PYTHON, default python3).
set -euo pipefail
(( $# >= 2 )) || { echo 'usage: build_native_core.sh CONF OUTDIR [linux|windows|android]' >&2; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); conf=$(realpath "$1"); O=$2; T=${3:-linux}; cd_conf=$(dirname "$conf")
GAME= ROM= ROM_SHA256= TRACE= ENTRIES= RAM_COPIES= LZ77_IMAGES= RAM_SEED_CHECK= LITERAL_ENTRIES= RULE_SEEDS= ACCEPTED= BLOCK_SIZE=64 CORE_VERSION=agb-native-r1 OPT=-O1
source "$conf"
abs() { [ -z "$1" ] && return 0; case $1 in /*) echo "$1";; *) echo "$cd_conf/$1";; esac; }
ROM=$(abs "$ROM"); TR=(); for t in $TRACE; do TR+=("$(abs "$t")"); done; ENTRIES=$(abs "$ENTRIES"); ACCEPTED=$(abs "$ACCEPTED")
[ -n "$GAME" ] && [ -s "$ROM" ] || { echo "CONF needs GAME and an existing ROM" >&2; exit 2; }
got=$(sha256sum "$ROM" | cut -d' ' -f1); [ "$got" = "$ROM_SHA256" ] || { echo "ROM sha256 $got is not the CONF's $ROM_SHA256" >&2; exit 1; }
S=${NIMBUS_SOURCE_ROOT:-$here/../../..}; S=$(realpath "$S"); PY=${PYTHON:-python3}
[ -d "$S/runtime/nimbus-cpu-agb/src" ] && [ -f "$S/runtime/nimbus-agb/core/agb_native_module.c" ] || { echo "no GBA runtime under $S (set NIMBUS_SOURCE_ROOT)" >&2; exit 2; }
case $T in
  linux)   CC=${CC:-clang-20}; LIB=libnimbus-agb-core-$GAME.so; LDF=(-shared) ;;
  windows) MW=${LLVM_MINGW:-$HOME/nimbus-toolchains/llvm-mingw-20250709-ucrt}; CC=$MW/bin/x86_64-w64-mingw32-clang; LIB=nimbus-agb-core-$GAME.dll
           LDF=(-shared -static -Wl,--no-insert-timestamp) ;;   # no build time in the PE header: the same inputs give the same DLL
  android) NDK=${ANDROID_NDK:-$HOME/nimbus-toolchains/android-ndk-r29}; CC=$NDK/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android33-clang
           LIB=libnimbus-agb-core-$GAME-arm64.so; LDF=(-shared -Wl,-z,max-page-size=16384) ;;
  *) echo "platform $T: linux|windows|android" >&2; exit 2 ;;
esac
command -v "$CC" > /dev/null || [ -x "$CC" ] || { echo "no compiler $CC for $T" >&2; exit 2; }
mkdir -p "$O"; O=$(realpath "$O"); W=$(mktemp -d "${TMPDIR:-/tmp}/agb-core-$GAME.XXXXXX"); trap 'rm -rf "$W"' EXIT
if [ -n "$ACCEPTED" ]; then cp "$ACCEPTED" "$O/accepted.txt"
else
  (( ${#TR[@]} )) || { echo "CONF needs TRACE (cov_trace output) or ACCEPTED" >&2; exit 2; }
  for t in "${TR[@]}"; do [ -s "$t" ] || { echo "no trace $t" >&2; exit 2; }; done; cat "${TR[@]}" > "$W/trace.txt"
  maps=(); for m in $RAM_COPIES; do maps+=(--ram-copy "$m"); done; for m in $LZ77_IMAGES; do maps+=(--lz77 "$m"); done; [ "$RAM_SEED_CHECK" = 1 ] && maps+=(--ram-seed-check); [ "$LITERAL_ENTRIES" = 1 ] && maps+=(--literal-entries); [ -n "$RULE_SEEDS" ] && maps+=(--rule-seeds "$RULE_SEEDS")
  ents=(); [ -n "$ENTRIES" ] && while read -r e _; do [ -n "$e" ] && [ "${e:0:1}" != "#" ] && ents+=(--entry "$e"); done < "$ENTRIES"
  "$PY" -I "$here/agb_discover.py" "$ROM" "$W/disc.cov" --audit "$W/disc.json" --trace "$W/trace.txt" --no-pointer-scan "${maps[@]}" "${ents[@]}" > "$W/discover.log"
  { echo "# $GAME accepted (build_native_core.sh: discovery + the trace's RAM records, no BIOS records)"
    awk '!/^#/ && substr($1,1,2) != "00" {print $1, $2, $3}' "$W/disc.cov" "$W/trace.txt" | LC_ALL=C sort -u; } > "$O/accepted.txt"
fi
python3 -I "$here/agb_native_recomp.py" "$O/accepted.txt" "$O/native.c" --unsupported "$O/unsupported.json" --game-id "$GAME" --rom "$ROM" \
  --block-size "$BLOCK_SIZE" --pipeline-development > "$W/recomp.log" || { echo "emit failed: $(head -c 400 "$O/unsupported.json")" >&2; exit 1; }
python3 -I "$here/agb_native_split_tu.py" "$O/native.c" "$W/split" > /dev/null
R=$S/runtime/nimbus-cpu-agb; CF=(-std=c11 "$OPT" -fPIC -fvisibility=hidden -w -I "$R/include" -ffile-prefix-map="$W"=. -ffile-prefix-map="$S"=.)
mkdir "$W/obj"; export CC W; export CFS="${CF[*]}"
sed "s|^|$W/split/|" "$W/split/MANIFEST.txt" | xargs -P"${JOBS:-$(nproc)}" -I{} sh -c '"$CC" $CFS -I "$W/split" -c "{}" -o "$W/obj/$(basename "{}" .c).o"'
for f in "$R"/src/*.c; do "$CC" "${CF[@]}" -c "$f" -o "$W/obj/rt_$(basename "$f" .c).o"; done   # the CPU helpers the generated code calls, hidden in the core
"$CC" "${CF[@]}" -DNIMBUS_AGB_CORE_GAME="\"$GAME\"" -DNIMBUS_AGB_CORE_VERSION="\"$CORE_VERSION\"" -c "$S/runtime/nimbus-agb/core/agb_native_module.c" -o "$W/obj/module.o"
"$CC" "${LDF[@]}" -o "$O/$LIB" $(ls "$W"/obj/*.o | LC_ALL=C sort)
{ echo "game $GAME core_version $CORE_VERSION platform $T opt $OPT block_size $BLOCK_SIZE"
  echo "compiler $("$CC" --version | head -1)"
  echo "records $(grep -vc '^#' "$O/accepted.txt")"
  cd "$here"; sha256sum agb_discover.py agb_native_recomp.py agb_native_split_tu.py build_native_core.sh
  cd "$S"; find runtime/nimbus-cpu-agb runtime/nimbus-agb/core -type f \( -name '*.c' -o -name '*.h' \) | LC_ALL=C sort | xargs sha256sum
  sha256sum "$conf" "$ROM" "${TR[@]}" ${ENTRIES:+"$ENTRIES"} "$O/accepted.txt" "$O/native.c" "$O/$LIB"; } > "$O/SOURCE.txt"
echo "built $O/$LIB ($T, $(grep -vc '^#' "$O/accepted.txt") records) $(sha256sum "$O/$LIB" | cut -c1-16)"
```

**Listado — 6. tools/nimbus-lifter-gba/relift_native.sh — El bucle de nueva elevación** (Bash · 38 líneas)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES] [-- HOST ARGS...]: the relift loop over build_native_core.sh (2.4; the AZLE01 relift
# loop made generic, BZME01 first). Each round builds the core from CONF, runs the native dev host headless on the CONF's scripts, and
# turns the stop "missing translation at ADDR" into a discovery entry (appended to the CONF's ENTRIES file); it ends on a run with no stop,
# a stop that is not a ROM translation (RAM code outside every RAM_COPIES line needs a copy line, a fault needs a person), or after ROUNDS.
# RAM code inside a RAM_COPIES line (e.g. an LZ77_IMAGES program) becomes an entry like ROM code.
#   CONF   build_native_core.sh conf; ENTRIES must name a file (created when missing). INPUT=script [INPUT2=script for a --link 2 run].
#   HOST   a dev nimbushost-agb-native (DEV_TOOLS=1). WORK: output folder (core/, run/, relift.log). FRAMES default 6000.
# The ARM/Thumb mode of a new entry is the one the stop line reports; a link stop line has none, so it is inferred from the code (ARM when at
# least 8 of 16 words carry the always condition), as the AZLE01 relift loop did.
set -uo pipefail
(( $# >= 3 )) || { echo 'usage: relift_native.sh CONF HOST WORK [ROUNDS] [FRAMES] [-- HOST ARGS...]' >&2; exit 2; }
here=$(cd "$(dirname "$0")" && pwd); conf=$(realpath "$1"); host=$(realpath "$2"); W=$3; R=${4:-6}; F=${5:-6000}; shift $(( $# >= 5 ? 5 : $# ))
[ "${1:-}" = "--" ] && shift; extra=("$@")
cd_conf=$(dirname "$conf"); GAME= ROM= ENTRIES= INPUT= INPUT2= RAM_COPIES=; source "$conf"
abs() { [ -z "$1" ] && return 0; case $1 in /*) echo "$1";; *) echo "$cd_conf/$1";; esac; }
ROM=$(abs "$ROM"); ENTRIES=$(abs "$ENTRIES"); INPUT=$(abs "$INPUT"); INPUT2=$(abs "$INPUT2")
[ -n "$ENTRIES" ] && [ -n "$INPUT" ] || { echo "CONF needs ENTRIES and INPUT for a relift" >&2; exit 2; }
touch "$ENTRIES"; mkdir -p "$W"; W=$(realpath "$W")
mode_of() { python3 -I -c 'import sys; r=open(sys.argv[1],"rb").read(); o=int(sys.argv[2],16)&0x1ffffff; w=[int.from_bytes(r[o+i:o+i+4],"little") for i in range(0,64,4)]; print(0 if sum((x>>28)==0xE for x in w)>=8 else 1)' "$ROM" "$1"; }
for i in $(seq 1 "$R"); do
  if ! bash "$here/build_native_core.sh" "$conf" "$W/core" linux > "$W/build.log" 2>&1; then echo "round $i: build failed: $(tail -1 "$W/build.log")" | tee -a "$W/relift.log"; exit 1; fi
  core=$(ls "$W"/core/libnimbus-agb-core-*.so); rm -rf "$W/run"; mkdir -p "$W/run"
  args=(--rom "$ROM" --core "$core" --out "$W/run" --headless --input "$INPUT" --frames "$F"); [ -n "$INPUT2" ] && args+=(--link --input2 "$INPUT2")
  timeout 1800 "$host" "${args[@]}" "${extra[@]}" > "$W/run/out.txt" 2> "$W/run/err.txt"
  stop=$(grep -m1 "pair stopped\|machine stopped" "$W/run/err.txt")
  echo "round $i: $(grep -vc '^#' "$W/core/accepted.txt") records, core $(sha256sum "$core" | cut -c1-16); ${stop:-no stop in $F frames}" | tee -a "$W/relift.log"
  a=$(echo "$stop" | grep -o "missing translation at [0-9a-f]*" | head -1 | awk '{print $4}')
  [ -z "$a" ] && break
  t=$(echo "$stop" | grep -o "missing translation at $a (thumb [01])" | grep -o "[01])" | tr -d ')'); [ -z "$t" ] && t=$(mode_of "$a")
  case $a in 08*|09*|0a*|0b*|0c*|0d*) printf '%x\n' $(( 0x$a | t )) >> "$ENTRIES";;
    *) # RAM code: an entry when a RAM_COPIES line already maps that address (its bytes are known, e.g. inside an LZ77_IMAGES program);
       # otherwise the copy itself is missing and a person adds it (ASOE78 Tiny Chao Garden taught the first case).
       if python3 -I -c 'import sys; a=int(sys.argv[1],16); sys.exit(0 if any(int(d,16)<=a<int(d,16)+int(n,16) for _,d,n,_ in (c.split(":") for c in sys.argv[2].split())) else 1)' "$a" "$RAM_COPIES"; then
         printf '%x\n' $(( 0x$a | t )) >> "$ENTRIES"
       else echo "RAM code at $a (thumb $t): add its ROM -> RAM copy to RAM_COPIES" | tee -a "$W/relift.log"; break; fi;; esac
done
```

**Listado — 7. tools/nimbus-lifter-psp/imports_report.py — Informe de importaciones** (Python 3 · 62 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Census of a PSP ELF: IMPORTS.tsv + IMPORT-SUMMARY.md.
usage: imports_report.py ELF OUTDIR PSPSDK_ROOT UOFW_ROOT"""
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elf_psp, nid

def main(elf, out, pspsdk, uofw):
    data = open(elf, 'rb').read()
    e = elf_psp.PspElf(data).parse()
    table = nid.build_table(pspsdk, uofw, data)
    e.count_call_sites()
    mi = e.modinfo
    rows = []
    for im in e.all_imports():
        name = table.get(im.nid, 'UNKNOWN')
        im.name = name
        rows.append(im)
    with open(os.path.join(out, 'IMPORTS.tsv'), 'w') as f:
        f.write('library\tnid\tresolved_name\tstub_addr\tcall_site_count\n')
        for im in rows:
            f.write('%s\t0x%08x\t%s\t%s\t%d\n' % (
                im.lib, im.nid, im.name,
                '0x%08x' % im.stub_addr if im.stub_addr else 'VAR', im.calls))
    bylib = collections.OrderedDict()
    for im in rows:
        bylib.setdefault(im.lib, []).append(im)
    L = []
    L.append('# Import summary\n')
    L.append('Libraries: %d. Imports: %d (functions %d, variables %d). Resolved %d, unknown %d.\n' % (
        len(bylib), len(rows), sum(1 for i in rows if not i.is_var), sum(1 for i in rows if i.is_var),
        sum(1 for i in rows if i.name != 'UNKNOWN'), sum(1 for i in rows if i.name == 'UNKNOWN')))
    L.append('## Module info\n')
    if mi:
        L.append('name `%s`, attr 0x%04x, version 0x%04x, gp 0x%08x, modinfo at 0x%08x, ent %#x-%#x, stub %#x-%#x\n' % (
            mi.name, mi.attr, mi.version, mi.gp, mi.addr, mi.ent_top, mi.ent_end, mi.stub_top, mi.stub_end))
    L.append('entry 0x%08x\n' % e.entry)
    L.append('## Libraries (resolved/unknown/total, call sites)\n')
    L.append('| library | ver | attr | funcs | vars | resolved | unknown | call sites |\n|---|---|---|---|---|---|---|---|')
    libs = {l.name: l for l in e.import_libs}
    for n, ims in bylib.items():
        l = libs[n]
        r = sum(1 for i in ims if i.name != 'UNKNOWN')
        L.append('| %s | %d | 0x%04x | %d | %d | %d | %d | %d |' % (
            n, l.version, l.attr, l.nfuncs, l.nvars, r, len(ims) - r, sum(i.calls for i in ims)))
    L.append('\n## Exports\n')
    for x in e.export_libs:
        L.append('- lib `%s` ver %d attr 0x%04x: %d funcs, %d vars' % (x.name, x.version, x.attr, x.nfuncs, x.nvars))
        for n, a in x.funcs + x.vars:
            L.append('  - 0x%08x -> 0x%08x %s' % (n, a, table.get(n, 'UNKNOWN')))
    L.append('\n## Unknown NIDs by call_site_count\n')
    L.append('| library | nid | stub | calls |\n|---|---|---|---|')
    for im in sorted((i for i in rows if i.name == 'UNKNOWN'), key=lambda i: -i.calls):
        L.append('| %s | 0x%08x | 0x%08x | %d |' % (im.lib, im.nid, im.stub_addr, im.calls))
    open(os.path.join(out, 'IMPORT-SUMMARY.md'), 'w').write('\n'.join(L) + '\n')
    print('\n'.join(L[:6]))

if __name__ == '__main__':
    main(*sys.argv[1:5])
```

**Listado — 8. tools/nimbus-lifter-psp/games.py — Campos del lifter por juego** (Python 3 · 31 líneas)

```python
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Per-game lifter configuration (Nimbus 1.7: the Nimbus Lifter PSP front end serves more than one PSP game).

overlay_region: (lo, hi) guest range whose static jal/j targets are dynamic overlay calls, or None (no code overlays).
pack_extent:    start sector of the overlay container file in the ISO (None: no overlay container).
prx_base:       load base of a relocatable main module (ELF 0xFFA0); the lifter and the host get the image relocated
                to it by prx_reloc.py (None: fixed-address ET_EXEC).
seeds / soname: default seeds file (relative to this directory) and core file name.
"""
GAMES = {
    "NPJH50107": {"title": "Gundam vs. Gundam NEXT PLUS", "overlay_region": (0x09BCF800, 0x09C46C00),
                  "pack_extent": 361568, "prx_base": None, "seeds": "seeds/NPJH50107.tsv", "soname": "libpsp_npjh50107.so",
                  "overlay_format": "mwo3", "overlay_bank_bytes": 0x13e00, "overlay_members": 480},
    "ULUS10537": {"title": "Dragon Ball Z: Tenkaichi Tag Team", "overlay_region": (0x08A814A0, 0x08AEFB70),
                  "pack_extent": 57104, "prx_base": None, "seeds": "seeds/ULUS10537.tsv", "soname": "libpsp_ulus10537.so"},
    "ULUS10234": {"title": "Dragon Ball Z: Shin Budokai - Another Road", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/ULUS10234.tsv", "soname": "libpsp_ulus10234.so"},
    "ULUS10081": {"title": "Dragon Ball Z: Shin Budokai", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/ULUS10081.tsv", "soname": "libpsp_ulus10081.so"},
    "UCES00422": {"title": "Ridge Racer 2", "overlay_region": None,
                  "pack_extent": None, "prx_base": 0x08804000, "seeds": "seeds/UCES00422.tsv", "soname": "libpsp_uces00422.so"},
    # 2.3: fixed-address ET_EXEC at 0x08804000 (one segment, file 0x234980, memory 0x447000), no code overlays (games/NPHG00087/INTAKE.md)
    "NPHG00087": {"title": "Bleach: Heat the Soul 7", "overlay_region": None,
                  "pack_extent": None, "prx_base": None, "seeds": "seeds/NPHG00087.tsv", "soname": "libpsp_nphg00087.so"},
}

def get(game_id):
    if game_id not in GAMES:
        raise SystemExit("unknown game id %r (tools/nimbus-lifter-psp/games.py knows %s)" % (game_id, ", ".join(sorted(GAMES))))
    return GAMES[game_id]
```

**Listado — 9. runtime/nimbus-psp-hle/src/sys/sys_ext23.c — La tabla de sistema propia de un juego** (C · 45 líneas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// Nimbus 2.3 (NPHG00087, Bleach: Heat the Soul 7) sys additions, in their own HLE table (nimbus_psp_sys_ext23_hle, registered by the host
// after the 2.0 table) so the bindings of the five earlier PSP games stay exactly as they were (none of them imports these NIDs):
//   sceImposeGetLanguageMode (sys_power.c), the scePower battery and clock queries (sys_power.c),
//   sceDisplayWaitVblank and sceDisplayGetFramePerSec (sys_display.c),
//   sceFontGetNumFontList, sceFontGetFontList, sceFontGetCharGlyphImage_Clip (sys_font17.c),
//   sceNpDrmSetLicenseeKey, sceKernelGetGPI (below).
// No row here returns success without doing the call's work; anything not modelled is a loud stop.
#include "sys_internal.h"
int sys_font23_get_glyph_clip(NimbusPspCtx*); int sys_font23_get_num_list(NimbusPspCtx*); int sys_font23_get_list(NimbusPspCtx*);   /* sys_font17.c */

/* int sceNpDrmSetLicenseeKey(const u8 key[16]), scePspNpDrm_user 0xa1336091. The game hands over the key its protected data files (the optional
 * data install on the memory stick) would be opened with. Nimbus reads the game's data from the disc only and has no protected-file reader:
 * the two calls that would consume the key (sceNpDrmEdataSetupKey 0x08d98894, sceNpDrmEdataGetDataSize 0x219ef5cc) are not bound and stop
 * loudly. So the whole effect of this call is its argument check: 0 for a readable 16-byte key. */
static int npdrm_set_licensee_key(NimbusPspCtx* c) {
  NimbusPspSys* s = sys_of(c);
  if (!sys_ptr(c, SYS_A0(c), 16)) return sys_stop(c, s, 0, "sceNpDrmSetLicenseeKey", "bad key pointer 0x%08x", SYS_A0(c));
  SYS_RET(c, 0);
  return NIMBUS_PSP_RUN;
}

/* u32 sceKernelGetGPI(void), UtilsForUser 0x37fb5c42 (uOFW sysmem exports.exp): the eight GPI switches of a development kit. A retail console
 * has none and reads 0, which is what a game's debug-option check expects. */
static int utils_get_gpi(NimbusPspCtx* c) { SYS_RET(c, 0); return NIMBUS_PSP_RUN; }

static const NimbusPspHleFn k_ext23[] = {   /* sorted by NID */
  { 0x0afd0d8bu, "scePower", "scePowerIsBatteryExist", sys_power_is_battery_exist, 0, 100 },
  { 0x2085d15du, "scePower", "scePowerGetBatteryLifePercent", sys_power_battery_percent, 0, 100 },
  { 0x24fd7bcfu, "sceImpose", "sceImposeGetLanguageMode", sys_impose_get_language, NIMBUS_PSP_HLE_F_TRACE, 200 },
  { 0x27f6e642u, "sceLibFont", "sceFontGetNumFontList", sys_font23_get_num_list, NIMBUS_PSP_HLE_F_TRACE, 500 },
  { 0x34f9c463u, "scePower", "scePowerGetPllClockFrequencyInt", sys_power_get_pll_int, 0, 100 },
  { 0x36cdfadeu, "sceDisplay", "sceDisplayWaitVblank", sys_display_wait_vblank_any, NIMBUS_PSP_HLE_F_BLOCKS, 300 },
  { 0x37fb5c42u, "UtilsForUser", "sceKernelGetGPI", utils_get_gpi, NIMBUS_PSP_HLE_F_TRACE, 100 },
  { 0x87440f5eu, "scePower", "scePowerIsPowerOnline", sys_power_is_online, 0, 100 },
  { 0xa1336091u, "scePspNpDrm_user", "sceNpDrmSetLicenseeKey", npdrm_set_licensee_key, NIMBUS_PSP_HLE_F_TRACE, 200 },
  { 0xbc75d85bu, "sceLibFont", "sceFontGetFontList", sys_font23_get_list, NIMBUS_PSP_HLE_F_TRACE, 1000 },
  { 0xbd681969u, "scePower", "scePowerGetBusClockFrequencyInt", sys_power_get_bus_int, 0, 100 },
  { 0xca1e6945u, "sceLibFont", "sceFontGetCharGlyphImage_Clip", sys_font23_get_glyph_clip, 0, 4000 },
  { 0xd3075926u, "scePower", "scePowerIsLowBattery", sys_power_is_low_battery, 0, 100 },
  { 0xdba6c4c4u, "sceDisplay", "sceDisplayGetFramePerSec", sys_display_get_fps, 0, 100 },
  { 0xfdb5bfe9u, "scePower", "scePowerGetCpuClockFrequencyInt", sys_power_get_cpu_int, 0, 100 },
};
static const NimbusPspHle k_ext23_hle = { NIMBUS_PSP_HLE_ABI, sizeof(NimbusPspHle), k_ext23, (uint32_t)(sizeof k_ext23 / sizeof k_ext23[0]) };
const NimbusPspHle* nimbus_psp_sys_ext23_hle(void) { return &k_ext23_hle; }
```

**Listado — 10. host-n6/nimbushost_psp_machine.c line 700 — Registrarla tras el id de juego** (C · 1 líneas)

```c
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
```

**Listado — 11. tools/product/games/SLUS21678/tools/intake.py — Patrón de ingesta de disco** (Python 3 · 121 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""intake.py --iso DISC.iso --out DIR   (Nimbus 2.1, SLUS-21678)

Read-only disc intake for Dragon Ball Z: Budokai Tenkaichi 3 (USA). Walks the ISO9660 tree, records every file with
its disc position (LBA) and size, extracts the boot files (SYSTEM.CNF, the boot program, BIN/*, every *.IRX) into DIR,
hashes them, parses each IRX (module name and version from .iopmod, import and export tables) and writes
DIR/INTAKE-FACTS.json and DIR/FILES.tsv. DIR is game data: it must be outside ~/nimbus (refused otherwise).
Large files (AFS, PSS) are hashed in place and not extracted: the host reads them from the disc."""
import argparse, hashlib, json, os, struct, sys

SEC = 2048

def die(m): sys.exit('intake.py: ' + m)

def walk(f, lba, size, path, out):
    f.seek(lba * SEC); d = f.read(size); o = 0
    while o < len(d):
        n = d[o]
        if n == 0:
            o = (o // SEC + 1) * SEC; continue
        e_lba, e_size = struct.unpack_from('<I', d, o + 2)[0], struct.unpack_from('<I', d, o + 10)[0]
        flags, nl = d[o + 25], d[o + 32]; name = d[o + 33:o + 33 + nl]
        o += n
        if name in (b'\0', b'\1'): continue
        nm = name.decode('latin-1')
        if flags & 2: walk(f, e_lba, e_size, path + nm + '/', out)
        else: out.append((path + nm.split(';')[0], e_lba, e_size, nm))

def sha_range(f, lba, size):
    h = hashlib.sha256(); f.seek(lba * SEC); left = size
    while left:
        b = f.read(min(left, 1 << 22))
        if not b: die('short read')
        h.update(b); left -= len(b)
    return h.hexdigest()

def irx_facts(b):
    r = {'size': len(b), 'sha256': hashlib.sha256(b).hexdigest()}
    if b[:4] != b'\x7fELF': r['error'] = 'not ELF'; return r
    e_type = struct.unpack_from('<H', b, 16)[0]; shoff = struct.unpack_from('<I', b, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    r['e_type'] = '0x%04x' % e_type
    secs = [struct.unpack_from('<10I', b, shoff + shentsize * i) for i in range(shnum)]
    text = None
    for s in secs:
        if s[1] == 0x70000080:   # .iopmod
            p = s[4]; mi = struct.unpack_from('<6I', b, p); ver = struct.unpack_from('<H', b, p + 24)[0]
            nm = b[p + 26:b.index(b'\0', p + 26)].decode('latin-1')
            r.update(module=nm, version='%d.%d' % (ver >> 8, ver & 0xFF), start='0x%x' % mi[1], text_size=mi[3], data_size=mi[4], bss_size=mi[5])
        if s[1] == 1 and (s[2] & 4) and text is None: text = (s[4], s[5])
    imps, exps = [], []
    if text:
        t0, tn = text; i = t0
        while i + 20 <= t0 + tn:
            w0, w1 = struct.unpack_from('<II', b, i)
            if w0 == 0x41E00000 and w1 == 0:
                ver = struct.unpack_from('<I', b, i + 8)[0]; lib = b[i + 12:i + 20].rstrip(b'\0').decode('latin-1'); j = i + 20; ords = []
                while j + 8 <= t0 + tn:
                    a, c = struct.unpack_from('<II', b, j)
                    if a == 0 and c == 0: break
                    if a == 0x03E00008 and (c >> 16) == 0x2400: ords.append(c & 0xFFFF)
                    else: break
                    j += 8
                imps.append({'lib': lib, 'version': '%d.%d' % ((ver >> 8) & 0xFF, ver & 0xFF), 'ordinals': ords}); i = j; continue
            if w0 == 0x41C00000 and w1 == 0:
                ver = struct.unpack_from('<I', b, i + 8)[0]; lib = b[i + 12:i + 20].rstrip(b'\0').decode('latin-1'); j = i + 20; n = 0
                while j + 4 <= t0 + tn and struct.unpack_from('<I', b, j)[0] != 0: n += 1; j += 4
                exps.append({'lib': lib, 'version': '%d.%d' % ((ver >> 8) & 0xFF, ver & 0xFF), 'count': n}); i = j; continue
            i += 4
    r['imports'] = imps; r['exports'] = exps
    return r

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--iso', required=True); ap.add_argument('--out', required=True)
    ap.add_argument('--hash-all', action='store_true', help='also sha256 every file on the disc (slow: reads the whole disc)')
    a = ap.parse_args()
    if os.path.realpath(a.out).startswith(os.path.realpath(os.path.expanduser('~/nimbus')) + os.sep): die('refusing to extract game data under ~/nimbus')
    os.makedirs(a.out, exist_ok=True)
    facts = {'iso': os.path.basename(a.iso), 'iso_size': os.path.getsize(a.iso)}
    h = hashlib.sha256()
    with open(a.iso, 'rb') as f:
        while True:
            b = f.read(1 << 22)
            if not b: break
            h.update(b)
        facts['iso_sha256'] = h.hexdigest()
        f.seek(16 * SEC); pvd = f.read(SEC)
        if pvd[0] != 1 or pvd[1:6] != b'CD001': die('no ISO9660 primary volume descriptor at sector 16')
        facts['pvd'] = {'system_id': pvd[8:40].decode('latin-1').rstrip(), 'volume_id': pvd[40:72].decode('latin-1').rstrip(),
                        'volume_sectors': struct.unpack_from('<I', pvd, 80)[0], 'logical_block': struct.unpack_from('<H', pvd, 128)[0],
                        'volume_set_id': pvd[190:318].decode('latin-1').rstrip(), 'publisher': pvd[318:446].decode('latin-1').rstrip(),
                        'preparer': pvd[446:574].decode('latin-1').rstrip(), 'application': pvd[574:702].decode('latin-1').rstrip(),
                        'created': pvd[813:829].decode('latin-1'), 'root_lba': struct.unpack_from('<I', pvd, 158)[0], 'root_size': struct.unpack_from('<I', pvd, 166)[0]}
        files = []; walk(f, facts['pvd']['root_lba'], facts['pvd']['root_size'], '', files); files.sort(key=lambda x: x[1])
        rows = []; ext = {}
        for path, lba, size, raw in files:
            up = path.upper(); sha = ''
            small = up == 'SYSTEM.CNF' or up.startswith('SLUS_') or up.endswith('.IRX') or up.startswith('BIN/') or up.endswith('.IMG') or size <= (8 << 20)
            if small:
                f.seek(lba * SEC); b = f.read(size); sha = hashlib.sha256(b).hexdigest()
                if up == 'SYSTEM.CNF' or up.startswith('SLUS_') or up.endswith('.IRX') or up.startswith('BIN/') or up.endswith('.IMG'):
                    p = os.path.join(a.out, path); os.makedirs(os.path.dirname(p) or a.out, exist_ok=True); open(p, 'wb').write(b); ext[path] = b
            elif a.hash_all: sha = sha_range(f, lba, size)
            rows.append((path, lba, size, lba * SEC, sha))
        facts['file_count'] = len(rows)
        facts['files'] = [{'path': p, 'lba': l, 'size': s, 'byte_offset': o, 'sha256': x} for p, l, s, o, x in rows]
        with open(os.path.join(a.out, 'FILES.tsv'), 'w') as o:
            o.write('path\tlba\tsize\tbyte_offset\tend_byte\tsha256\n')
            for p, l, s, off, x in rows: o.write('%s\t%d\t%d\t%d\t%d\t%s\n' % (p, l, s, off, off + s, x))
    cnf = ext.get('SYSTEM.CNF', b'').decode('latin-1'); facts['system_cnf'] = cnf
    boot = None
    for ln in cnf.splitlines():
        if ln.upper().replace(' ', '').startswith('BOOT2='): boot = ln.split('\\')[-1].split(';')[0].strip()
    facts['boot_program'] = boot
    facts['irx'] = {p: irx_facts(b) for p, b in sorted(ext.items()) if p.upper().endswith('.IRX')}
    json.dump(facts, open(os.path.join(a.out, 'INTAKE-FACTS.json'), 'w'), indent=1, sort_keys=True)
    print('intake: %s, %d bytes, sha256 %s, volume %s, %d files, boot %s, %d IRX' % (facts['iso'], facts['iso_size'], facts['iso_sha256'], facts['pvd']['volume_id'], len(rows), boot, len(facts['irx'])))

if __name__ == '__main__':
    main()
```

**Listado — 12. tools/nimbus-lifter-ps2/elfmpg.py — Encontrar las cadenas de subida de unidad vectorial** (Python 3 · 29 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""elfmpg.py ELF OUT.pkl: every VIF1 MPG (micro program upload) block in a PS2 boot ELF, grouped into the chains the game sends together.
OUT.pkl: list of chains; a chain is a list of (elf offset, VU1 load address, pair count, data offset, bytes). Only chains holding an end marker are kept."""
import pickle, struct, sys
import numpy as np
elf, out = sys.argv[1:3]
b = open(elf, 'rb').read(); a = np.frombuffer(b[:len(b) & ~3], dtype='<u4')
blks = []
for i in np.nonzero(((a >> 24) & 0x7F) == 0x4A)[0].tolist():
    w = int(a[i]); ad = w & 0xFFFF; n = (w >> 16) & 0xFF or 256
    if ad >= 0x800 or ad + n > 0x800: continue
    s = i + 1 + ((i + 1) % 2)
    if s + 2 * n > len(a): continue
    blks.append((i * 4, ad, n, s * 4, b[s * 4:s * 4 + 8 * n]))
blks.sort(); chains = []; cur = []
for x in blks:
    if cur and x[0] - (cur[-1][3] + 8 * cur[-1][2]) <= 48: cur.append(x)
    else:
        if cur: chains.append(cur)
        cur = [x]
if cur: chains.append(cur)
def has_end(x): return any(struct.unpack_from('<I', x[4], 8 * q + 4)[0] & 0x40000000 for q in range(x[2]))
real = [c for c in chains if any(has_end(x) for x in c)]
print('MPG headers', len(blks), 'pairs', sum(x[2] for x in blks), '| chains', len(chains), '| chains with an end marker', len(real), 'blocks', sum(len(c) for c in real), 'pairs', sum(x[2] for c in real for x in c))
print("unique blocks", len({(x[1], x[4]) for c in real for x in c}))
print('ELF span of real chains', hex(min(c[0][0] for c in real)), hex(max(c[-1][3] + 8 * c[-1][2] for c in real)) if real else '')
for c in real[:12]: print('chain @', hex(c[0][0]), 'blocks', len(c), 'load', ' '.join('%03x+%d' % (x[1], x[2]) for x in c[:9]))
pickle.dump(real, open(out, 'wb'))
```

**Listado — 13. tools/nimbus-lifter-ps2/mkstatic_entries.py — Cobertura estática de unidad vectorial** (Python 3 · 66 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# Static VU1 programs, one per real start address (vu1native.py compiles each line of static_programs.txt as ONE program, the union of
# its starts, so a line must hold a single start or the program only matches when all of the union is in memory):
# for every ELF chain (elfmpg.py) snapshot VU1 micro memory after each block upload, and add that image at the block's own address and
# at every start address seen in a capture that falls inside the block. Reaches that run into words the chain never loaded are dropped.
# usage: mkstatic_entries.py CHAINS.pkl DUMP_DIR CAPTURE_DIR...   (appends to DUMP_DIR/static_programs.txt, writes the images it needs)
#        mkstatic_entries.py --provenance CHAINS.pkl DUMP_DIR CAPTURE_DIR...   (2.2, opt-in, writes nothing: run it BEFORE adding programs; says for every
#        captured program (programs.txt + .imem of each CAPTURE_DIR) whether all its reachable pairs are code of the ELF chains: ELF / partial / none)
import hashlib, os, pickle, sys
here = os.path.dirname(os.path.abspath(__file__)); sys.path[0:0] = [here, os.path.join(here, '..', '..', 'tools', 'nimbus-lifter-ps2')]; sys.setrecursionlimit(20000)   # works from the tools/nimbus-lifter-ps2 folder
import vu1native as V

provenance = '--provenance' in sys.argv[1:]   # 2.2 opt-in report; without the flag nothing below changes
if provenance: sys.argv.remove('--provenance')
chains = pickle.load(open(sys.argv[1], 'rb')); dump = sys.argv[2]; caps = sys.argv[3:]
if provenance:
    import collections
    elf = collections.defaultdict(set)   # VU1 address -> the 8-byte pairs the ELF's chains load there
    for c in chains:
        for off, ad, n, s, b in c:
            for q in range(n): elf[(ad + q) & 0x7FF].add(b[8 * q:8 * q + 8])
    tot, bad = collections.Counter(), 0
    for d in caps:
        p = os.path.join(d, 'programs.txt'); per = collections.Counter()
        for l in open(p) if os.path.isfile(p) else []:
            f = l.split()
            if len(f) != 2: continue
            key, st = f[0], int(f[1], 16); img = open(os.path.join(d, key + '.imem'), 'rb').read()
            pr = V.reachable(img, st); hit = sum(1 for pc in pr if img[8 * pc:8 * pc + 8] in elf[pc])
            cls = 'ELF' if hit == len(pr) else ('none' if hit == 0 else 'partial'); per[cls] += 1; tot[cls] += 1
            if cls != 'ELF': bad += 1; print('%s %s start %03x pairs %d in-ELF %d  %s' % (os.path.basename(os.path.normpath(d)), key, st, len(pr), hit, cls))
        print('%s: %s' % (d, dict(per) if per else 'no programs.txt / no programs'))
    print('captured programs by provenance: %s of %d (%s)' % (dict(tot), sum(tot.values()), 'all code of the ELF chains' if tot and not bad else 'NOT all from the ELF: some code is not in the chains, static entries cover only the ELF part'))
    sys.exit(1 if bad else 0)
seen_starts = set()
for d in caps + [dump]:
    p = os.path.join(d, 'programs.txt')
    for l in open(p) if os.path.isfile(p) else []:
        f = l.split()
        if len(f) == 2: seen_starts.add(int(f[1], 16))
for extra in (os.path.join(dump, 'extra_starts.txt'),):
    if os.path.isfile(extra): seen_starts |= {int(t, 16) for t in open(extra).read().split()}

static = os.path.join(dump, 'static_programs.txt')
have = set(l.strip() for l in open(static)) if os.path.isfile(static) else set()
lines, images, dropped = [], set(), 0
for c in chains:
    img = bytearray(16384); loaded = bytearray(2048)
    for off, ad, n, s, b in c:
        img[8 * ad:8 * ad + 8 * n] = b
        for q in range(n): loaded[(ad + q) & 2047] = 1
        snapshot = bytes(img); key = hashlib.sha256(snapshot).hexdigest()[:16]
        for e in sorted({ad} | {x for x in seen_starts if ad <= x < ad + n}):
            reach = V.reachable(snapshot, e)
            if not all(loaded[pc & 2047] for pc in reach): dropped += 1; continue
            line = '%s %03x' % (key, e)
            if line in have: continue
            have.add(line); lines.append(line)
            if key not in images:
                images.add(key)
                path = os.path.join(dump, key + '.imem')
                if not os.path.isfile(path): open(path, 'wb').write(snapshot)
with open(static, 'a') as f:
    for l in lines: f.write(l + '\n')
print('start addresses seen %d, new static programs %d (images %d), dropped for leaving loaded code %d' % (len(seen_starts), len(lines), len(images), dropped))
```

**Listado — 14. tools/nimbus-lifter-ps2/core_gate.py — La compuerta del núcleo** (Python 3 · 100 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""core_gate.py pre LIFTDIR HLE_SRC DETFLAGS | core_gate.py post COMPILED_CORE
Owner 2026-11-08: a PS2 core cannot be compiled unless it follows Infinite World. Run by build_lifted.sh: `pre` before anything compiles, `post` on the linked core (which is deleted on failure)."""
import re, shutil, struct, subprocess, sys
from pathlib import Path

def die(msg): sys.exit('CORE GATE FAILED, core not built: ' + msg)
def tool(name):
    for t in (name + '-20', name):
        if shutil.which(t): return t
    die(name + ' not found')

def elf_blocks(path):
    b = open(path, 'rb').read(); n = len(b) // 4; a = struct.unpack('<%dI' % n, b[:n * 4]); blks = []
    for i, w in enumerate(a):
        if ((w >> 24) & 0x7F) != 0x4A: continue
        ad = w & 0xFFFF; c = (w >> 16) & 0xFF or 256
        if ad >= 0x800 or ad + c > 0x800: continue
        s = i + 1 + ((i + 1) % 2)
        if s + 2 * c > n: continue
        blks.append((i * 4, ad, c, s * 4, b[s * 4:s * 4 + 8 * c]))
    blks.sort(); chains = []; cur = []
    for x in blks:
        if cur and x[0] - (cur[-1][3] + 8 * cur[-1][2]) <= 48: cur.append(x)
        else:
            if cur: chains.append(cur)
            cur = [x]
    if cur: chains.append(cur)
    def end(x): return any(struct.unpack_from('<I', x[4], 8 * q + 4)[0] & 0x40000000 for q in range(x[2]))
    return [x for c in chains if any(end(y) for y in c) for x in c]

def pre(lift, hle, det):
    lift, hle = Path(lift), Path(hle); nat = lift / 'vu1_native.c'
    if not nat.is_file(): die('no generated native VU1 code (vu1_native.c)')
    man = (lift / 'MANIFEST.txt').read_text().split(); files = sorted(f.name for f in lift.glob('vu1n_*.c'))
    if not files or any(f not in man for f in files) or 'vu1_native.c' not in man: die('native VU1 files are not all in the build list')
    if 'vu1_aot.c' in man: die('an interpreter-backed VU1 table is in the build list')
    src = nat.read_text(errors='replace')
    if not re.search(r'k_table = \{ 2,', src): die('VU1 table is not the native type')
    be = lift / 'boot.elf'
    if not be.is_file(): die('lift folder has no boot.elf to check VU1 coverage against')
    def arr(n): return {int(a): [int(x.strip().rstrip('ull'), 16) for x in b.split(',')] for a, b in re.findall(n + r'_(\d+)\[\] = \{ ([^}]*) \}', src)}
    pcs, raw = arr('vnd_pcs'), arr('vnd_raw'); exact = {}; masked = {}
    for k in pcs:
        for pc, w in zip(pcs[k], raw[k]): exact.setdefault(pc, set()).add(w); masked.setdefault(pc, set()).add(w & ~0x7FF)
    blks = elf_blocks(be); miss = 0
    if '"SLES55605"' in (lift / 'dispatch.c').read_text(errors='replace'):
        # 2.2 (owner 2026-11-14, "Skip lifted CPU code", scoped to SLES55605 only): a block whose header address the lifter emitted as a VU0
        # instruction (VU0I(c, word, addr) in the lifted C) is the game's own CPU code that only looks like a VIF1 MPG header, not microcode.
        # The other PS2 games are counted exactly as before (they hold such look-alikes too: IW 64, SDBZ 181, BT3 61 - a later decision).
        vu0 = set()
        for f in lift.glob('tu_*.c'):
            vu0 |= {int(x, 16) for x in re.findall(r'VU0I\(c, 0x[0-9a-f]{8}u, 0x([0-9a-f]{8})u\)', f.read_text(errors='replace'))}
        d = be.read_bytes(); phoff = struct.unpack_from('<I', d, 0x1C)[0]; segs = []
        for i in range(struct.unpack_from('<H', d, 0x2C)[0]):
            t, off, va, pa, fs = struct.unpack_from('<5I', d, phoff + 32 * i)
            if t == 1 and fs: segs.append((off, va, fs))
        def va_of(off): return next((v + off - o for o, v, fs in segs if o <= off < o + fs), None)
        cpu = [x for x in blks if va_of(x[0]) in vu0]
        blks = [x for x in blks if va_of(x[0]) not in vu0]
        print(f'core gate (pre): SLES55605: {len(cpu)} look-alike blocks in lifted CPU code not counted (owner 2026-11-14)')
    for off, ad, n, s, code in blks:
        for q in range(n):
            w = int.from_bytes(code[8 * q:8 * q + 8], 'little')
            if w not in exact.get(ad + q, ()) and (w & ~0x7FF) not in masked.get(ad + q, ()): miss += 1
    if not blks or miss: die(f'VU1 coverage of the ELF is not 100% ({miss} pairs missing in {len(blks)} blocks)')
    flags = open(det).read().split()
    for f in ('-ffp-contract=off',):
        if f not in flags: die('determinism flags lack ' + f)
    t = '\n'.join((hle / f).read_text(errors='replace') for f in ('ps2_gs.c', 'ps2_gsq.c', 'ps2_vu1.c'))
    for n in ('gif_feed', 'ps2_gs_gif_run', 'ps2_gs_path3', 'ps2_gif_path1', 'ps2_gsq_gif'):
        if not re.search(r'\b' + n + r'\s*\(', t): die('raw GIF path is missing ' + n)
    if 'ps2_gif_path1(m, qaddr)' not in (hle / 'ps2_vu1.c').read_text(errors='replace'): die('VU1 XGKICK does not go down the raw GIF path')
    gen = (Path(__file__).parent / 'vu1native.py').read_text(errors='replace')
    if 'set(A) != set(B)' not in gen: die('vu1native.py merge_variants can fold programs with different reaches')
    if 'def full_reach' not in gen or 'extra_starts' not in gen[gen.index('def full_reach'):gen.index('def full_reach') + 400]: die('vu1native.py does not key on dynamic jump starts')
    v = (hle / 'ps2_vu1.c').read_text(errors='replace')
    if not re.search(r'for \(uint32_t k = 0; k < 2048; k\+\+\) \{ uint64_t w; memcpy\(&w, imem\(m\) \+ 8 \* k, 8\); h = ', v): die('VU1 capture does not key on the full VU1 memory image')
    print(f'core gate (pre): pass, {len(files)} native VU1 programs, {len(blks)} ELF blocks 100% covered, raw GIF path present, generator rules hold')

def post(core):
    data = open(core, 'rb').read(); KICK = 'ps2_vu1_kick'
    for s in (b'vu1_run_interp', b'vu1_run_fast', b'vu1_verify_run', b'pre-decoded fast path', b'nimbus_ps2_vu1_interp'):
        if s in data: die('interpreter fallback found in the compiled core: ' + s.decode())
    if data[:2] == b'MZ':
        p = subprocess.run([tool('llvm-objdump'), '-p', core], capture_output=True, text=True).stdout
        if KICK not in p: die('core does not import ' + KICK)
        print('core gate (post): pass, imports', KICK, '(Windows import table)'); return
    und = subprocess.run([tool('llvm-nm'), '-D', '--undefined-only', core], capture_output=True, text=True).stdout
    if not re.search(r'\b' + KICK + r'\b', und): die('core does not import ' + KICK)
    dis = subprocess.run([tool('llvm-objdump'), '-d', '--no-show-raw-insn', core], capture_output=True, text=True).stdout
    calls = len(re.findall(r'\b(?:call[a-z]*|bl?|jmp[a-z]*)\s+[0-9a-fx]+\s+<' + KICK + r'(?:@plt)?[+>]', dis))
    if not calls: die('core imports ' + KICK + ' but never calls it')
    print('core gate (post): pass,', calls, 'call sites to', KICK, ', no interpreter symbols')

if __name__ == '__main__':
    if sys.argv[1] == 'pre': pre(*sys.argv[2:5])
    elif sys.argv[1] == 'post': post(sys.argv[2])
    else: sys.exit('usage: core_gate.py pre LIFTDIR HLE DETFLAGS | post CORE')
```

**Listado — 15. host-n6/nimbushost-ps2.c lines 220–267 — Lector de scripts de mando** (C · 48 líneas)

```c
static void pad_apply(Ps2Machine* m, uint16_t buttons, const uint8_t analog[4]) {
  m->pad_buttons[0] = buttons;
  memcpy(m->pad_analog[0], analog, 4);
  ps2_pad_pressure_from_buttons(buttons, m->pad_pressure[0]);
}
static void pad_script_step(Ps2Machine* m, Host* h) {
  /* lines: "<frame> <buttons-hex active-low> [LX LY RX RY]" (analog hex, 80 = centre; omitted = centred); a line applies from its
   * frame on. Button word = Sony paddata order: 0800 START 0100 SELECT 1000 UP 4000 DOWN 8000 LEFT 2000 RIGHT 0040 CROSS 0020 CIRCLE
   * 0080 SQUARE 0010 TRIANGLE 0004 L1 0008 R1 0001 L2 0002 R2 0200 L3 0400 R3 (a pressed bit is 0). Pressure bytes follow the buttons. */
  while (h->pad_script && m->frame >= h->next_pad_frame) {
    if (h->next_pad_frame != UINT64_MAX) {
      pad_apply(m, h->next_pad_buttons, h->next_pad_analog);
      ps2_log(m, "pad script: frame %" PRIu64 " buttons %04x analog lx %02x ly %02x rx %02x ry %02x", m->frame, h->next_pad_buttons,
              h->next_pad_analog[2], h->next_pad_analog[3], h->next_pad_analog[0], h->next_pad_analog[1]);
    }
    char line[160]; unsigned long long fr; unsigned b, lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
    h->next_pad_frame = UINT64_MAX;
    while (fgets(line, sizeof line, h->pad_script)) {
      if (line[0] == '#' || line[0] == '\n') continue;
      int n = sscanf(line, "%llu %x %x %x %x %x", &fr, &b, &lx, &ly, &rx, &ry);
      if (n == 2 || n == 6) {
        h->next_pad_frame = fr; h->next_pad_buttons = (uint16_t)b;
        h->next_pad_analog[0] = (uint8_t)rx; h->next_pad_analog[1] = (uint8_t)ry; h->next_pad_analog[2] = (uint8_t)lx; h->next_pad_analog[3] = (uint8_t)ly;
        break;
      }
      if (n >= 1) fprintf(stderr, "pad script: bad line (want '<frame> <hex>' or '<frame> <hex> LX LY RX RY'): %s", line);
    }
    if (h->next_pad_frame == UINT64_MAX) { fclose(h->pad_script); h->pad_script = NULL; }
  }
}

/* after a state load the script resumes after the lines already applied (frames <= the state's frame) */
static void pad_script_seek(Host* h, uint64_t frame) {
  if (!h->pad_script) return;
  char line[160]; unsigned long long fr; unsigned b, lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
  h->next_pad_frame = UINT64_MAX;
  while (fgets(line, sizeof line, h->pad_script)) {
    if (line[0] == '#' || line[0] == '\n') continue;
    int n = sscanf(line, "%llu %x %x %x %x %x", &fr, &b, &lx, &ly, &rx, &ry);
    if ((n == 2 || n == 6) && fr > frame) {
      h->next_pad_frame = fr; h->next_pad_buttons = (uint16_t)b;
      h->next_pad_analog[0] = (uint8_t)rx; h->next_pad_analog[1] = (uint8_t)ry; h->next_pad_analog[2] = (uint8_t)lx; h->next_pad_analog[3] = (uint8_t)ly;
      return;
    }
    lx = ly = rx = ry = 0x80;
  }
  fclose(h->pad_script); h->pad_script = NULL;
}
```

**Listado — 16. tools/nimbus-lifter-ps2/fight_gate.py — Prueba de combate vinculada a un solo núcleo** (Python 3 · 46 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""fight_gate.py record GAME CORE NATIVE_C SAVE_DIR RUN_DIR... [--platform P] | fight_gate.py check GAME CORE [--platform P]     P = linux | windows | android
1.9: each platform core has its own proof file GAME-P.txt (the same evidence rules for every platform; a proof names one exact core). Without --platform the old single file GAME.txt is used.
Owner 2026-11-08: static ELF coverage only sees the blocks in the ELF. A PS2 core is NOT valid until it has booted with a valid save, played real 3D fights,
had every runtime VU1 memory image and dynamic jump start captured and compiled in, and finished full-length fights with zero traps.
Each RUN_DIR holds out.txt, err.txt and frames.txt (the frame count the run was asked for) and fight.ok (written only after a human or agent has looked at a screenshot of a real 3D fight from that run).
record writes ~/nimbus-builds-proof/GAME.txt; check fails unless that proof names this exact core."""
import hashlib, re, sys
from pathlib import Path
PROOF = Path.home() / 'nimbus-builds-proof'
PLATFORMS = ('linux', 'windows', 'android')
# The fight gate table (2.4): each PS2 game with runtime fight proofs and its real save folder (the seed every proof
# boots with; the same names as in the recorded proofs, ~/nimbus-builds-proof/*.txt "save" lines). record refuses another folder for a game listed here.
SAVE_NAMES = {'SLUS21442': 'BASLUS-21442SDBZ', 'SLUS21678': 'BASLUS-21678DBZT3', 'SLES55605': 'BESLES-55605NARUTO5', 'SLPS25499': 'BISLPS-25499-sys'}
platform = None
if '--platform' in sys.argv:
    i = sys.argv.index('--platform'); platform = sys.argv[i + 1] if i + 1 < len(sys.argv) else ''; del sys.argv[i:i + 2]
    if platform not in PLATFORMS: sys.exit('FIGHT GATE FAILED: unknown platform ' + platform)
def sha(p): return hashlib.sha256(open(p, 'rb').read()).hexdigest()
def die(m): sys.exit('FIGHT GATE FAILED: ' + m)
if sys.argv[1] == 'record':
    game, core, nat, save = sys.argv[2:6]; runs = sys.argv[6:]
    if not runs: die('no fight runs given')
    s = Path(save); 
    if s.name == 'seed' or not re.match(r'B[AEI]S', s.name) or not any(s.iterdir()): die('save folder must be the game\'s real save name, got ' + s.name)
    if game in SAVE_NAMES and s.name != SAVE_NAMES[game]: die(f'{game}: the save folder must be {SAVE_NAMES[game]} (the fight gate table), got {s.name}')   # PS2 save folder: B + region (A USA, E Europe, I Japan) + product code (2.2: UN5's is BESLES-55605NARUTO5)
    lines = []
    for r in runs:
        d = Path(r); out = (d / 'out.txt').read_text(errors='replace'); err = (d / 'err.txt').read_text(errors='replace'); want = int((d / 'frames.txt').read_text().strip())
        m = re.findall(r'total traps (\d+); frames (\d+)', out)
        if not m: die(f'{r}: no end-of-run line')
        traps, got = map(int, m[-1])
        if traps or re.search(r'no compiled program|LOUD TRAP', err): die(f'{r}: traps {traps}')
        if got < want or 'HALTED' in out[out.rfind('total traps'):][:120]: die(f'{r}: stopped at frame {got} of {want}')
        if not (d / 'fight.ok').is_file(): die(f'{r}: no fight.ok, nobody has confirmed a real 3D fight in a screenshot')
        lines.append(f'run {d.name} frames {got} traps 0 fight confirmed')
    PROOF.mkdir(exist_ok=True); (PROOF / (f'{game}-{platform}.txt' if platform else f'{game}.txt')).write_text((f'platform {platform}\n' if platform else '') + f'core_sha256 {sha(core)}\nvu1_native_sha256 {sha(nat)}\nsave {s.name}\n' + '\n'.join(lines) + '\n'); print('fight gate: recorded', len(lines), 'runs for', game)
elif sys.argv[1] == 'check':
    game, core = sys.argv[2:4]; p = PROOF / (f'{game}-{platform}.txt' if platform else f'{game}.txt')
    if platform == 'windows' and not p.is_file() and (PROOF / f'{game}.txt').is_file(): p = PROOF / f'{game}.txt'   # the first proof (1.9, Windows core) predates per-platform files; it still has to name this exact core
    if not p.is_file(): die(f'{game}: no fight proof' + (f' for the {platform} core' if platform else '') + ', core has not completed the runtime fights')
    t = p.read_text()
    if f'core_sha256 {sha(core)}' not in t: die(f'{game}: fight proof is for a different core')
    print('fight gate: pass', game)
else: sys.exit(__doc__)
```

---

<!-- Capítulo 4: Cómo acelerar un núcleo elevado -->

*Capítulo 4 · Nimbus Lifter*

# Cómo acelerar un núcleo elevado

Un núcleo elevado que aguanta un combate es correcto, no rápido. Este capítulo muestra cómo hicimos rápidos nuestros núcleos sin perder ni un solo bit de exactitud. Mide primero, arregla la arquitectura, añade rutas rápidas en el Nimbus Lifter, escribe nativas a mano donde el perfil lo indique y termina con PGO y BOLT. El eje es C19B, el núcleo de GameCube que marcó el estándar para los otros 23.

GameCube · C19B · Game Boy Advance · PSP · PlayStation 2 · Cifras de antes y después de ports publicados · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## Mide antes de tocar nada

Cada palanca de este capítulo se conservó o se descartó por una cifra, y la cifra tiene reglas. Se miden cinco cosas, y cada una tiene una función.

| Medida | Qué decide | Cómo |
|---|---|---|
| **Fps del juego sin límite** | Si un cambio se conserva | Sin ritmo fijo, ajustes iguales, A/B contra la compilación anterior al cambio |
| **Fps estables (con ritmo fijo)** | Si entra en una versión publicada | A través del lanzador real, con límite; debe mantener la tasa original del juego |
| **Picos y caídas** | Si se siente bien | Serie de fps por segundo: media, p95, el segundo completo más bajo, pico y el 1% más bajo (1000 / p99 del intervalo entre fotogramas) |
| **Tiempos de fotograma** | Si la media miente | p50, p99, máximo y cada fotograma que excede el presupuesto (16.7 ms a 60, 33.3 ms a 30), listado con su instante |
| **En qué se va el tiempo** | Qué cambiar después — nunca el veredicto | GPU por pasada y CPU por hilo, en una ejecución de desarrollo aparte |

> **Reglas para una cifra fiable**
>
> 1. **Solo combates sostenidos.** Nunca menús, logos ni demos de atracción. Informa de la media de ventanas de 300 fotogramas, nunca de un pico.
> 2. **A/B emparejado.** La misma repetición, escala, paquete, reloj fijado y el mismo tamaño real en píxeles de la swapchain; revisa la línea de tamaño del framebuffer del renderizador en ambas ejecuciones.
> 3. **Intercala A B B A**, enfría entre brazos, cambia una palanca cada vez y no pongas nada más pesado en la máquina cronometrada.
> 4. **Fps del juego, no porcentajes de velocidad.** Compara primero las instrucciones por fotograma, núcleo simple contra núcleo simple; las diferencias de fps en vivo por debajo de aproximadamente un 5% no son resultados.
> 5. **El perfilado se elimina al compilar lo que cronometras.** En Gundam vs. Gundam, el perfilado costaba 174 frente a 187 fps a 1x.
> 6. **Conserva el último mejor resultado demostrado.** Una palanca que no lo supera no se conserva, por ingeniosa que sea.

```bash
# the guided runner: uncapped, paced and instrumented legs in order, with an A1 B1 B2 A2 array
tools/nimbus-bench/perf_pass/perf_pass.sh run PLAN.json

# the canonical stats (1% low, nearest-rank p95, full-second buckets, over-budget list)
tools/releases/2.4/perf66.py

# Android fight: fps per 300 frames, GPU ms, clocks and temperature
SER=... SCALE=2 PACK=1 tools/android/device_fight.sh TAG GAME PAD STOP_FIELD
```

> **Una trampa real: menos instrucciones, menos fps**
>
> C19B eliminó el 8.7–9.3% de las instrucciones por fotograma del hilo de CPU respecto a C18B. Aun así, su media de fps en una ejecución de 30 segundos fue 300.6 frente a 326.2, en un portátil que estaba a 88–97 °C; su p95 y su pico fueron más altos. El calor, no el código, fijó la media. Por eso existen las reglas de arriba.

*Sección 02 · La escalera*

## El orden del trabajo

Primero la arquitectura; los núcleos finales, al final. Las grandes mejoras casi nunca fueron pasadas del compilador: fueron una tormenta de bloqueos, una ruta de texturas, una máscara de framebuffer, una pasada del renderizador que hacía el doble de trabajo. El trabajo del compilador llega cuando eso está arreglado, y PGO y BOLT van al final porque fijan en el binario el código exacto con el que se entrenaron.

*Figura 1 — La escalera. Cada peldaño conserva los digests de fotograma del peldaño inferior, o no se conserva.*

> Etiquetas del diagrama: ESCALERA DE VELOCIDAD · CADA PELDAÑO, EXACTO ANTES DEL SIGUIENTE · 01 · MEDIR · A/B sin límite en · un combate sostenido · 02 · ARQUITECTURA · Runtime, renderizador, · bloqueos, ruta ligera · 03 · RUTAS RÁPIDAS · En el Nimbus Lifter · y el renderizador · 04 · NATIVAS A MANO · Solo código caliente, · prueba de diferencias · 05 · PGO · Entreno: repeticiones · con digests fijados · 06 · BOLT · Sobre el núcleo PGO, · revisa tablas de salto · PGO y BOLT exigen la arquitectura congelada: la cadena de publicación solo los ejecuta con una confirmación explícita de arquitectura congelada.

### De dónde salieron de verdad las grandes mejoras

| Juego | Palanca | Antes → después | Tipo |
|---|---|---|---|
| [PS2] Super DBZ | Una máscara de framebuffer de 1 bit tratada como si no hubiera máscara | Combate en RP5: de unos 6 → 60 fps; renderizado 167 → 6.38 ms | Renderizador |
| [PS2] Infinite World | Prueba de alfa de destino con stencil + mezcla exacta | Pasadas de sombra 502 → unas 32 por fotograma; portátil 30 → 58 fps a 1x | Renderizador |
| [PS2] Infinite World | Corrección del join del hilo de trabajo gráfico (tormenta de bloqueos) | Tiempo de consola por fotograma en RP5: −11 a −21% | Runtime |
| [PS2] Tenkaichi 3 | Ruta ligera de datos de fotograma | 2,326 → 449 KB por campo; 97.6 → 232.6 fps a 2x | Runtime |
| [PS2] Ultimate Ninja 5 | Cinco palancas del renderizador y de VU1 | Portátil 63 / 53 / 41 → 130 / 111 / 70 fps a 1x / 2x / 3x | Renderizador + lifter |
| [PSP] Ridge Racer 2 | Una sola pasada de doble fuente en lugar de dos | Ventana de 12 coches en RP5: 124.5 → 195 fps | Renderizador |
| [GBA] Supersonic Warriors | Tiempo de dispositivo perezoso (46k llamadas de avance por fotograma) | Recorrido del modo historia 14.5 → 10.7 s; unos 400 fps con una sola consola | Host |
| [GC] Sagas | GX directo en lugar de una FIFO | El trabajo de la FIFO suponía el 14.5% del hilo de CPU | Arquitectura |
| Como referencia | PGO + BOLT | Ridge Racer 2: −3.7% / −6.4% de CPU por campo en Linux; Tenkaichi 3 en RP5: ninguna mejora medible (limitado por la GPU) | Compilador |

*Sección 03 · GameCube · El estándar*

## El estándar: C19B, peldaño a peldaño

C19B es el núcleo de Sagas con el que se midieron todos los demás núcleos. Es una biblioteca nativa x86-64 que el host carga en lugar de la CPU de la consola: 9,969 funciones del invitado, 155 MB tras BOLT. Budokai y Budokai 2 usan la misma receta. Cada peldaño de abajo se conservó solo después de que las repeticiones coincidieran con los hashes de RAM de referencia.

| Peldaño | Qué hace | Medido |
|---|---|---|
| **Primer núcleo simple** | Una función de C por cada función del invitado, nada más | 57 fps sin límite a 1x |
| **Generador de código** | Registros del invitado en variables locales de C, presupuestos de bucle, el campo de condición 0 en su propia variable local, escrituras agrupadas al gather pipe; 42,089 llamadas convertidas en directas | Alrededor del 413% del tiempo real |
| **Pasadas de cabecera** | `fpfast`, `f32bits`, una guarda de empates de FMA, el contador de ciclos en un registro (`dcreg`), una guarda en línea | `fpfast` por sí solo: −3.1% de ciclos; todas juntas: −8.3% de ciclos, −4.6% de instrucciones, −38.7% de fallos de caché de instrucciones; C17: 297 fps a 1x, 165.7 a 5x |
| **Dos nativas a mano** | Funciones calientes reescritas y verificadas con la prueba de diferencias (sección 07) | −9.7% de ciclos, −10.5% de instrucciones |
| **MMIO primero** | Los registros de hardware se alcanzan directamente en lugar de pasar por la ruta de fallos, guiado por un perfil de fallos | Budokai: 21,265,451 fallos en el arranque → 0 |
| **GX directo** | Las escrituras GX se convierten en registros tipados en un anillo de 32 MiB; sin decodificador de FIFO en el renderizador | C18B: 346 fps a 1x, 185 a 5x |
| **Thunks de llamada** | Una pequeña función por cada función llamada; un punto de llamada pasa de unos 200 bytes a unos 15 | −3.1 a −5.5% de instrucciones por fotograma |
| **Fastmem desnudo** | Lecturas y escrituras del invitado sin ninguna bifurcación por acceso; un acceso fallido provoca un fallo y el host lo ejecuta sobre el modelo de hardware | Sección de texto del núcleo 164.7 → 103.3 MB (−37.3%); se conservó como base más ligera, no por los fps |
| **Receta de publicación de C19B** | Clang `-O2`, x86-64-v3, ThinLTO, solo PGO de IR con 17 perfiles de repeticiones, BOLT a partir de 15 repeticiones muestreadas (ext-tsp, cdsort, división caliente/fría, ICF; tablas de saltos: 0 en riesgo, 0 rotas) | 301–317 fps a 1x, 172 a 5x (C15B: unos 185 y 98) |

**Por qué -O2 y por qué solo PGO de IR.** Frente a la receta anterior, `-O2` sustituyó a `-O3`, y los perfiles solo de IR superaron a los de IR más perfiles sensibles al contexto antes de BOLT. Todo el entrenamiento sale de repeticiones exactas, así que no hace falta ningún jugador. La contracción de punto flotante está desactivada y no hay fast-math: la exactitud es el contrato.

**En tiempo de ejecución.** El host mapea el código del núcleo en páginas de 2 MiB y fija el hilo de CPU a un núcleo rápido del procesador, apartando de él los demás hilos. Las interrupciones solo se atienden en los límites de despacho, y los bucles de inactividad se saltan mediante un `idle_pc` por juego. En Arrival a 1x, el hilo de CPU es el más ocupado; a 5x, el límite lo pone la GPU.

```bash
# the chain stages that produced C19B live in the GameCube front end of the Nimbus Lifter
tools/nimbus-lifter-gc/chain/stage_b.py      # code generator (cg/ passes: regalloc, loopbudget, cr0, gpbatch, callproto ...)
tools/nimbus-lifter-gc/chain/stage_d.py      # header passes (fpfast, fmatie, f32bits, dcreg, inlguard)
tools/nimbus-lifter-gc/chain/stage_cg12.py   # MMIO-first, fed by fm_profile.py from a NIMBUS_FM_DIAG=1 run
tools/nimbus-lifter-gc/chain/stage_f.py      # call thunks
tools/nimbus-lifter-gc/chain/release_game.sh # release recipe: PGO, BOLT, gates
```

*Sección 04 · Game Boy Advance*

## Game Boy Advance

La CPU de la GBA es pequeña, así que el lifter importó menos que el host y el compositor. La primera prueba pasó el 99.86% de su tiempo en un único switch de despacho, unos 235 µs por instrucción del invitado, y un solo archivo -O0 necesitó 6.9 GB para compilarse.

| Palanca | Dónde | Medido |
|---|---|---|
| **Compilación dividida** | `agb_native_recomp.py --block-size 64`, luego `agb_native_split_tu.py` (32 bloques por unidad) | Compila en 53 s con unos 200 MB por proceso, en lugar de un único archivo de 6.9 GB |
| **Núcleo de publicación -O2** | Opciones de compilación | Taiketsu 113 → 131 fps con una sola consola; Supersonic Warriors: digests idénticos y sin mejora en x86 |
| **Tiempo de dispositivo perezoso** | Host: los dispositivos avanzan bajo demanda en lugar de 46k llamadas por fotograma | Recorrido del modo historia 14.5 → 10.7 s; recorrido con cable link 62 → 43 s; unos 400 fps con una sola consola, unos 306 en la RP5 |
| **Rutas rápidas del host** | Taiketsu ejecuta 2.74x las instrucciones por fotograma de Supersonic Warriors | ×1.061, luego ×1.077; 153.1 fps en un combate de un jugador |
| **Pareja en hilos** | Dos consolas en dos hilos (`NIMBUS_AGB_PAIR_THREADS=0` vuelve a uno) | 76.8 → 123.9 fps renderizados a 8x; 10 de 10 ejecuciones idénticas, cero informes de condiciones de carrera |
| **El compositor resuelve una vez** | Renderizador: resuelve a 1x, muestrea a Nx | RP5 a 8x: 32 → 109–118 fps; combates tras seis pasos 47–50 → 133–162 fps |

Cada nivel debe dar los mismos digests por región de memoria (`agb_digest_compare.py`), y los cambios compartidos se vuelven a probar con el digest de Supersonic Warriors antes de integrarse.

*Sección 05 · PSP*

## PSP

| Palanca | Juego | Medido |
|---|---|---|
| **Omitir presentaciones repetidas; rellenar las copias de búfer hasta 4 KiB** | Tag Team | Alrededor de +30%; envío 4.4 → 1.6 ms; portátil a 6x 145 / 40 (1% más bajo) → 299 / 89–92 fps |
| **PGO del núcleo + ajustes del asignador de memoria de Android** | Tag Team | RP5 337 → 494 campos/s (+46%), sobre todo por el asignador; solo PGO, 1.5–6% |
| **Caché de registros y movimientos vectoriales en línea** | Todos los juegos de PSP (por defecto en `tools/nimbus-lifter-psp`; `--no-reg-cache` y `--no-vfpu-inline` los desactivan) | Pensado para los más de 10,500 puntos de llamada a funciones auxiliares del código elevado; no se registró una cifra de fps aislada |
| **Una sola pasada de doble fuente** | Ridge Racer 2 | RP5 124.5 → 195 fps; ventana más débil 38–42 → 147; digest final sin cambios |
| **Captura y perfilado eliminados de la compilación** | Gundam vs. Gundam | 174 → 187 fps a 1x, 182 → 191 a 4x |
| **PGO + BOLT** | Ridge Racer 2 | CPU por campo −3.7% / −6.4% en Linux, −2.5% / −3.0% en Windows (solo PGO), −1.6% / −0.8% en arm64 |

*Sección 06 · PlayStation 2*

## PlayStation 2

En PS2 dominan las unidades vectoriales y la ruta gráfica. El front end de PS2 del Nimbus Lifter obliga a cada opción activable a demostrar que, cuando no está activada, su salida queda idéntica byte a byte.

| Palanca | Juego | Medido |
|---|---|---|
| **Plegados en tiempo de elevación** — operaciones de macro VU0 y MMI en línea, FlushCache en línea, syscalls de la lista blanca sin etiquetas de reanudación | Infinite World | 81.45 → 62.35 ms por fotograma de combate, digests idénticos |
| **Generador nativo de VU1** — `vu1native.py`, indicadores SIMD sin bifurcaciones | Infinite World | Hilo de trabajo 5,619 → 1,087 ms por 300 fotogramas; del arranque al combate 424 → 129 s |
| **Nativas a mano de VU0** — `lift.py --hand` | Tenkaichi 3 | 28 rutinas 4.00% → 1.00% de las muestras; hilo del EE −18%; transformación en RP5 87.79 → 22.89 ns |
| **Forma rápida de VU1** — `vu1native.py --fast` con `vu1_fast.h` | Tenkaichi 3 | Hilo de VU1 27.5% → 11.7% de un núcleo del procesador; RP5 por ejecución 964 → 391 ns |
| **Salto de esperas activas** — `lift.py --spin-skip HEAD:BRANCH` | Yu Yu Hakusho | Tiempo real de la ruta de combate 223 → 101 s; serie de digests 130 / 130 iguales |
| **PGO + BOLT** | Tenkaichi 3 en RP5 | 4.695 / 4.654 → 4.613 (PGO) → 4.645 / 4.667 ms (BOLT): ninguna mejora medible, el dispositivo está limitado por la GPU |

> **Cómo se prueban las palancas de PS2**
>
> `vu1diff.sh` compara el VU1 nativo con el modelo exacto (6,000 de 6,000 ejecuciones de Infinite World idénticas). `vu1same.sh` compara bit a bit: todo el estado de VU1, toda la memoria de datos, cada kick y cada trap (forma rápida de Tenkaichi 3: 3,000 y 9,282 ejecuciones, 0 difieren). El fuzzing también se ejecuta en arm64, y el flujo de paquetes GS de un combate entero se compara por hash. La compuerta del núcleo y la compuerta de combate del capítulo 3 siguen aplicándose a cada núcleo más rápido.

*Sección 07 · Nativas a mano*

## Nativas a mano, con exactitud demostrada

Una nativa a mano es un reemplazo escrito por una persona para una función elevada caliente. Solo vale la pena escribirla donde el perfil dice que está el tiempo: en Tenkaichi 3, el código elevado era el 7.83% del tiempo de CPU, y lo mejor que podía lograr un reemplazo era el 1.87%.

**Exacta en una región declarada, declina fuera de ella.** Una nativa enlazada con `lift.py --hand` devuelve 1 cuando se ejecutó y 0 cuando declinó; con 0 se ejecuta su gemela elevada. Así, una nativa puede cubrir solo el caso común y aun así no equivocarse nunca.

**La prueba de diferencias.** `hy_diff` ejecuta la nativa y la elevada en paralelo y compara bit a bit los 1,312 bytes del contexto y cada página de memoria tocada, con las páginas no tocadas marcadas como inaccesibles. Las reescrituras de GameCube ejecutan 2,000 casos con dos semillas; `f32bits` se probó con todas las 232 entradas.

**Demuestra que la prueba puede fallar.** `hy_diff_proof.sh` compila variantes deliberadamente erróneas de una nativa y comprueba que la prueba de diferencias las detecta. Una prueba que nunca ha fallado no demuestra nada.

**Demuestra que es opcional.** `hy_regress.sh` vuelve a elevar los juegos publicados y compara los hashes de su código fuente, de modo que queda demostrado que añadir una nativa a un juego no cambia la salida de ningún otro.

*Sección 08 · Últimos peldaños*

## PGO y BOLT, al final

PGO enseña al compilador qué rutas son calientes; BOLT reorganiza el binario terminado según el uso medido. Ambos están atados al código exacto con el que se entrenaron, así que llegan cuando todo lo demás está congelado.

**PGO con digests fijados.** ```bash
pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE TOOLS   # -> core.profdata + PGO.txt
pgo_core.sh build SPLITDIR core.profdata OUTDIR -O2
```

Cada ejecución de entrenamiento debe reproducir su digest esperado, o el entrenamiento se detiene. La compilación borra el núcleo si el compilador informa de un perfil desactualizado, una discrepancia de hash o un cambio en el flujo de control.

**BOLT con las tablas de saltos revisadas.** ```bash
perf record -e cycles:u -c 2000000 -j any,u -t PID
perf2bolt -p perf-N.data -o perf-N.fdata --lite --strict=0 CORE; merge-fdata ...
jt_boundary.py CORE skip-jt.txt
llvm-bolt CORE -o GAME.so -data=perf.fdata -reorder-blocks=ext-tsp \
  -reorder-functions=cdsort -split-functions -split-all-cold -split-eh -icf=1 -skip-funcs=...
jt_boundary.py GAME.so --all   # exit 3 = a broken table: the output is refused
```

> **Cómo demostrar que un núcleo final está realmente optimizado**
>
> `core_opt.py check GAME PLATFORM CORE` detecta BOLT en el propio núcleo (su sección de texto original sobrevive a strip) y PGO a partir de un registro escrito al compilar que vincula este núcleo exacto con el perfil que lo construyó. Los núcleos PE de Windows solo admiten PGO. En ARM, `arm_check.py` comprueba después de BOLT los saltos calculados, los stubs de salto largo y las reglas del cargador.

| Juego | Paso | Medido |
|---|---|---|
| Sagas (GC) | Solo BOLT | −5% de ciclos del hilo de CPU; −7% con páginas de código de 2 MiB |
| Sagas (GC) | PGO + BOLT (C17 frente a C16) | Instrucciones −9.2% / −9.8%; fps en el portátil dentro del ruido; repetición en ARM +5.5% en RG Slide, +6.5% en RP5 |
| Ridge Racer 2 (PSP) | PGO con 42 ejecuciones | −3.7% / −6.4% de CPU por campo (Linux); BOLT 1.2% más lento que solo PGO en la Slide |
| Tenkaichi 3 (PS2) | PGO + BOLT en RP5 | Ninguna mejora medible: el núcleo ocupa unos 4.7 de 33 ms |

Un resultado plano se conserva igualmente: en las consolas portátiles, el mismo fotograma con menos CPU significa menos calor y menos batería, así que la eficiencia se mantiene aunque los fps estén limitados.

*Sección 09 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Núcleos finales antes de cerrar la arquitectura** *(PS2 · Tenkaichi 3)* Se firmaron núcleos con PGO y BOLT y luego se descubrió que les faltaban los hooks de vista por jugador. Se descartaron ambas pasadas, una versión candidata y horas de pruebas. Ahora PGO y BOLT necesitan una confirmación explícita de arquitectura congelada.

- **2. Una tabla de saltos de BOLT que apuntaba al relleno** *(GC · Sagas)* BOLT interpretó una entrada que apuntaba al fragmento frío contiguo de una función como "fin de función" y la dejó apuntando al relleno; el núcleo se caía hacia el campo 6,040. Ahora `jt_boundary.py` omite esas funciones y rechaza una salida rota.

- **3. BOLT rompió un salto calculado en ARM** *(PSP · Ridge Racer 2)* La primera salida de BOLT para arm64 movió una función con salto calculado. `arm_check.py` lo detectó; un núcleo posterior pasó 88 de 88 ejecuciones de la compuerta.

- **4. PGO entrenado con una sola escena** *(PSP · Gundam vs. Gundam)* Solo se perfiló el 3.2% de las funciones. Reentrenado con un combate de 18,400 campos desde el arranque: 6.1%.

- **5. Un glob perdió nueve de diez grabaciones** *(GC · entrenamiento de BOLT)* Las compilaciones antiguas cambiaron de sitio y el conjunto de entrenamiento se encogió sin avisar. Ahora un manifiesto explícito de grabaciones detiene la ejecución si falta alguna.

- **6. Dieciséis horas de A/B en lugar de leer el código** *(PS2 · Tenkaichi 3)* Leyendo la ruta del renderizador se encontró la ruta ligera que llevó 2x de 97.6 a 232.6 fps. Perfila primero y luego elige qué reescribir.

- **7. Fps citados de menús y de ventanas distintas** *(Windows · 2.x)* Una cifra alta salió de tramos de logos y menús con otro tamaño de ventana. Solo combates sostenidos, y revisa la línea del tamaño del framebuffer.

- **8. Las etiquetas resegmentaron la temporización de VU** *(PS2 · línea de trabajo VU)* Las etiquetas de entrada añadidas a un programa ya probado hicieron que 5,346 de 42,671 ejecuciones difirieran del modelo exacto. De ahí `vu1native.py --baseline`.

- **9. Correcto en x86, erróneo en ARM** *(PS2 · Tenkaichi 3)* Una máscara de carriles en la forma rápida de VU1 perdía el bit S persistente solo en NEON. El fuzzing en la RP5 lo encontró. Ejecuta también en arm64 cada prueba de diferencias.

- **10. La primera pasada del contador de ciclos no era exacta** *(GC · Sagas)* Las salidas por caída (fall-through) perdían cargos de ciclos y 12 palabras de RAM diferían. Sincronización al final de cada cuerpo, más un verificador estático.

- **11. Un hilo de audio chocó con el salto de inactividad** *(GC · Sagas)* Un plazo de mezcla de 4 ms en tiempo del invitado se topó con un salto de inactividad que cubre el tiempo del invitado de golpe: 41,622 esperas y −9.3% de fps. El hilo sigue desactivado.

- **12. Un núcleo PGO de una elevación anterior** *(PSP · Tag Team)* Saltaba un trap en el menú Customize. Una sola elevación canónica por versión publicada, y la compilación rechaza un perfil obsoleto.

- **13. Una tasa de presentación pico tomada por una mejora** *(PS2 · 1.8)* Un shader ligero mostraba 79.8 / 119.7 fps en el pico mientras las medias de la ejecución completa pasaban de 60.2 a 57.1. Deciden las medias de ventanas sostenidas.

- **14. "Sin paquete" seguía usando el paquete** *(Ejecutor de Android)* Los ajustes volvían a activar un paquete vinculado, así que los brazos del A/B diferían. Ahora el ejecutor escribe explícitamente el interruptor de paquete desactivado.

*Sección 10 · Trae tu propio lifter*

## Lo que puedes copiar ya mismo

A ninguna de las salvaguardas de este capítulo le importa qué lifter emitió el C. Ponlas alrededor de cualquier núcleo que se compile desde C y el trabajo habitual de velocidad dejará de romper juegos.

**El bucle de combate A B B A.** Sin límite, emparejado, intercalado y enfriado, sobre un combate sostenido, con las estadísticas que calcula `perf66.py` en `timing_stats` (impresa en la sección 11).

**Nativa o declinar.** El contrato de devolver 1 o 0 de las nativas a mano, la prueba de diferencias en paralelo y la demostración con mutantes de que la prueba puede fallar.

**PGO fijado por digest.** `pgo_core.sh`: ejecuciones de entrenamiento que deben reproducir sus digests y una compilación que rechaza un perfil obsoleto.

**BOLT en el que puedes confiar.** `jt_boundary.py` antes y después de BOLT, `arm_check.py` en ARM y `core_opt.py` para demostrar que un núcleo final es lo que dice ser.

*Sección 11 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Cada listado es un archivo completo de Nimbus tal como lo usan los ports publicados, salvo el extracto de `perf66.py`, que es su función `timing_stats` completa. Se acortaron los comentarios que nombraban líneas de trabajo internas, revisores o máquinas; no se cambió ninguna línea de código. Las rutas son relativas a la carpeta de la herramienta o al árbol de código fuente.

**Listado — 1. tools/releases/2.4/perf66.py lines 150–177 — timing_stats** (Python 3 · 26 líneas)

```python
def timing_stats(ms, target):
    """Recompute the pass summary from unrounded, successive game-picture intervals."""
    n = len(ms)
    ordered = sorted(ms)
    duration = math.fsum(ms) / 1000
    # Full seconds only; count each frame at its interval's endpoint, in (start, end].
    seconds = [0] * int(duration)
    elapsed = 0.0
    budget = 1000 / target
    over = []
    for interval in ms:
        if interval > budget:
            over.append((elapsed / 1000, interval))
        elapsed += interval
        bucket = max(0, math.ceil(elapsed / 1000 - 1e-10) - 1)
        if bucket < len(seconds):
            seconds[bucket] += 1
    p99 = ordered[min(n - 1, n * 99 // 100)]  # same reciprocal-p99 low as make_race_proof.py
    fps_sorted = sorted(seconds)
    return dict(frames=n, duration_s=duration, fps_avg=n / duration,
                fps_1pct_low=1000 / p99, fps_by_second=seconds,
                fps_mean_second=(sum(seconds) / len(seconds) if seconds else 0),
                fps_p95=(fps_sorted[(len(fps_sorted) * 95 + 99) // 100 - 1] if seconds else 0),  # nearest rank
                fps_min_second=min(seconds, default=0), fps_peak=max(seconds, default=0),
                frame_ms_p50=median(ordered), frame_ms_p99=p99, frame_ms_max=ordered[-1],
                over_budget_frames=len(over)), over
```

**Listado — 2. tools/nimbus-bench/unc_fps.py — Fps sin límite a partir del registro del host** (Python 3 · 26 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""unc_fps.py LOG [SECONDS]: game FPS and speed from a host log after a state load (uncapped.sh).
The PE token advances once per game frame, so tokens per wall second = game frames shown per second; speed% alone
is not comparable across emulators (an emulator may let emulated time run while it waits on its GPU thread, so its game
renders fewer frames per emulated second at high resolutions).
Prints "FPS SPEED P95 PEAK": the window's mean game fps and speed %, then the 95th percentile (nearest rank) and the
highest of its per-second game fps (one per host status line; owner 2026-10-26: every benchmark records the 95%
figure and the absolute peak with the mean)."""
import re, sys
w = float(sys.argv[2]) if len(sys.argv) > 2 else 30
on, rows = False, []
for l in open(sys.argv[1], errors='replace'):
    if l.startswith('[state] loaded'):
        on = True
    m = re.match(r'\[host\] t=([\d.]+)s emu=([\d.]+)s.* token=([0-9a-f]+)', l)
    if on and m:
        rows.append((float(m[1]), float(m[2]), int(m[3], 16)))
if len(rows) < 5:
    print('? ? ? ?'); sys.exit()
b = rows[0][0]; win = [x for x in rows if b + 3 <= x[0] <= b + 3 + w]
toks = sum((q[2] - p[2]) % 65536 for p, q in zip(win, win[1:]))
dt, de = win[-1][0] - win[0][0], win[-1][1] - win[0][1]
per_s = sorted(((q[2] - p[2]) % 65536) / (q[0] - p[0]) for p, q in zip(win, win[1:]) if q[0] > p[0])
p95 = per_s[min(len(per_s) - 1, max(0, -(-95 * len(per_s) // 100) - 1))] if per_s else 0.0
print(f'{toks / dt:.0f} {100 * de / dt:.0f} {p95:.0f} {per_s[-1] if per_s else 0:.0f}')
```

**Listado — 3. tools/nimbus-lifter-gba/agb_native_split_tu.py — Dividir el núcleo en unidades** (Python 3 · 55 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Split a generated native game module (agb_native_recomp.py --block-size N) into many translation units.

The generated file is one C file: a preamble (includes + static inline helpers), one static block function per
dispatch block, the block table, the outer dispatcher, and the program descriptor. One 60 MB translation unit is
slow to optimise; the block functions are independent, so they compile in parallel once they live in separate files.

Output: DIR/preamble.inc, DIR/blocks_<k>.c (block functions with external linkage), DIR/dispatch.c (prototypes,
table, dispatcher, descriptor), DIR/MANIFEST.txt (one C file per line, build order irrelevant). The semantics of
the generated code are unchanged; only linkage and file boundaries move. Qualification is unaffected (still none).

usage: agb_native_split_tu.py GENERATED.c OUTDIR [--blocks-per-tu N]
"""
import argparse, hashlib, os, pathlib, re, sys

BLOCK_RE = re.compile(r'^static NimbusAgbExit (\w+_block_\d+)\(')
TABLE_RE = re.compile(r'^typedef NimbusAgbExit \(\*NativeBlockDispatch\)')

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('generated'); p.add_argument('outdir'); p.add_argument('--blocks-per-tu', type=int, default=32)
    a = p.parse_args()
    if a.blocks_per_tu < 1: p.error('--blocks-per-tu must be >= 1')
    text = pathlib.Path(a.generated).read_text()
    lines = text.split('\n')
    starts = [i for i, l in enumerate(lines) if BLOCK_RE.match(l)]
    table = next((i for i, l in enumerate(lines) if TABLE_RE.match(l)), None)
    if not starts or table is None or table < starts[-1]:
        sys.exit('not a block-split generated module (no block functions / block table); regenerate with --block-size')
    preamble = lines[:starts[0]]
    names = [BLOCK_RE.match(lines[i]).group(1) for i in starts]
    bounds = starts + [table]
    out = pathlib.Path(a.outdir); out.mkdir(parents=True, exist_ok=True)
    for old in out.glob('blocks_*.c'): old.unlink()
    (out / 'preamble.inc').write_text('\n'.join(preamble) + '\n')
    files = []
    for k in range(0, len(starts), a.blocks_per_tu):
        chunk = range(k, min(k + a.blocks_per_tu, len(starts)))
        body = ['#include "preamble.inc"']
        for j in chunk:
            fn = lines[bounds[j]:bounds[j + 1]]
            fn[0] = fn[0][len('static '):]  # external linkage so dispatch.c can reference it
            body.extend(fn)
        name = f'blocks_{k // a.blocks_per_tu:03d}.c'
        (out / name).write_text('\n'.join(body) + '\n'); files.append(name)
    dispatch = ['#include "preamble.inc"'] + [f'NimbusAgbExit {n}(NimbusAgbCpu*,const NimbusAgbCpuHost*,uint64_t*);' for n in names] + lines[table:]
    (out / 'dispatch.c').write_text('\n'.join(dispatch)); files.append('dispatch.c')
    (out / 'MANIFEST.txt').write_text('\n'.join(files) + '\n')
    digest = hashlib.sha256(text.encode()).hexdigest()
    (out / 'SOURCE.sha256').write_text(f'{digest}  {os.path.basename(a.generated)}\n')
    print(f'{len(starts)} block functions -> {len(files) - 1} block TUs + dispatch.c in {out} (source sha256 {digest[:16]})')

if __name__ == '__main__':
    main()
```

**Listado — 4. games/SLUS21678/natives/vu1/vu1_fast.h — Funciones auxiliares de la forma rápida de VU1** (C · 122 líneas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// vu1_fast.h (Nimbus 2.1): helpers for the Budokai Tenkaichi 3 (SLUS-21678) VU1 programs that tools/nimbus-lifter-ps2/vu1native.py
// generates with its BT3-only opt-in `--fast DIR`. The generated vu1_native_common.h includes it after ps2_vu1_native.h; no other game's
// programs ever include it, so Infinite World and Super DBZ are untouched. Every helper has the same result bit for bit as the reference
// helper it replaces (ps2_vu1_native.h) on every input the VU1 can see, floats are PS2 bit patterns, there is no FMA and no host-specific
// float op: only the vector extensions the reference already uses plus the one SSE2 / NEON conversion each platform has. What differs from
// the reference is when work is done, never what is stored:
//
// 1. Lazy MAC / STATUS. The reference computes nmac = vn_mac(result, raw, dest) and nst = vn_status_of(nmac, nst) at every FMAC-class op.
//    None of the nine BT3 programs reads MAC or STATUS (no FMEQ / FMAND / FMOR / FSEQ / FSSET / FSAND / FSOR; the generator checks that
//    and refuses the lazy form otherwise), so the two registers matter only as the state the run leaves behind, and at every exit
//    (promote(all) + VN_EXIT) that state is
//        mac    = vn_mac of the LAST FMAC-class op the run executed, or the entry value when none ran
//        status = (entry & 0xFF0) | st(last) | (OR over every executed op of st(op)) << 6, or the entry value when none ran
//    (vn_status_of: low four bits replaced by this op's st, bits 6..9 are the sticky copy and only ever gain bits, bits 4, 5, 10, 11 are
//    never touched by an FMAC op; st(m) has one bit per MAC nibble that is non-zero: Z, S, U, O; vn_mac never sets U).
//    So only the last op's result and dest are kept (free: a register rename) and the sticky OR is kept as per-lane accumulators.
//    Two forms, picked per run by the wrapper from the entry STATUS:
//      F  tracks Z (result is +-0), S (sign bit of the result) and O (raw result is Inf / NaN), each over the op's dest lanes: exact for any entry STATUS.
//      O  tracks O only: exact when the entry STATUS already has the sticky Z and S bits (STATUS & 0xC0 == 0xC0), because OR-ing a bit that is
//         already set changes nothing. In a real run that is every run after the first FMAC op of the process.
//    O additionally skips the O bit of an op whose result feeds the next pair's accumulate op on the same four lanes (see VL_OP_L).
//    Trap exits (a loud trap: the machine stops) store the latest rather than the last promoted flags; no run of the game traps.
// 2. Vector forms of FTOI / ITOF / CLIPW (the reference converts lane by lane through a stack array: a store-forwarding stall each).
// 3. Range compare for the dispatcher (vl_covered): the reference counts matching pairs one by one with no early exit.
#pragma once
#include "ps2_vu1_native.h"
#include <string.h>

/* ---------------------------------------------------------------- lazy MAC / STATUS */
VN_INL v4u vl_dm(unsigned dest) { v4u m = { dest & 8 ? ~0u : 0u, dest & 4 ? ~0u : 0u, dest & 2 ? ~0u : 0u, dest & 1 ? ~0u : 0u }; return m; }   /* dest bit 8 = lane 0 (x) */
#define VL_DECL() v4f lmu_ = { 0.0f, 0.0f, 0.0f, 0.0f }, lmr_ = { 0.0f, 0.0f, 0.0f, 0.0f }; uint32_t ldm_ = 0, lhave_ = 0; \
  v4u lz_ = { 0, 0, 0, 0 }, ls_ = { 0, 0, 0, 0 }, lo_ = { 0, 0, 0, 0 }
/* the last op: result (for Z / S), raw result (for O), dest */
#define VL_LAST(UT, UR, DEST) lmu_ = (UT); lmr_ = (UR); ldm_ = (DEST); lhave_ = 1
/* F: every op contributes Z, S, O */
#define VL_OP_F(UT, UR, DEST) do { v4f ut_ = (UT), ur_ = (UR); v4u dm_ = vl_dm(DEST); VL_LAST(ut_, ur_, DEST); \
  lz_ |= (v4u)(((v4u)ut_ & 0x7FFFFFFFu) == 0u) & dm_; ls_ |= (v4u)ut_ & dm_; lo_ |= (v4u)(((v4u)ur_ & 0x7F800000u) == 0x7F800000u) & dm_; } while (0)
/* O: every op contributes O only (Z and S are already sticky in the entry STATUS) */
#define VL_OP_O(UT, UR, DEST) do { v4f ut_ = (UT), ur_ = (UR); v4u dm_ = vl_dm(DEST); VL_LAST(ut_, ur_, DEST); \
  lo_ |= (v4u)(((v4u)ur_ & 0x7F800000u) == 0x7F800000u) & dm_; } while (0)
/* L: the op contributes no O of its own. Used only for an op that writes ACC on all four lanes and is followed, in the next pair, by an op that reads ACC
 * and writes all four lanes (madda / madd / msuba / msub families): lane k of that op's result is acc[k] +- x[k] * y[k] (or the same sum with the product
 * folded), and a sum or difference with an Inf or NaN operand is Inf or NaN whatever the other operand is (Inf + finite = Inf, Inf + Inf = Inf, Inf - Inf = NaN,
 * NaN stays NaN), so an Inf / NaN lane in this op's result is an Inf / NaN lane in the next op's result, which sets the same O bit. With VN_SATURATE = 1 the
 * stored ACC would be folded to Fmax and the argument would fail, so there the op tracks O like any other. */
#if VN_SATURATE
#define VL_OP_L VL_OP_O
#else
#define VL_OP_L(UT, UR, DEST) do { VL_LAST(UT, UR, DEST); } while (0)
#endif
VN_INL uint32_t vl_mac(v4f mu, v4f mr, uint32_t dm, uint32_t have, uint32_t mac_in) { return have ? vn_mac(mu, mr, dm) : mac_in; }
VN_INL uint32_t vl_st(uint32_t m) { return (m & 0x000Fu ? 1u : 0u) | (m & 0x00F0u ? 2u : 0u) | (m & 0x0F00u ? 4u : 0u) | (m & 0xF000u ? 8u : 0u); }   /* the st of vn_status_of */
VN_INL uint32_t vl_status_f(uint32_t mac_last, uint32_t have, v4u z, v4u s, v4u o, uint32_t status_in) {
  /* VN_MASK4 needs lanes that are all ones or all zeros (arm64: it adds the bits 1, 2, 4, 8 of the lanes; x86 movmskps takes the sign bits): z and o are such masks, s holds raw result words
   * ORed together, so make its sign bits a mask first (found by the arm64 run of the harness: the S sticky bit was lost there) */
  uint32_t st_all = (VN_MASK4(z) ? 1u : 0u) | (VN_MASK4((v4u)((v4i)s < 0)) ? 2u : 0u) | (VN_MASK4(o) ? 8u : 0u);
  return have ? ((status_in & 0xFF0u) | vl_st(mac_last) | (st_all << 6)) : status_in;
}
VN_INL uint32_t vl_status_o(uint32_t mac_last, uint32_t have, v4u o, uint32_t status_in) {
  uint32_t st_all = VN_MASK4(o) ? 8u : 0u;   /* Z and S sticky bits are in status_in already */
  return have ? ((status_in & 0xFF0u) | vl_st(mac_last) | (st_all << 6)) : status_in;
}
#define VL_FINISH_F() { uint32_t ml_ = vl_mac(lmu_, lmr_, ldm_, lhave_, mac); v->r.mac = ml_; v->r.status = vl_status_f(ml_, lhave_, lz_, ls_, lo_, status); }
#define VL_FINISH_O() { uint32_t ml_ = vl_mac(lmu_, lmr_, ldm_, lhave_, mac); v->r.mac = ml_; v->r.status = vl_status_o(ml_, lhave_, lo_, status); }
#define VL_STICKY_OK(V) (((V)->r.status & 0xC0u) == 0xC0u)

/* ---------------------------------------------------------------- vector FTOI / ITOF / CLIPW */
#if defined(__SSE2__)
#include <emmintrin.h>
VN_INL v4i vl_cvtt(v4f x) { return (v4i)_mm_cvttps_epi32((__m128)x); }          /* truncate; out of range or NaN: 0x80000000 */
#elif defined(__aarch64__)
#include <arm_neon.h>
VN_INL v4i vl_cvtt(v4f x) { return (v4i)vcvtq_s32_f32((float32x4_t)x); }        /* truncate, saturating, NaN: 0 */
#else
VN_INL v4i vl_cvtt(v4f x) { v4i r; for (int k = 0; k < 4; k++) r[k] = (int32_t)x[k]; return r; }
#endif
/* vn_ftoi: x = src * sc; per lane: x >= 2^31 -> 0x7FFFFFFF, x <= -2^31 -> 0x80000000, otherwise the platform's scalar (int32_t)x (x86 cvttss2si, arm64 fcvtzs: the
 * same instruction family as the vector conversion, so NaN and the saturation of the platform agree lane by lane). 2147483647.0f is 2^31 as a float.
 * NaN note: the reference writes that last conversion as a C cast, whose value for a NaN lane is poison to the compiler, so what the reference's optimised code does with
 * a NaN FTOI input depends on the optimisation of the surrounding program (found by fuzzing: one case differed between the reference and its own literal twin, in a mode that
 * is not the VU1 thread's). This version always gives the hardware conversion (x86 0x80000000, arm64 0). No real program feeds a NaN to FTOI: a NaN needs an
 * Inf operand, or an integer bit pattern read as a float, and the BT3 programs do neither. */
#ifdef VL_NAN_CHECK   /* test builds only (tests/vu1bench.c): count FTOI inputs that are NaN, the one place where the reference's own result depends on the compiler (see the NaN note below) */
extern long vl_nan_ftoi;
#define VL_NAN_NOTE(X) do { v4i nn_ = (v4i)((X) != (X)); if (nn_[0] | nn_[1] | nn_[2] | nn_[3]) vl_nan_ftoi++; } while (0)
#else
#define VL_NAN_NOTE(X) do { } while (0)
#endif
VN_INL v4f vl_ftoi(v4f src, float sc) {
  v4f x = src * sc; VL_NAN_NOTE(x); v4i r = vl_cvtt(x); v4i big = (v4i)(x >= 2147483648.0f);
  r = (big & 0x7FFFFFFF) | (~big & r);
  return (v4f)r;
}
/* vn_itof: per lane (float)(int32_t) * sc; the vector conversion rounds in the current FP mode exactly like the scalar one */
VN_INL v4f vl_itof(v4f src, float sc) { v4i s = (v4i)src; v4f c = __builtin_convertvector(s, v4f); return c * sc; }
/* vn_clipw: the six clip bits (x > |w|, x < -|w|, y > |w|, y < -|w|, z > |w|, z < -|w|), bit 0 first; compares are ordered (NaN: false) like the scalar ones */
VN_INL uint32_t vl_clipw(v4f fs, float w) {
  v4f wv = vn_splat(fabsf(w)); v4f nw = -wv;
  v4i gt = (v4i)(fs > wv), lt = (v4i)(fs < nw);
  v4i lo = __builtin_shufflevector(gt, lt, 0, 4, 1, 5), hi = __builtin_shufflevector(gt, lt, 2, 6, 3, 7);
  return VN_MASK4(lo) | ((VN_MASK4(hi) & 3u) << 4);
}

/* ---------------------------------------------------------------- dispatcher: is the compiled program still in micro memory? */
/* A program is a list of ranges of consecutive pairs (words equal to the compiled ones) and a short list of single pairs compared under a mask (runtime
 * patched branch immediates; none in the BT3 programs). Same truth value as the reference's vn_coverage(...) == n, with an early exit. */
typedef struct VnRange { uint32_t pc, len; const uint64_t* raw; } VnRange;
typedef struct VnMasked { uint32_t pc; uint64_t raw, msk; } VnMasked;
VN_INL int vl_covered(const uint8_t* I, const VnRange* r, uint32_t nr, const VnMasked* mk, uint32_t nm) {
  for (uint32_t i = 0; i < nr; i++) if (memcmp(I + 8u * r[i].pc, r[i].raw, 8u * r[i].len)) return 0;
  for (uint32_t i = 0; i < nm; i++) { uint64_t w; memcpy(&w, I + 8u * mk[i].pc, 8); if ((w ^ mk[i].raw) & mk[i].msk) return 0; }
  return 1;
}

/* ---------------------------------------------------------------- exactness domain (added after the arm64 and -O0 runs)
 * Against the reference set built with the same compiler and flags the results are bit for bit equal for every run the game makes (12,282 recorded demo-fight runs, the digest
 * runs over the whole fight) and for all fuzz cases whose operands are finite normal numbers. Built at -O0, where every helper runs as written and nothing is folded, the two sets
 * are equal for ALL fuzz cases, Inf / NaN / denormal words and NaN payloads included. With optimisation on, the reference is not stable against its own other compiles for those
 * operands (x * 1.0f folds to x and skips the FTZ / DAZ flush of a denormal; the payload and sign of a NaN follow the operand order the register allocator picked; FTOI of a NaN is
 * a poison C cast), and the fast set differs from the reference in cases of the same kind. A change here is tested with tests/vu1bench.c: check on the real records, fuzzf and
 * fuzz at the shipped level and at -O0 (tests/mkrefdef.sh makes the reference for the -O0 comparison of the NaN-into-FTOI cases). */
```

**Listado — 5. tools/ps2hy/hy_diff_proof.sh — Demostrar que la prueba de diferencias puede fallar** (Bash · 20 líneas)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# hy_diff_proof.sh LIFTDIR ADDR "MUTANTS" [hy_diff args...]   (Nimbus 2.1; dev check)
# The mutation check of the EE difference test: the native bound at ADDR in LIFTDIR (a lift made with --hand) is built once as written
# (HY_MUTANT=0: hy_diff must find no difference) and once per number in MUTANTS (-DHY_MUTANT=n: a deliberately wrong variant compiled
# from the same file; hy_diff must find a difference). The proof natives under games/SLUS21678/natives/proof/ carry such variants.
# Prints one line per build and "hy_diff proof: PASS" only if the exact form passes and every variant is caught. env as hy_diff.sh.
set -uo pipefail
H=$(cd "$(dirname "$0")" && pwd)
L=$1; A=$2; MUT=$3; shift 3
ok=1
out=$(XDEF=-DHY_MUTANT=0 bash "$H/hy_diff.sh" "$L" --fn "$A" "$@" 2>&1); rc=$?
line=$(echo "$out" | grep -m1 'synthetic .* cases' | sed 's/^ *//'); capl=$(echo "$out" | grep -m1 'captured .* records' | sed 's/^ *//')
if [ $rc -eq 0 ]; then echo "exact $A: PASS ($line; $capl)"; else echo "exact $A: FAIL rc=$rc ($line; $capl)"; echo "$out" | grep -m3 '^DIFF'; ok=0; fi
for n in $MUT; do
  out=$(XDEF=-DHY_MUTANT=$n bash "$H/hy_diff.sh" "$L" --fn "$A" --verbose 1 "$@" 2>&1); rc=$?
  first=$(echo "$out" | grep -m1 '^DIFF\|breaks contract R3' | cut -c1-170); line=$(echo "$out" | grep -m1 'synthetic .* cases' | sed 's/^ *//' | cut -c1-120)
  if [ $rc -eq 1 ]; then echo "mutant $n: CAUGHT ($first) [$line]"; else echo "mutant $n: NOT CAUGHT rc=$rc [$line]"; ok=0; fi
done
if [ $ok = 1 ]; then echo "hy_diff proof: PASS"; exit 0; else echo "hy_diff proof: FAIL"; exit 1; fi
```

**Listado — 6. tools/nimbus-lifter-psp/pgo_core.sh — PGO fijado por digest** (Bash · 91 líneas)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# PGO build of the lifted core (Nimbus 1.6; see games/ULUS10537 notes). Bit-exactness: PGO only changes
# layout/inlining/branch decisions; the C semantics are fixed by determinism.flags (-ffp-contract=off ...), and the three
# script digests were checked identical on x86-64 Linux, Windows (llvm-mingw), RP5 and RG Slide (arm64, NDK r29 clang 21
# reading this LLVM-20 profile).
#
# usage: pgo_core.sh train SPLITDIR WORKDIR HOST ISO EXE PSP_TOOLS_DIR   -> WORKDIR/core.profdata (+ PGO.txt: sha256, inputs, digests)
#        pgo_core.sh build SPLITDIR PROFDATA OUTDIR [OPT=-O2]           -> OUTDIR/<SONAME> (build_lifted.sh with -fprofile-use)
# env:   CC (training build: a host-native clang, default clang-20; build: any clang >= the profile's LLVM version), PROFDATA_TOOL
#        (llvm-profdata-20), PGO_CUSTOMIZE_SEED/_INPUT/_DIGEST (train: optional Customize run, see below), NIMBUS_PSP_INCLUDE (runtime/nimbus-cpu-psp/include, as build_lifted.sh), JOBS, SONAME, LINKX (as build_lifted.sh).
#        PGO_HOST_ARGS (train, 2.0): host arguments used INSTEAD of `--exe EXE` in every training run, split on spaces, e.g. Ridge Racer 2:
#        PGO_HOST_ARGS="--exe-from-iso --rtc-base fixed" (pass any word as EXE; set the audio component path for a game that needs it
#        and give each PGO_RUNS line its SEED_DIR). Unset = `--exe EXE`, the Tag Team path, unchanged.
# The profile is a build input: keep it next to the release inputs and record its sha256 with the core's.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
# 2.0: the core name follows GAME_ID the way build_lifted.sh does (default ULUS10537 = libpsp_ulus10537.so); both are exported so the
# build_lifted.sh calls below name the core and pick the seeds the same way. Another game must bring its own training runs (PGO_RUNS).
GAME_ID=${GAME_ID:-ULUS10537}; : "${SONAME:=libpsp_$(echo "$GAME_ID" | tr 'A-Z' 'a-z').so}"; export GAME_ID SONAME
mode=${1:?usage: pgo_core.sh train|build ...}; shift
case $mode in
train)
  S=$1; W=$2; HOST=$3; ISO=$4; EXE=$5; P=$6; mkdir -p "$W/raw"; rm -f "$W"/raw/*.profraw
  LINKX="${LINKX:-} -fprofile-instr-generate" bash "$HERE/build_lifted.sh" "$S" "-O2 -fprofile-instr-generate" "$W/gen" >/dev/null
  grep -q "link rc=0" "$W/gen/summary.txt" || { echo "pgo_core.sh: instrumented build failed ($W/gen/summary.txt)" >&2; exit 1; }
  : > "$W/PGO.txt"
  # 1.7: PGO_RUNS=FILE replaces the three Tag Team runs: one run per line "NAME FIELDS INPUT EXPECTED_DIGEST [SEED_DIR]" (INPUT relative to
  # PSP_TOOLS_DIR unless absolute; SEED_DIR = memory-stick contents copied into the run's stick; '#' lines ignored). Unset = Tag Team's runs.
  RUNS=("menu 2600 input-bootosk.txt 2297b5616024567b" "1v1 8200 input-battle.txt 91a20992e46d3591" "2v2 8300 input-battle-2v2.txt 2fa01a2b2e630162")
  if [ -n "${PGO_RUNS:-}" ]; then RUNS=(); while read -r l; do case "$l" in ""|\#*) continue;; esac; RUNS+=("$l"); done < "$PGO_RUNS"; fi
  [ -n "${PGO_RUNS:-}" ] || [ "$GAME_ID" = ULUS10537 ] || { echo "pgo_core.sh: GAME_ID $GAME_ID needs its own training runs (PGO_RUNS); the default runs are Tag Team's" >&2; exit 1; }
  HARGS=(--exe "$EXE"); if [ -n "${PGO_HOST_ARGS:-}" ]; then read -r -a HARGS <<< "$PGO_HOST_ARGS"; fi   # 2.0: see PGO_HOST_ARGS above
  for t in "${RUNS[@]}"; do
    set -- $t; rm -rf "$W/ms"; [ -n "${5:-}" ] && cp -r "$5" "$W/ms"
    case "$3" in /*) IN=$3;; *) IN=$P/$3;; esac
    LLVM_PROFILE_FILE="$W/raw/$1-%p.profraw" "$HOST" --core "$W/gen/$SONAME" --iso "$ISO" "${HARGS[@]}" --work "$W/ms" \
      --stop-field "$2" --log "$W/train-$1.log" --input "$IN" >/dev/null 2>&1
    d=$(grep -m1 "final digest" "$W/train-$1.log" | awk '{print $3}')
    echo "train $1 fields $2 input $(basename "$IN") sha256 $(sha256sum "$IN" | cut -c1-16)${5:+ seed $(basename "$5")} digest $d (expected $4)" | tee -a "$W/PGO.txt"
    [ "$d" = "$4" ] || { echo "pgo_core.sh: training run $1 digest mismatch" >&2; exit 1; }
  done
  rm -rf "$W/ms"
  # Optional 4th training run = the MODES-A Customize script on the unlocked save (the path run5 trapped in).
  # PGO_CUSTOMIZE_SEED = save dir holding PSP/SAVEDATA/ULUS10537 (copied into the run's memory stick); PGO_CUSTOMIZE_INPUT (default
  # $P/inputs/modes-customize.txt, stop field = its '# END n' line); PGO_CUSTOMIZE_DIGEST = expected final digest (optional).
  # The run must stop by FIELD at END with 0 LOUD TRAP lines, else training fails.
  if [ -n "${PGO_CUSTOMIZE_SEED:-}" ]; then
    IN=${PGO_CUSTOMIZE_INPUT:-$P/inputs/modes-customize.txt}; END=$(sed -n 's/^# END //p' "$IN"); want=${PGO_CUSTOMIZE_DIGEST:-}
    [ -n "$END" ] && [ -d "$PGO_CUSTOMIZE_SEED/PSP/SAVEDATA" ] || { echo "pgo_core.sh: customize run needs '# END n' in $IN and PSP/SAVEDATA in $PGO_CUSTOMIZE_SEED" >&2; exit 1; }
    rm -rf "$W/ms"; cp -r "$PGO_CUSTOMIZE_SEED" "$W/ms"
    LLVM_PROFILE_FILE="$W/raw/customize-%p.profraw" "$HOST" --core "$W/gen/$SONAME" --iso "$ISO" "${HARGS[@]}" --work "$W/ms" \
      --stop-field "$END" --log "$W/train-customize.log" --input "$IN" >/dev/null 2>&1 || true
    d=$(grep -m1 "final digest" "$W/train-customize.log" | awk '{print $3}'); tr=$(grep -c "LOUD TRAP" "$W/train-customize.log" || true)
    echo "train customize fields $END input $(basename "$IN") sha256 $(sha256sum "$IN" | cut -c1-16) digest $d (expected ${want:-not pinned}) traps $tr" | tee -a "$W/PGO.txt"
    grep -q "^stop: FIELD after field $END " "$W/train-customize.log" || { echo "pgo_core.sh: customize training run did not reach field $END" >&2; exit 1; }
    [ "$tr" = 0 ] || { echo "pgo_core.sh: customize training run hit $tr LOUD TRAP line(s)" >&2; exit 1; }
    [ -z "$want" ] || [ "$d" = "$want" ] || { echo "pgo_core.sh: customize training run digest mismatch" >&2; exit 1; }
    rm -rf "$W/ms"
  fi
  ${PROFDATA_TOOL:-llvm-profdata-20} merge -o "$W/core.profdata" "$W"/raw/*.profraw
  { echo "split SOURCE.sha256: $(head -1 "$S/SOURCE.sha256" 2>/dev/null)"; echo "profdata sha256: $(sha256sum "$W/core.profdata" | cut -d' ' -f1)"; echo "tool: $(${PROFDATA_TOOL:-llvm-profdata-20} --version | grep -m1 version)"; } | tee -a "$W/PGO.txt" ;;
build)
  S=$1; PD=$(cd "$(dirname "$2")" && pwd)/$(basename "$2"); O=$3; OPT=${4:--O2}
  # F3 (fixa3c): the profile must have been trained on THIS split. PGO.txt (written by 'train', next to the profile or named by PGO_TXT)
  # records the split SOURCE.sha256 and the profdata sha256; any mismatch refuses the build (a stale profile must never apply silently).
  [ -f "$S/SOURCE.sha256" ] || { echo "pgo_core.sh: $S/SOURCE.sha256 missing (split with split_tu.py)" >&2; exit 1; }
  want=$(cut -d' ' -f1 "$S/SOURCE.sha256" | head -1); pdsha=$(sha256sum "$PD" | cut -d' ' -f1); PT=""
  for c in ${PGO_TXT:-} "$(dirname "$PD")"/PGO.txt "$(dirname "$PD")"/PGO-*.txt; do
    [ -f "$c" ] && grep -q "^profdata sha256: $pdsha" "$c" && { PT=$c; break; }
  done
  [ -n "$PT" ] || { echo "pgo_core.sh: no PGO*.txt next to $PD (or PGO_TXT) records profdata sha256 $pdsha: refusing an unrecorded profile" >&2; exit 1; }
  got=$(sed -n 's/^split SOURCE.sha256: \([0-9A-Za-z]*\).*/\1/p' "$PT" | tail -1)
  [ "$got" = "$want" ] || { echo "pgo_core.sh: STALE PROFILE: $PT was trained on split source ${got:-?}, this split is $want. Re-run 'pgo_core.sh train' on this split (or ship -O2 without PGO)." >&2; exit 1; }
  echo "pgo_core.sh: profile $(basename "$PD") ($pdsha) matches split SOURCE.sha256 $want"
  # no -Wno-profile-* here: out-of-date warnings are collected below and fail the build; 'unprofiled' (no data for a file) is only counted.
  bash "$HERE/build_lifted.sh" "$S" "$OPT -fprofile-use=$PD" "$O"
  cat "$O/summary.txt"
  if [ -s "$O/compile-errors.txt" ]; then
    echo "pgo_core.sh: compiler messages in $O/compile-errors.txt" >&2; head -5 "$O/compile-errors.txt" >&2
    if grep -qE "profile-instr-out-of-date|hash mismatch|Function control flow change" "$O/compile-errors.txt"; then
      echo "pgo_core.sh: out-of-date profile data detected; removing the core" >&2; rm -f "$O/$SONAME"; exit 1
    fi
    echo "unprofiled/other compiler messages: $(grep -c "profile-instr-unprofiled" "$O/compile-errors.txt" || true) unprofiled" >> "$O/summary.txt"
  fi
  echo "profdata sha256 $pdsha" >> "$O/summary.txt"
  # The profile is a build input: record it next to the core with the split and seed hashes
  echo "profdata sha256 $pdsha (trained on split $want, record $(basename "$PT") sha256 $(sha256sum "$PT" | cut -d' ' -f1))" >> "$O/CORE-PROVENANCE.txt"
  echo "split SOURCE.sha256 $want" >> "$O/summary.txt" ;;
*) echo "usage: pgo_core.sh train|build ..." >&2; exit 2;;
esac
```

**Listado — 7. tools/nimbus-bolt/jt_boundary.py — Comprobación de tablas de saltos de BOLT** (Python 3 · 95 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""jt_boundary.py CORE.so [OUT.txt]: find the functions a BOLT run would break through a jump-table entry that targets
the boundary between a function and its compiler-split .cold fragment.

The bug (found 2026-10-26, frozen C17B crash in hy_80095318): when foo.cold starts exactly where foo ends and a jump
table entry targets foo.cold's first block, llvm-bolt (LLVM 20) reads the entry as "foo + size" (one past foo's end,
which it accepts as a __builtin_unreachable target) and keeps it there when it moves foo.cold. In the output the
entry points at the padding after foo's last instruction; execution slides into the next function, whose ret pops
foo's alignment slot and re-enters foo with a garbage argument (C17B: hy_80095318 case 6, the owner's 04:45 crash).

Only a dispatch in foo's hot part is affected (a dispatch inside foo.cold sees the address as its own start).
Input of BOLT: AT-RISK = an entry equal to foo's end that is the start of foo.cold right after it; pass those names to
llvm-bolt -skip-funcs (OUT.txt lists them). Output of BOLT (--all: every split function): BROKEN = an entry equal to
foo's end where no fragment of foo starts (padding); exit status 3. Default scope: functions whose .cold is adjacent."""
import bisect, re, struct, subprocess, sys
ARGS = [a for a in sys.argv[1:] if not a.startswith('--')]   # flags (--all, --warn) are not file names
CORE = ARGS[0]; OUT = ARGS[1] if len(ARGS) > 1 else None
nm = subprocess.run(['nm', '-S', '--defined-only', CORE], capture_output=True, text=True).stdout
syms = {}; frags = {}
for l in nm.splitlines():
    f = l.split()
    if len(f) == 4 and f[2] in 'tTwW':
        syms[f[3]] = (int(f[0], 16), int(f[1], 16))
# a fragment's function: the name without its .cold part - foo.cold, BOLT's foo.cold.0 and foo.cold.cold.0, and GCC-built
# libraries' foo.part.0.cold (2026-10-27, the renderer's system zstd: the first dot is not where the function name ends)
base_of = lambda n: re.sub(r'\.cold(\..*)?$', '', n)
for n, (a, z) in syms.items():  # every text fragment of a function
    frags.setdefault(base_of(n), []).append((a, z))
pairs = [n for n in syms if not n.endswith('.cold') and n + '.cold' in syms]
adjacent = [n for n in pairs if syms[n][0] + syms[n][1] == syms[n + '.cold'][0]]
check = adjacent if '--all' not in sys.argv else pairs
ph = subprocess.run(['readelf', '-lW', CORE], capture_output=True, text=True).stdout
segs = [(int(f[2], 16), int(f[1], 16), int(f[4], 16)) for f in (l.split() for l in ph.splitlines()) if f and f[0] == 'LOAD']
blob = open(CORE, 'rb').read()
def rd32(va):
    for v, o, fs in segs:
        if v <= va and va + 4 <= v + fs: return struct.unpack_from('<i', blob, o + va - v)[0]
    return None
names = check + [n + '.cold' for n in check]
risk = set(); broken = set(); tables = 0; bad_total = 0
for k in range(0, len(names), 400):
    chunk = names[k:k + 400]
    dis = subprocess.run(['llvm-objdump-20', '-d', '--no-show-raw-insn', '--disassemble-symbols=' + ','.join(chunk), CORE],
                         capture_output=True, text=True).stdout
    cur = None; win = []
    for line in dis.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.+)>:$', line)
        if m: cur = m.group(1); win = []; continue
        if cur is None or ':' not in line: continue
        try: at = int(line.split(':', 1)[0], 16)
        except ValueError: continue
        if not (syms[cur][0] <= at < syms[cur][0] + syms[cur][1]): continue  # past the symbol: unlabeled code
        ins = line.split(':', 1)[1].strip()
        win.append(ins); win = win[-12:]
        if not re.match(r'jmpq?\s+\*%r', ins): continue
        lea = next((w for w in reversed(win) if re.match(r'leaq?\s+-?0x[0-9a-f]+\(%rip\)', w) and '#' in w), None)
        if not lea or not any(w.startswith('movslq') for w in win): continue
        T = int(lea.split('#')[1].split()[0], 16)
        cmp = next((w for w in reversed(win) if re.match(r'cmp[lq]?\s+\$0x[0-9a-f]+,', w)), None)
        n = int(re.match(r'cmp[lq]?\s+\$(0x[0-9a-f]+)', cmp).group(1), 16) + 1 if cmp else 64
        base = base_of(cur)
        hs, hz = syms[base]; cs, cz = syms[base + '.cold']
        fr = frags.get(base, [])
        inside = lambda t: any(a <= t < a + z for a, z in fr)
        starts = {a for a, z in fr}
        ents = []
        for i in range(n):
            r = rd32(T + 4 * i)
            if r is None: break
            ents.append(T + r)
        if not cmp:  # no bound found: keep the entries that stay inside the function's fragments
            ents = [t for t in ents if inside(t) or t in {a + z for a, z in fr}] or ents[:1]
        # broken / at risk: the entry is a fragment's end (one past its last byte) - in a BOLT input that is the start of
        # an adjacent .cold (BOLT will misread it), in a BOLT output it is padding - or it is in no fragment at all
        # Only a dispatch in the hot part is affected: decoding foo, BOLT reads an entry equal to foo's end as "past the
        # end". A dispatch inside foo.cold sees the same address as its own start and is handled right (C17B
        # func_801D88E0 entry 19). "outside" entries (no fragment of foo) are listed as warnings: in the cores seen so
        # far they are the same before and after BOLT (bound guesses or shared code), so they are not BOLT damage.
        bad = [(i, t) for i, t in enumerate(ents) if t == hs + hz and cur == base]
        out = [(i, t) for i, t in enumerate(ents) if not inside(t) and t != hs + hz]
        tables += 1
        if bad:
            pad = [(i, t) for i, t in bad if t not in starts]
            if pad: broken.add(base)
            else: risk.add(base)
            bad_total += len(bad)
            print('%s %s table %#x entries %d: %s' % ('BROKEN' if pad else 'AT-RISK', base, T, len(ents), ', '.join(
                '#%d->%#x (= end of %s%s)' % (i, t, base, ': padding' if t not in starts else ', start of its .cold') for i, t in bad)))
        if out and '--warn' in sys.argv:
            print('warn %s table %#x: %d of %d entries in no fragment of %s' % (base, T, len(out), len(ents), base))
print('%s: %d split functions, %d with the .cold right after the hot part; %d jump tables checked; %d AT-RISK, %d BROKEN'
      % (CORE, len(pairs), len(adjacent), tables, len(risk), len(broken)))
if OUT: open(OUT, 'w').write(''.join(n + '\n' for n in sorted(risk | broken)))
sys.exit(3 if broken else 0)
```

**Listado — 8. tools/releases/2.2/core_opt.py — Demostrar que un núcleo es PGO + BOLT** (Python 3 · 77 líneas)

```python
#!/usr/bin/env python3
"""Owner order 2026-11-09: a final build fails if its PS2 Linux or Android core is not both PGO'd and BOLTed.
BOLT is read from the core itself (.bolt.org.text survives strip). PGO leaves nothing in the file, so it is proven by a
record written at build time that ties this exact core (after strip and redact) to the profile that built it.
  core_opt.py record GAME PLATFORM CORE --profdata FILE [--pgo-txt FILE] [--note TEXT]
  core_opt.py check GAME PLATFORM CORE
2.0 (owner order 2026-11-10 "pgo and bolt linux and android, pgo windows"): the Ridge Racer 2 core (UCES00422) is checked the same
way on linux and android (PGO record + BOLT in the file). Its Windows core is a PE, which BOLT cannot process: there the proof is the PGO
record alone (<GAME>-windows-pgo.txt) for a core that carries no profiling runtime. A PSP core's record also names the lift it was trained
on and its training runs (--pgo-txt = the PGO.txt that tools/nimbus-lifter-psp/pgo_core.sh train wrote next to the profile)."""
import argparse, hashlib, os, struct, subprocess, sys, time
from pathlib import Path

PROOF = Path(os.environ.get('NIMBUS_BUILDS_PROOF') or Path.home() / 'nimbus-builds-proof')
PS2_GAMES = ('SLUS21842', 'SLUS21442', 'SLUS21678', 'SLES55605')
PLATFORMS = ('linux', 'android')
PSP_GAMES = ('UCES00422',)                  # PSP cores with a PGO + BOLT order; their records need --pgo-txt
PGO_ONLY = {'windows': PSP_GAMES}           # platform -> games whose core there is PGO without BOLT (PE)
TRAINING_RUNS = {'UCES00422': 42}           # the 21 tracks, normal and reverse

def fail(msg):
    print(msg); sys.exit(1)
def sections(d):
    if d[:6] != b'\x7fELF\x02\x01': fail('not a 64-bit little-endian ELF core')
    off = struct.unpack_from('<Q', d, 40)[0]; es, n, sx = struct.unpack_from('<HHH', d, 58)
    if not n or sx >= n or off + es * n > len(d): fail('core has no section table')
    so = struct.unpack_from('<Q', d, off + sx * es + 24)[0]; names = []
    for i in range(n):
        nm = struct.unpack_from('<I', d, off + i * es)[0]; e = d.index(b'\0', so + nm); names.append(d[so + nm:e].decode('ascii', 'replace'))
    return names
def inspect(core, platform='linux'):
    d = Path(core).read_bytes()
    if platform in PGO_ONLY:
        if d[:2] != b'MZ' or len(d) < 0x40 or d[struct.unpack_from('<I', d, 0x3c)[0]:][:4] != b'PE\0\0': fail(f'{core}: not a PE core')
        for m in (b'__llvm_profile', b'__llvm_prf', b'.lprfd', b'.lprfc'):
            if m in d: fail(f'{core}: instrumented core ({m.decode()} present), not a final core')
        return hashlib.sha256(d).hexdigest()
    if b'__llvm_profile' in d: fail(f'{core}: instrumented core (__llvm_profile present), not a final core')
    if '.bolt.org.text' not in sections(d): fail(f'{core}: not BOLTed (no .bolt.org.text section)')
    return hashlib.sha256(d).hexdigest()
def record_path(game, platform): return PROOF / (f'{game}-{platform}-pgo.txt' if platform in PGO_ONLY else f'{game}-{platform}-pgo-bolt.txt')
def pgo_txt(path, prof_sha, game):
    """the lift and the training runs behind a PSP profile, from pgo_core.sh's PGO.txt; the file must be the one written for this profile"""
    t = Path(path).read_text(); lines = t.splitlines()
    if f'profdata sha256: {prof_sha}' not in lines: fail(f'{path}: is not the training record of this profile ({prof_sha[:16]})')
    src = [l.split()[2] for l in lines if l.startswith('split SOURCE.sha256: ') and len(l.split()) > 2]
    runs = [l for l in lines if l.startswith('train ')]
    bad = [l for l in runs if l.split(' digest ')[-1].split(' ')[0] != l.split('(expected ')[-1].split(')')[0].split(' ')[0]]
    if len(src) != 1 or len(src[0]) != 64: fail(f'{path}: no split SOURCE.sha256 line')
    if bad or len(runs) < TRAINING_RUNS.get(game, 1): fail(f'{path}: {len(runs)} training runs ({len(bad)} with a digest other than the expected one); {TRAINING_RUNS.get(game, 1)} wanted')
    return src[0], len(runs), hashlib.sha256(t.encode()).hexdigest()
def fields(p):
    return dict(l.split(' ', 1) for l in p.read_text().splitlines() if ' ' in l)

ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=('record', 'check')); ap.add_argument('game', choices=PS2_GAMES + PSP_GAMES); ap.add_argument('platform', choices=PLATFORMS + tuple(PGO_ONLY)); ap.add_argument('core'); ap.add_argument('--profdata'); ap.add_argument('--pgo-txt'); ap.add_argument('--note', default='')
a = ap.parse_args()
if a.platform in PGO_ONLY and a.game not in PGO_ONLY[a.platform]: fail(f'{a.game} has no {a.platform} PGO record kind')
sha = inspect(a.core, a.platform); rec = record_path(a.game, a.platform); kind = 'PGO' if a.platform in PGO_ONLY else 'PGO + BOLT'
if a.cmd == 'record':
    if not a.profdata or not Path(a.profdata).is_file() or Path(a.profdata).stat().st_size < 1024: fail('record needs --profdata: the merged profile this core was built with')
    if subprocess.run(['llvm-profdata-20', 'show', a.profdata], capture_output=True).returncode: fail(f'{a.profdata}: not a readable profile')
    psha = hashlib.sha256(Path(a.profdata).read_bytes()).hexdigest(); extra = ''
    if a.game in PSP_GAMES:
        if not a.pgo_txt or not Path(a.pgo_txt).is_file(): fail('record needs --pgo-txt for this game: the PGO.txt written by pgo_core.sh train for this profile')
        src, n, tsha = pgo_txt(a.pgo_txt, psha, a.game); extra = f'split_source {src}\ntraining_runs {n}\npgo_txt_sha256 {tsha}\npgo_txt_path {a.pgo_txt}\n'
    PROOF.mkdir(parents=True, exist_ok=True)
    rec.write_text(f'core_sha256 {sha}\nprofdata_sha256 {psha}\nprofdata_path {a.profdata}\n{extra}recorded {time.strftime("%Y-%m-%d %H:%M")}\nnote {a.note or "-"}\n')
    print(f'recorded {rec}: core {sha[:16]} {kind}')
else:
    if not rec.is_file(): fail(f'no PGO record for this core: {rec}')
    f = fields(rec)
    if f.get('core_sha256') != sha: fail(f'PGO record names core {f.get("core_sha256", "?")[:16]}, this core is {sha[:16]}')
    if len(f.get('profdata_sha256', '')) != 64: fail('PGO record has no profile hash')
    if a.game in PSP_GAMES:
        if len(f.get('split_source', '')) != 64: fail('PGO record does not name the lift (split_source) the profile was trained on')
        if not f.get('training_runs', '').isdigit() or int(f['training_runs']) < TRAINING_RUNS.get(a.game, 1): fail(f'PGO record has {f.get("training_runs", "no")} training runs, {TRAINING_RUNS.get(a.game, 1)} wanted')
    print(f'{a.game} {a.platform}: core {sha[:16]} is {kind}')
```

---

<!-- Capítulo 5: Cero tirones por shaders -->

*Capítulo 5 · Renderizador*

# Cero tirones por shaders

Un port nativo que da tirones cada vez que aparece un efecto nuevo se siente peor que un emulador. Nuestra regla es simple: cada pipeline de GPU que un juego pueda necesitar se construye antes del fotograma 1, y construir uno después provoca un fallo a propósito. Este capítulo explica cómo se cumple eso en cuatro consolas y tres tipos de GPU: conjuntos de arranque independientes del contenido, filas de shader rápidas, una pasada de primera apertura que ocurre una sola vez, una cosecha en cuatro dispositivos y la prueba de que un juego publicado no compila nada en mitad de la partida.

Equipo de escritorio · estado por dibujado · Adreno · mezcla fija · Mali · sin doble fuente · PS2 · PSP · GBA · Cifras de ports publicados · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## La regla: nada se compila después del arranque

En una consola portátil, construir un pipeline de GPU cuesta mucho más que un fotograma. En la RP5, construir un pipeline solo de estado llevó 118–150 ms, frente a un presupuesto de fotograma de 16.7 ms. Construye tres en un combate y el jugador lo nota. Guardarlos en caché a posteriori no lo arregla, porque la primera vez es la que duele.

Por eso, cada pipeline y cada módulo de shader que un juego pueda necesitar se construye en el arranque, antes del fotograma 1. Después, el renderizador llama a `lock()`. A partir de ese momento, cualquier creación imprime su clave y llama a `abort()`. No hay ninguna ruta de respaldo que compile en silencio y siga adelante: un estado que falta es un error que se corrige antes de publicar, no un tirón que tengan que descubrir los jugadores.

```bash
[pipes] LOCKED: 284 pipelines and 4 shader modules built at boot; any later creation aborts
[pipes] FATAL: pipeline creation after the boot lock (...). Nothing may compile after boot: this state is missing from the boot precompile set. Aborting.
```

| Juego | Antes del bloqueo | Después |
|---|---|---|
| [PSP] Ridge Racer 2 | 37 pipelines construidos en mitad de la carrera en la RP5, 10 de ellos bloqueando durante 118–150 ms; un primer lanzamiento sin manifiesto creó 130 en una carrera | 0 después del bloqueo |
| [PS2] Infinite World | 75 pipelines creados en un combate, 3.7 s en total, el peor de 149.5 ms | 0 |
| [PS2] Ultimate Ninja 5 | 17 creaciones en mitad de la partida | 0, con sus propias filas |

*Figura 1 — Los cuatro momentos que mantienen un juego sin tirones.*

> Etiquetas del diagrama: DE ABRIR LA APP A UN PRIMER FOTOGRAMA BLOQUEADO · 01 · PRIMERA APERTURA · Arranque de cada juego · a la caché compartida · 02 · INICIO DEL JUEGO · Conjunto de arranque por clase: · leído de caché, 0 guardados · 03 · LOCK() · Toda creación posterior · imprime su clave y aborta · 04 · CADA DIBUJADO · Fila exacta si la forma coincide; · si no, el uber shader (o RMW) · Las filas solo deciden la velocidad. El conjunto de arranque y el bloqueo deciden que nada se compile nunca en mitad de la partida.

Cada creación pasa por un pequeño conjunto de envoltorios que primero comprueban el bloqueo; un escaneo del código fuente hace fallar la compilación si alguna llamada los esquiva. Existe una excepción, y está contabilizada: el front end de PS2 puede construir un pipeline *especializado* en segundo plano después del bloqueo, dibujando con su pipeline de arranque hasta que el especializado está listo — nunca una espera, nunca un dibujado omitido, como máximo 512 por sesión.

*Sección 02 · Qué se construye*

## Conjuntos de arranque independientes del contenido

El atajo tentador es jugar al juego, registrar cada pipeline que pide y precompilar esa lista. Lo descartamos: "151 ejecuciones para un juego y sigue siendo una muestra". Una lista de lo que un jugador vio por casualidad nunca es el conjunto de lo que el juego puede dibujar.

En su lugar, el conjunto de arranque se deduce de las reglas de registros de la consola y de las capacidades del dispositivo, nunca de lo que se jugó:

**Un uber shader por consola.** El estado gráfico de cada consola se expresa con un shader general más una lista fija de variantes. El conjunto de variantes es finito porque el espacio de registros de la consola es finito.

**Clave estática frente a bloque dinámico.** El estado de cada dibujado se divide en una *clave estática*, integrada en un pipeline, y un *bloque dinámico* que se envía mediante setters en el momento del dibujado. Solo las claves estáticas necesitan pipelines.

**Una cabecera, dos usuarios.** `for_each_boot_key(caps, f)` y `resolve_static(...)` viven en una cabecera constexpr por consola. El constructor del arranque y la ruta de dibujado usan el mismo código, así que no pueden divergir.

**Capacidades del dispositivo en la clave.** `BootCaps` lleva lo que el dispositivo puede hacer por dibujado (mezcla dinámica, mezcla de doble fuente). Cada clase de dispositivo recibe el conjunto de arranque que realmente necesita.

### Registros de arranque de los juegos publicados

| Juego(s) | Pipelines / módulos de shader en el arranque |
|---|---|
| [GBA] Supersonic Warriors, Taiketsu | 24 / 1 |
| [PSP] Tag Team, Shin Budokai, Another Road, Ridge Racer 2 | 146 / 8 |
| [PSP] Gundam vs. Gundam | 169 / 8 |
| [PSP] Bleach | 205 / 8 |
| [PS2] Infinite World, Super DBZ, Tenkaichi 3, Ultimate Ninja 5 | 93 / 5 |
| [PS2] Yu Yu Hakusho | 284 / 4 |

Un registro de arranque (`renderer/base/precompile/<ID>/boot-set.json`) guarda los recuentos, `locked: true`, cero creaciones después del bloqueo, la regla de stencil de cada juego y una huella de las fuentes de shader de la consola. La compilación rechaza un renderizador cuyo registro esté desactualizado. Un registro debe hacerse en una GPU real; los registros hechos en un adaptador de CPU se borraron todos y se rechazan. La lógica de arranque de PS2 se barrió en la CPU sobre 650,798,560 claves en 8 clases de dispositivo con 0 fallos.

GameCube es la única consola que aún no está bajo el bloqueo. Conserva su propia ruta, y una versión posterior añadirá shaders especializados sobre ella.

*Sección 03 · Tres tipos de GPU*

## Estado por dibujado frente a tablas de mezcla de consolas portátiles

Nuestro renderizador funciona sobre nuestra propia compilación de Dawn (WebGPU), con setters añadidos para el estado de primitiva, profundidad, stencil y destino de color. En Vulkan se corresponden con las extensiones de estado dinámico extendido, así que en las GPU de escritorio que lo admiten el estado de mezcla se fija por dibujado y no necesita pipelines adicionales.

Las consolas portátiles sin mezcla por dibujado integran una **tabla de mezcla fija** corta en su conjunto de arranque. Cualquier estado de mezcla fuera de la tabla se dibuja con un programa de **lectura-modificación-escritura** que mezcla en el shader. La tabla solo decide qué estados toman la ruta de función fija, más rápida. Nunca puede hacer inalcanzable un estado.

| Clase de dispositivo | Ejemplo | Mezcla por dibujado | Mezcla de doble fuente |
|---|---|---|---|
| **desktop** | RTX 5070, Intel Arc, RADV | Sí | Sí |
| **adreno** | Retroid Pocket 5 (Adreno 650) | No — tabla fija + RMW | Sí |
| **mali** | RG Slide (Mali-G57) | No — tabla fija + RMW | No |

*Sección 04 · La ruta rápida*

## Filas de shader rápidas

El uber shader es correcto para cada dibujado, pero en una consola portátil la ruta general es lenta. Una **fila** es un pipeline de arranque con todos los campos de la forma de un dibujado integrados: {palabra de forma completa, programa, clase de profundidad, entrada de mezcla, clases de dispositivo}. Una pasada usa una fila solo cuando la forma coincide con ella exactamente; cualquier otra cosa recurre al shader general, que sigue siendo exacto.

**Dónde viven las filas.** PS2: `kExact` en `gs_boot.hpp`, con indicadores por juego; Yu Yu Hakusho tiene su propia tabla y su propia clave de huella. PSP: `kRows` en `ge_regs.hpp`. Una aserción estática comprueba cada tabla en tiempo de compilación.

**Gemelas con el paquete activado.** Una textura de reemplazo HD se vincula en otro modo de textura, así que cada estado de dibujado necesita una segunda fila para jugar con el paquete activado. La 2.0 publicó 26 gemelas.

**La regla de paridad.** Cada dibujado de combate tiene una fila en cada clase de dispositivo, con el paquete HD activado y desactivado. La compuerta de publicación lo comprueba en los registros de cosecha.

**Cómo se encuentran las filas.** Las compilaciones de desarrollo vuelcan cada dibujado como una línea `[rows] ROW|off` (`GSCORE_DBG_ROWS`, `GECORE_DBG_ROWS`, `AGB_DBG_ROWS`). Cada forma `off` es una fila pendiente de escribir.

| Juego | Qué cambiaron las filas |
|---|---|
| [PS2] Tenkaichi 3, RP5 a 2x | 34.9 → 83.0 fps con el paquete desactivado, 35–37 → 77.7 con él activado, tras eliminar un límite que dejaba el 28% / 59% de los dibujados en el shader general |
| [PS2] Tenkaichi 3, RG Slide a 2x | 25.0 → 41.7 fps; 0 creaciones en mitad de la partida |
| [PS2] Yu Yu Hakusho | 41 → 51 filas; conjunto de arranque 274 → 280, y luego 284 pipelines |
| [PSP] Gundam vs. Gundam | Una clave de fila sin estado de mezcla resolvía mal todas las filas en los teléfonos de mezcla fija (280 pipelines, 0 filas usadas); tras la corrección, 23 de 23 filas |

*Sección 05 · Una vez por instalación*

## La caché compartida y la pasada de primera apertura

Cada consola tiene una caché de pipelines compartida por sus juegos (`shader-cache/<gc|gba|psp|ps2>/dawn_cache.db`). En la primera apertura de la app, una pasada construye el conjunto de arranque de cada juego registrado y escribe una marca. Si cambia el adaptador de GPU, la marca se elimina y la pasada vuelve a ejecutarse. El jugador ve una sola vez "Preparing shaders for all games. This happens once." y nunca más espera por shaders al iniciar un juego.

```bash
[pipes] pipeline cache ...: A rows loaded, B not found, C stored     # "0 stored" = this start compiled nothing
```

| Dispositivo (clase) | Pipelines preparados | Pasada de primera apertura | Primer inicio de cada juego después |
|---|---|---|---|
| RP5 (adreno) | 2,936 | 32.1 s | 0 no encontrados, 0 guardados |
| RG Slide (mali) | 2,596 | 34.4 s | 0 no encontrados, 0 guardados |
| Portátil, Intel Arc (desktop) | 1,879 | 5.2 s | 0 no encontrados, 0 guardados |

Los 13 juegos se prepararon en cada pasada, y cada uno de los cinco juegos que no admiten exención guardó 0 pipelines en su primer inicio. La caché solo acelera el arranque. Nunca es lo que hace correcto el juego; eso lo hace el bloqueo.

*Sección 06 · No adivines*

## Cuándo cosechar (y cuándo no)

Cosechar requiere cuatro dispositivos, así que se hace cuando los registros están desactualizados y en ningún otro momento. **Solo un cambio en las tablas de shaders desactualiza los registros**: filas, un nuevo pipeline de arranque, el texto de los shaders o las regiones marcadas del renderizador por hardware. Los cambios en menús, el lanzador, el código de Android, las partidas guardadas, el netplay, los hosts o las cinemáticas no necesitan cosecha. Un *conjunto de desarrollo* desactualizado no desactualiza los *registros de filas*.

> **El orden, siempre**
>
> 1. **Pregunta a la herramienta:** `tools/orch/what_is_stale.sh GAME` informa de los registros de arranque, los registros de filas, el conjunto de desarrollo y los dispositivos. Solo lee.
> 2. **Agrupa** todos los cambios de tabla pendientes y cosecha una sola vez.
> 3. **Edita** la tabla y luego **comprueba que compila** (la aserción estática).
> 4. **Comprueba las filas nuevas frente a la última cosecha** antes de gastar tiempo de dispositivo: `rows_cover.sh TREE GAME RECORDS` debe imprimir "0 differ from the harvest" con la tabla antigua y "0 have no row" con la nueva.
> 5. **Vuelve a grabar los registros de arranque** en una GPU real.
> 6. **Construye un conjunto de desarrollo**, no toques el árbol y **cosecha**.

```bash
python3 -I renderer/base/tests/precompile_gate/verify_precompile.py renderer/base --fingerprint PS2   # or PSP, GBA, SLPS25499
```

*Sección 07 · Un comando, cuatro dispositivos*

## La cosecha en cuatro dispositivos

```bash
tools/android/harvest_rows.sh --game ID --dev-build SET --pack-dir ANDROID_PACK --iso DISC --pc-pack PC_PACK [--pad P --stop N --save S] [--perf-states 1,4,8,13]
```

**Comprobación previa, o no se ejecuta nada.** Comprueba los hashes del conjunto de desarrollo frente al árbol y, en cada consola portátil, el hash del APK instalado, el número de archivos del paquete, el espacio libre, la batería y que no haya ningún juego en ejecución. Un solo dispositivo sin preparar significa que no se ejecuta nada en ninguna parte. Deliberadamente, no hay ninguna opción para cosechar un subconjunto.

**La ejecución.** Las consolas portátiles se ejecutan en paralelo, primero con el paquete activado y luego desactivado; después el portátil se ejecuta con ventana con el paquete de PC (nunca el de Android); después se ejecuta la etapa de la RTX 5070 en Windows. Cada ejecución es un combate real conducido por un script de mando hasta un campo de parada.

**Registros y luego una sesión sellada.** `make_rows_record.py` convierte cada log en un registro y rechaza un log sin línea de conjunto de arranque, sin formas, con el estado de paquete equivocado o con cualquier línea fatal. Solo cuando todas las ejecuciones pasan, `devset24.py session` mueve los registros al árbol con un `HARVEST-SESSION.json` sellado.

**Lee el resultado.** La tabla de formas sin fila (`facts.shapes` donde `row` es false) es la lista de tareas. `check-session TREE GAME` debe imprimir `ROWS-SESSION-OK`.

### Ejemplo resuelto: un día de la 2.4

| Paso | Qué pasó |
|---|---|
| **El descuido** | Las tablas de shaders cambiaron en dos días distintos y nadie cosechó; las filas que faltaban aparecieron horas antes de una congelación. Desde entonces, firmar un APK de desarrollo ejecuta `harvest_due.sh` y anuncia por sí solo una cosecha pendiente. |
| **Cosecha DEV 20370** | Yu Yu Hakusho: 28 de 184 líneas de forma no tenían fila. Tenkaichi 3: 8 registros, 2–3 formas sin fila. Ultimate Ninja 5: 40 registros en cinco estados de rendimiento. |
| **Filas escritas** | 10 filas de Yu Yu Hakusho, 3 filas de Tenkaichi 3, 3 indicadores y 7 filas para Ultimate Ninja 5; `rows_cover` reprodujo la cosecha antigua con 0 diferencias y dejó 0 formas sin fila; 649,406,887 comprobaciones de la prueba de arranque, 0 fallidas |
| **Registros de arranque** | Grabados de nuevo en la Intel Arc para 5 juegos de PS2; Yu Yu Hakusho 274 → 284 pipelines con una nueva huella |
| **Cosecha DEV 20371** | Los tres juegos con 0 formas sin fila en RP5, RG Slide, portátil y RTX 5070, con el paquete activado y desactivado: `ROWS-SESSION-OK` |
| **Registros de primera apertura** | Hechos en la misma compilación para adreno, mali y desktop (Sección 05) |

*Sección 08 · Evidencia*

## Cómo demostrar cero tirones

Un juego publicado demuestra que no compila nada en mitad de la partida con cuatro registros, cada uno hecho por una herramienta y comprobado por una compuerta:

**1 · Registro de arranque.** La línea `LOCKED`, con sus recuentos iguales a los de la cabecera, y 0 creaciones después del bloqueo, hecho en una GPU real con una huella actual.

**2 · Registros de filas.** Una sesión de cosecha sellada con 0 formas sin fila por clase de dispositivo, con el paquete activado y desactivado.

**3 · Registros de primera apertura.** Uno por clase de dispositivo: todos los juegos preparados y 0 pipelines guardados en el primer inicio posterior de cada juego (`make_firstopen_record.py`).

**4 · La compuerta de tirones.** `quick_gate.sh` lanza cada front end dos veces, primero con las cachés vacías y luego otra vez; ambos lanzamientos deben mostrar `mid-game pipeline creations: 0`. Una comprobación cruzada con una capa de Vulkan puede confirmarlo a nivel de controlador.

En Windows, la capa a nivel de controlador coincidió en Infinite World: ninguna creación de pipeline después de la presentación 445 de 22,456.

*Sección 09 · Más allá de lo que publicamos*

## Ir más allá: cosechar más, automatizarlo todo

El conjunto de arranque garantiza que ningún juego compile nunca en mitad de la partida. Las filas deciden qué parte de un combate se ejecuta por la ruta *rápida*, y nuestras cosechas son un conjunto de rutas en cuatro dispositivos. Puedes ir más allá en ambos ejes: cosechar de forma más exhaustiva y automatizar todo el ciclo hasta que ningún paso necesite manos.

**Cosechar de forma más exhaustiva.** - **Muchas rutas por juego:** deja que la tabla de juegos contenga varios scripts de mando y campos de parada por juego — cada modo, escenario, personaje, transición de ronda y supermovimiento — en lugar de un solo combate. Un campo de parada de Bleach se perdía una transición de ronda y sus efectos hasta que se amplió de 8,546 a 11,546.
- **Cada estado:** cada escala, con el paquete activado y desactivado, cada estado de las opciones de rendimiento (Ultimate Ninja 5 ya cosecha cinco).
- **Más familias de GPU:** cada nueva GPU de consola portátil es una clase de dispositivo propia; añádela a la tabla de dispositivos y a los bits de clase.
- **Rutas encontradas jugando:** graba la partida de una persona o de un agente como script de mando, para que una ruta encontrada a simple vista se reproduzca en los cuatro dispositivos.

**Automatiza cada paso.** - **Ya automatizado hoy:** la comprobación de cosecha pendiente al firmar, todo el ciclo de dispositivos desde un comando, las comprobaciones de registros, la sesión sellada y las compuertas de publicación.
- **Borradores de filas a partir de formas sin fila:** pasa las formas sin fila de una cosecha directamente a `rows_cover` e imprime un parche de filas en borrador por clase de dispositivo, como ya hace el generador de filas de PSP para Gundam.
- **Registros de primera apertura por sí solos:** tras una instalación de desarrollo, ejecuta la pasada de primera apertura y el primer inicio de cada juego en cada dispositivo y escribe el registro.
- **Una sola cadena cuando toca cosechar:** nueva grabación de arranque, conjunto de desarrollo, cosecha y comprobación, tras una sola confirmación.
- **Un informe nocturno de registros desactualizados** de todos los juegos.

> **Lo que no debes eliminar al automatizar**
>
> Cosechar más hace rápidos más dibujados; nunca sustituye al conjunto de arranque independiente del contenido ni al bloqueo. Una lista de lo que se jugó es una muestra, por larga que sea. Mantén el bloqueo como garantía y usa la cosecha solo para acelerar.

*Sección 10 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. "Cero compilaciones" en una ejecución que nunca salió de los menús** *(PSP · Ridge Racer 2)* Después, el jugador se topó con 10 construcciones bloqueantes en un circuito que ninguna cosecha había visto. Solución: el conjunto de arranque independiente del contenido y el bloqueo.

- **2. Cosechas en dispositivos a medio preparar** *(2.2)* Una instalación fallida y una copia del paquete sin comprobar, y las ejecuciones siguieron adelante de todos modos: dos cosechas desactualizadas en una noche. Solución: la comprobación previa dentro de la herramienta; un dispositivo que falla lo detiene todo.

- **3. Una opción de subconjunto dejó registros desactualizados** *(Herramienta de cosecha)* Cosechar solo en algunos dispositivos dejó desactualizados los registros del portátil. La opción se eliminó.

- **4. Una cosecha por un cambio de menú** *(Reglas de cosecha)* Tiempo de dispositivo gastado en nada. Solución: `WHEN-TO-HARVEST.md` y `what_is_stale.sh`.

- **5. Las tablas cambiaron y nadie cosechó** *(PS2 · 2.4)* Las filas que faltaban aparecieron horas antes de una congelación. Solución: `harvest_due.sh` se ejecuta en cada firma de un APK de desarrollo.

- **6. Una clave de fila sin estado de mezcla** *(PSP · Gundam)* Todas las filas se resolvían mal en los teléfonos de mezcla fija; la RP5 construyó 280 pipelines y no usó ninguna de sus filas.

- **7. Un límite de pipelines** *(PS2 · Tenkaichi 3)* Un límite de 150 pipelines dejaba la mayoría de los dibujados en el shader general: 35 frente a 83 fps. Precargar no cuesta casi nada, así que no lo limites.

- **8. Registros de arranque desde un adaptador de CPU** *(Todos)* Se eliminaron todos; los registros deben venir de una GPU real.

- **9. Una ejecución que se colgó, marcada como OK** *(RG Slide · 2.4)* La GPU se perdió en el fotograma 6,473 de 13,000 y un registro parcial pasó. Solución: cualquier línea fatal hace que se rechace el registro.

- **10. La huella no cubría las tablas de filas** *(PSP · Gundam)* Una consola portátil actualizada compiló 28 pipelines en su primer inicio. Ahora la huella cubre las tablas de filas rápidas.

- **11. La primera apertura construía un juego por consola** *(2.0)* Los juegos con filas propias quedaban fuera, así que un primer inicio compiló 372. Ahora la pasada construye todos los juegos registrados.

- **12. Contar en total, no por front end** *(Renderizador)* Un arranque abortó con "39 built, 38 declared". Cuenta por front end de consola.

*Sección 11 · Trae tu propio renderizador*

## Lo que puedes copiar ya mismo

**El bloqueo.** Un booleano y un abort alrededor de cada creación de pipeline y de módulo de shader, activado una vez antes del fotograma 1. Es la garantía más barata de este libro (impresa en la Sección 12).

**Claves a partir de reglas, no de lo jugado.** Una clave estática enumerada a partir de las reglas de registros de la consola y de las capacidades del dispositivo, compartida por el constructor del arranque y la ruta de dibujado.

**Filas comprobadas fuera de línea.** `rows_cover`: ejecuta el propio comparador de filas del renderizador sobre las formas de la última cosecha antes de gastar tiempo de dispositivo.

**Compuerta de tirones de dos lanzamientos.** Cachés vacías y luego un segundo lanzamiento; ambos deben informar cero creaciones en mitad de la partida.

*Sección 12 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Cada listado es un archivo Nimbus completo tal como lo usan los ports publicados, salvo el primero, que son las funciones del bloqueo tomadas de la cabecera del renderizador. Los comentarios que nombraban líneas de trabajo internas, personas o máquinas se acortaron; no se cambió ninguna línea de código. Las rutas son relativas a la carpeta de herramientas o al árbol de código fuente.

**Listado — 1. renderer/base/include/nimbus/pipeline_events.hpp lines 119–161 — lock() y el Guard** (C++ · 43 líneas)

```cpp
inline bool locked() { return st().locked.load(std::memory_order_acquire); }
// A creation was attempted (or completed) after the lock: print what it was and abort. Never returns.
[[noreturn]] inline void fatal_after_lock(unsigned front, const char* what, const char* kind, const void* key, size_t n) {
  char hex[2 * 64 + 1];
  key_hex(key, n, hex);
  std::fprintf(stderr,
               "[pipes] FATAL: %s creation after the boot lock (%s, %s, key %s). Nothing may compile after boot: this state is missing "
               "from the boot precompile set. Aborting.\n",
               what, front_name(front < kFronts ? front : kPost), kind ? kind : "-", hex);
  std::fflush(stderr);
  std::abort();
}
// Called BEFORE a creation is attempted (Scope, timed, timed_module): after the lock nothing is even started.
inline void guard(unsigned front, const char* what, const char* kind, const void* key, size_t n) {
  if (locked()) fatal_after_lock(front, what, kind, key, n);
}
// Called once by the glue, after the boot precompile pass has finished on every thread and before frame 1.
inline void lock() {
  auto& s = st();
  if (s.locked.exchange(true, std::memory_order_acq_rel)) return;
  s.lock_ns.store(now_ns());
  uint64_t p = 0, m = 0;
  for (unsigned f = 0; f < kFronts; f++) { p += s.before[f].load() + s.miss[f].load(); m += s.modules[f].load(); }
  std::fprintf(stderr, "[pipes] LOCKED: %" PRIu64 " pipelines and %" PRIu64 " shader modules built at boot; any later creation aborts\n", p, m);
  std::fflush(stderr);
}
// A shader module was created (called by timed_module after the creation; a completion after the lock aborts as well).
inline void module_created(unsigned front, const char* label) {
  auto& s = st();
  if (front >= kFronts) front = kPost;
  if (s.locked.load(std::memory_order_acquire)) fatal_after_lock(front, "shader module", label, nullptr, 0);
  s.modules[front].fetch_add(1, std::memory_order_relaxed);
}
// Wrap EVERY shader-module creation: auto m = timed_module(kGe, "PSP GE uber shader", [&] { return dev.CreateShaderModule(&md); });
template <class F>
inline auto timed_module(unsigned f, const char* label, F&& fn) {
  guard(f, "shader module", label, nullptr, 0);
  auto m = fn();
  module_created(f, label);
  return m;
}
inline uint64_t modules_total() { uint64_t n = 0; for (unsigned f = 0; f < kFronts; f++) n += st().modules[f].load(); return n; }
inline uint64_t modules_front(unsigned f) { return f < kFronts ? st().modules[f].load() : 0; }
```

**Listado — 2. tools/android/rows_cover/rows_cover.sh — Comprobar filas nuevas frente a una cosecha** (Bash · 30 líneas)

```bash
#!/bin/bash
# rows_cover.sh TREE GAME RECORDS_DIR      (one small compile, a few seconds; changes nothing)
# 2026-11-29 (2.4, DEV 20370 harvest: YYH 10 shapes off the rows, BT3 2): BEFORE a new dev set is built and the four devices are
# harvested again, ask whether the row table of TREE (renderer/base/graphics/gscore/include/gscore/gs_boot.hpp and its splices) gives
# every shape of a harvest's records a fast row. It compiles the tree's own table and runs the renderer's own lookup (exact_row) for each
# shape with the device class of its record, and also compiles the table's static_asserts (malformed or duplicate rows, the YYH count).
#   TREE         a checkout that holds renderer/base/graphics/gscore/include (a sparse checkout is enough)
#   GAME         SLPS25499 | SLUS21678 | SLES55605 | ... (picks the game's row set as gs_hw.cpp does)
#   RECORDS_DIR  the harvest's records: the harvest run's records folder, or TREE/renderer/base/precompile/<GAME>/rows
# Run it on the OLD table first: it must reproduce the harvest ("0 differ from the harvest"); then on the edited table: "0 have no row".
# It is a check of the table, not a harvest: the record of rule 3.7 is still made only by harvest_rows.sh on the four devices.
# Exit 0: every shape has a row. 1: some have none (listed). 2: could not compile or read.
set -u
T=${1:?TREE}; G=${2:?GAME}; R=${3:?RECORDS_DIR}; HERE=$(cd "$(dirname "$(realpath "$0")")" && pwd)
I=$T/renderer/base/graphics/gscore/include; [ -f "$I/gscore/gs_boot.hpp" ] || { echo "rows_cover: no $I/gscore/gs_boot.hpp"; exit 2; }
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
python3 -I - "$R" > "$W/shapes.inc" <<'PY' || { echo "rows_cover: could not read the records in $R"; exit 2; }
import json, sys, glob
n = 0
for f in sorted(glob.glob(sys.argv[1] + '/*.json')):
    r = json.load(open(f))
    if r.get('format') != 'nimbus.rows-harvest.v1': continue
    name = f.split('/')[-1][:-5]; cls = r['facts'].get('device_class') or r.get('device_class')
    c = {'adreno': 0, 'mali': 1, 'desktop': 2}[cls]
    for s in r['facts']['shapes']:
        print(f'  {{"{name}", {c}, 0x{s["shape"]}u, {s["prog"]}, {s["depth"]}, {s["blend"]}, {1 if s.get("row") else 0}, {s["passes"]}}},'); n += 1
if not n: sys.exit('no nimbus.rows-harvest.v1 record with shapes')
PY
g++ -std=c++20 -fconstexpr-ops-limit=2000000000 -fconstexpr-loop-limit=100000000 -I "$I" -I "$W" "$HERE/rows_cover.cpp" -o "$W/rows_cover" 2> "$W/err" || { echo "rows_cover: the table does not compile (a static_assert of gs_boot.hpp fails?):"; grep -E "error|static assertion" "$W/err" | head -6 | cut -c1-300; exit 2; }
"$W/rows_cover" "$G"
```

**Listado — 3. tools/android/rows_cover/rows_cover.cpp — El comparador de filas del propio renderizador, fuera de línea** (C++ · 33 líneas)

```cpp
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// rows_cover.cpp: does the row table of a tree give every harvested fight shape a fast row? Compiled by rows_cover.sh against the
// tree's own gs_boot.hpp, with the shapes of a harvest's records in shapes.inc. The lookup is the renderer's own (exact_row), with the
// device class of each record: adreno = dual source, fixed blend; mali = no dual source, fixed blend; desktop = dual source, per-draw blend.
#include <cstdio>
#include <cstdint>
#include "gscore/gs_precompile.hpp"
using namespace nimbus::gscore;
struct S { const char* rec; int cls; uint32_t spec; int prog, depth, blend, had_row; long passes; };
static const S shapes[] = {
#include "shapes.inc"
};
int main(int argc, char** argv) {
  const char* game = argc > 1 ? argv[1] : "";
  const uint32_t g21 = precompile::game_gs21(game);
  const uint8_t rowset = (g21 & precompile::kGs21Rows) ? 1 : (g21 & precompile::kGs21OwnRows) ? 2 : (g21 & precompile::kGs24YyhRows) ? 3 : 0;   // gs_hw.cpp, where caps.rowset is set
  int off_now = 0, off_before = 0, n = 0, differ = 0;
  for (const S& s : shapes) {
    BootCaps c = kReferenceCaps; c.rowset = rowset; c.dual = s.cls != 1; c.dynamic_blend = s.cls == 2;
    const uint8_t blend = s.blend == 255 ? kDynamicBlend : uint8_t(s.blend);
    const int r = exact_row(uint8_t(s.prog), uint8_t(s.depth), blend, s.spec, c);
    n++; if (!s.had_row) off_before++;
    if (r < 0) { off_now++; std::printf("  NO ROW: %s shape %08x program %d depth %d blend %d passes %ld%s\n", s.rec, s.spec, s.prog, s.depth, s.blend, s.passes, s.had_row ? "  (HAD a row in the harvest: this table lost it)" : ""); }
    if ((r < 0) != (s.had_row == 0)) differ++;
  }
  std::printf("ROWS-COVER %s rowset %u: %d shapes in the records, %d were off the rows in the harvest, %d have no row in this table (%d differ from the harvest)\n",
              game, unsigned(rowset), n, off_before, off_now, differ);
  std::printf("rows %u; reference pipelines of SLPS25499 by this table: %zu, its header says %zu\n", unsigned(kExactCount),
              std::size_t([] { BootCaps c = kReferenceCaps; c.rowset = 3; if (precompile::game_gs21("SLPS25499") & precompile::kGs21NativeRows) c.stencil = false;
                               return boot_draw_pipelines(c) + boot_utility_pipelines(c) + precompile::native_effect_pipelines(precompile::game_gs21("SLPS25499")); }()),
              precompile::kBootPipelinesSLPS25499);
  return off_now ? 1 : 0;
}
```

**Listado — 4. tools/releases/2.4/make_firstopen_record.py — Registro de primera apertura** (Python 3 · 107 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""make_firstopen_record.py (2.2; PARITY 3.11, owner 2026-11-16: "shaders are loaded one single time once on initial app launch"; "parity where all games
are loaded at launch ... like it worked in 2.0 ... now we need to do the same for 2.2"; "btk3, gvg, un5 added to first time shader pass").

The proof record of one device class: the app's FIRST-OPEN shader pass prepared EVERY game that has a boot shader set, and the first start of each game
after it compiled nothing.

  make_firstopen_record.py make --class desktop|adreno|mali --device NAME --tree TREE --first-open-log LOG --start ID=LOG [--start ID=LOG ...] --out FILE
  make_firstopen_record.py check RECORD.json --tree TREE [--games ID,ID,...]

--first-open-log  the log of the first-open session (Android: <files>/first-open.log; desktop: the launcher's first-open run), with the renderer's lines
                  "[precompile] <ID> (<core>): boot set built: N pipelines ..." (one per prepared game) and "[precompile] first-open done: ...".
--start ID=LOG    the log of that game's FIRST start after the pass (through the launcher), with the renderer's line
                  "[pipes] pipeline cache <when>: A rows loaded, B not found, C stored (compiled in this start)": the LAST such line of the log is read;
                  C must be 0.
The record carries the shader-table fingerprints of the tree (PS2, PSP, GBA: tests/precompile_gate/verify_precompile.py --fingerprint): a record made with
other tables is STALE. Nothing is taken on trust: check re-reads the numbers from the record only, the gate compares fingerprints and the game list.
"""
import argparse, hashlib, json, re, subprocess, sys, time
from pathlib import Path

FORMAT = 'nimbus.first-open.v1'; CONSOLES = ('PS2', 'PSP', 'GBA'); CLASSES = ('desktop', 'adreno', 'mali')
BUILT = re.compile(r'\[precompile\] (\S+) \([^)]*(?:\([^)]*\))?[^)]*\): boot set built: (\d+) pipelines')
DONE = re.compile(r'\[precompile\] first-open done: (\d+) consoles \(([^)]*)\), (\d+) pipelines built, (\d+) ms')
CACHE = re.compile(r'\[pipes\] pipeline cache [^:]*: (\d+) rows loaded, (\d+) not found, (\d+) stored')

def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
OWN_KEY_GAMES = ('NPHG00087', 'SLPS25499')   # games whose rows have their own fingerprint key (verify_precompile.py PER_GAME_FP); 2.4: SLPS25499
def tree_fingerprints(tree):
    vp = Path(tree) / 'renderer/base/tests/precompile_gate/verify_precompile.py'; out = {}
    for c in (*CONSOLES, *OWN_KEY_GAMES):
        r = subprocess.run([sys.executable, '-I', str(vp), str(Path(tree) / 'renderer/base'), '--fingerprint', c], capture_output=True, text=True)
        v = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else ''
        if r.returncode != 0 or not re.fullmatch(r'[0-9a-f]{64}', v):
            if c in OWN_KEY_GAMES[1:]: continue   # 2.4: a tree from before SLPS25499 had its own key (then it is required only where the record names the game)
            return None
        out[c] = v
    return out

# 2.2 OWNER WAIVER PATH FOR RULE 3.11 (owner 2026-11-16: "IM FINE WITH THOSE 11 SHARING A SHARED SET AND JUST THE BT3 GVG AND UN5 SPECIALIZED ROWS BEING ADDED AND
# THE OTHER 11 GETTING A WAVER FOR INDIVIDUAL SHADER LOADING AND KEEPING 2.1 FUNCTION EXPANDED WITH THE 3 GAMES FOR 2.2"; TTT/UN5_2_2/OWNER-DECISIONS-2.2.md).
# The same shape as the 3.7 / 3.8 / 3.10 paths: valid only on a candidate, in its OWNER-DECISIONS-2.3.json while the build record holds that file's sha256, with
# HIS words naming the game (its id), the platform and the build. A waived row prints WAIVED (owner), never PASS. The games below
# must have their own rows in the first-open pass.
WAIVER_ROW = 'shaders-rule-311'
NOT_WAIVABLE = ('SLUS21678', 'SLES55605', 'NPJH50107', 'NPHG00087', 'SLPS25499')   # 2.4: owner, YYH needs its own harvest
CLASS_PLATFORMS = {'desktop': ('linux', 'windows'), 'adreno': ('android',), 'mali': ('android',)}
def waiver(cand, game, platform, build):
    """the owner's 3.11 waiver for this game, platform and build, or None"""
    if game in NOT_WAIVABLE or not cand: return None
    cand = Path(cand); recp = cand / 'BUILD-RECORD.json'; p = cand / 'OWNER-DECISIONS-2.3.json'
    try:
        rec = json.loads(recp.read_text()) if recp.is_file() else None
        if not rec or not p.is_file() or hashlib.sha256(p.read_bytes()).hexdigest() != rec.get('owner_decisions_sha256'): return None
        for e in json.loads(p.read_text()).get('exceptions', []):
            if e.get('row') != WAIVER_ROW or e.get('game') != game or e.get('platform') != platform or e.get('build') != build: continue
            q = str(e.get('quote', '')); a = str(e.get('asked', ''))
            if q.strip() and a.strip() and game in q and platform.lower() in q.lower() and build in q: return e
    except (OSError, ValueError): return None
    return None

def check_record(path, fingerprints=None, games=None, cls=None):
    """problems of a record ([] = good): format, class, current shader tables, every wanted game prepared by the pass and started with 0 compiled"""
    try: r = json.loads(Path(path).read_text())
    except (OSError, ValueError) as e: return [f'unreadable ({type(e).__name__})']
    bad = []
    if r.get('format') != FORMAT: return [f'format {r.get("format")!r}, not {FORMAT}']
    if r.get('device_class') not in CLASSES or (cls and r.get('device_class') != cls): bad.append(f'device class {r.get("device_class")!r}' + (f', not {cls}' if cls else ''))
    p = r.get('pass') or {}; st = r.get('starts') or {}
    if fingerprints is not None:
        keys = (*CONSOLES, *(k for k in OWN_KEY_GAMES if k in (games or st)))
        if any(not fingerprints.get(k) or (r.get('fingerprints') or {}).get(k) != fingerprints[k] for k in keys):
            bad.append('STALE: made with other shader tables than the tree has')
    if not isinstance(p.get('games'), dict) or not p.get('done'): bad.append('the first-open pass did not report "first-open done"')
    for g in (games or sorted(set(p.get('games') or {}) | set(st))):
        n = (p.get('games') or {}).get(g)
        if not isinstance(n, int) or n <= 0: bad.append(f'{g}: not prepared by the first-open pass'); continue
        s = st.get(g)
        if not isinstance(s, dict) or not isinstance(s.get('stored'), int): bad.append(f'{g}: no first start after the pass recorded'); continue
        if s['stored'] != 0: bad.append(f'{g}: its first start after the pass compiled {s["stored"]} pipelines (must be 0)')
    return bad

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('make'); m.add_argument('--class', dest='cls', required=True, choices=CLASSES); m.add_argument('--device', required=True); m.add_argument('--tree', required=True)
    m.add_argument('--first-open-log', required=True); m.add_argument('--start', action='append', default=[]); m.add_argument('--out', required=True)
    c = sub.add_parser('check'); c.add_argument('rec'); c.add_argument('--tree', required=True); c.add_argument('--games', default='')
    a = ap.parse_args()
    fp = tree_fingerprints(a.tree)
    if fp is None: sys.exit('the shader-table fingerprints of the tree could not be computed')
    if a.cmd == 'check':
        b = check_record(a.rec, fp, [g for g in a.games.split(',') if g] or None)
        print('ok   ' + a.rec if not b else 'FAIL ' + a.rec + ': ' + '; '.join(b)); return 1 if b else 0
    text = Path(a.first_open_log).read_text(errors='replace'); games = {g: int(n) for g, n in BUILT.findall(text)}; d = DONE.findall(text)
    starts = {}
    for s in a.start:
        g, _, log = s.partition('='); t = Path(log).read_text(errors='replace'); rows = CACHE.findall(t)
        if not rows: sys.exit(f'{log}: no "[pipes] pipeline cache ..." line (not a renderer log of a game start)')
        l, nf, stored = (int(x) for x in rows[-1]); starts[g] = dict(loaded=l, not_found=nf, stored=stored, log=Path(log).name, log_sha256=sha(log))
    rec = dict(format=FORMAT, device_class=a.cls, device=a.device, made=time.strftime('%Y-%m-%d %H:%M:%S %Z'), fingerprints=fp,
               **{'pass': dict(games=games, done=bool(d), consoles=d[-1][1] if d else '', pipelines=int(d[-1][2]) if d else 0, ms=int(d[-1][3]) if d else 0,
                               log=Path(a.first_open_log).name, log_sha256=sha(a.first_open_log))}, starts=starts)
    Path(a.out).parent.mkdir(parents=True, exist_ok=True); Path(a.out).write_text(json.dumps(rec, indent=1, sort_keys=True) + '\n')
    b = check_record(a.out, fp); print(('ok   ' if not b else 'FAIL ') + a.out + ('' if not b else ': ' + '; '.join(b))); return 1 if b else 0

if __name__ == '__main__': sys.exit(main())
```

**Listado — 5. renderer/base/tests/stutter_gate/quick_gate.sh — Compuerta de regresión de tirones** (Bash · 31 líneas)

```bash
#!/bin/bash
# Nimbus 2.0 stutter regression gate, level a1: after any renderer or shader edit, run every front end's gate script with
# the shipped manifests on the machine's own GPU and display, in parallel; fail on ANY pipeline created after the gate.
#
#   quick_gate.sh RENDERER.so MANIFESTS_ROOT TABLE.tsv OUTDIR [JOBS]
#
# TABLE.tsv (tab-separated; '#' comments): game  script  fronts  command-template
#   (the template must use no other curly braces: they are gate_run.py placeholders; write "$var" instead of ${var})
#   command-template = the game's host command with gate_run.py placeholders {out} {work} {launch} {run} and {renderer};
#   fronts = the front ends the script exercises (the GameCube front end, agb, gecore, gscore, post, imgui, movie), for the report.
#   Example rows: the tests/stutter_gate/quick_gate.*.tsv files.
# Each row runs gate_run.py (first launch on empty caches + second launch, proof record, Vulkan-layer cross-check when the layer is
# found in $NIMBUS_VKLAYER). A CPU adapter is never used (owner 2026-11-25); the renderer refuses one.
# Exit 0 = every row PASS. The summary lists each row's mid-game counts and its proof record.
set -u
G=$(readlink -f "$1"); M=$(readlink -f "$2"); T=$(readlink -f "$3"); O=$(mkdir -p "$4" && readlink -f "$4"); J=${5:-4}
D=$(cd "$(dirname "$0")" && pwd)
run_row() {   # game script fronts template
  local g=$1 s=$2 f=$3 t=$4 r="$O/$1-$2-$(printf %s "$4" | md5sum | cut -c1-6)"   # one folder per row (several rows may share a game and script)
  local cmd; cmd=${t//\{renderer\}/$G}
  # shellcheck disable=SC2086
  python3 "$D/gate_run.py" --game "$g" --script "$s" --platform linux --renderer "$G" --manifest "$M/$g" --out "$r" \
     ${NIMBUS_VKLAYER:+--vklayer "$NIMBUS_VKLAYER"} --timeout "${QUICK_GATE_TIMEOUT:-1800}" -- bash -c "$cmd" > "$r.txt" 2>&1
  echo "$g $s [$f]: $(tail -1 "$r.txt")"
}
export -f run_row; export G M O D
grep -v '^\s*#' "$T" | grep -v '^\s*$' | while IFS=$'\t' read -r g s f t; do printf '%s\0%s\0%s\0%s\0' "$g" "$s" "$f" "$t"; done |
  xargs -0 -n 4 -P "$J" bash -c 'run_row "$0" "$1" "$2" "$3"' | tee "$O/summary.txt"
n=$(grep -c "STUTTER GATE PASS" "$O/summary.txt"); all=$(grep -c . "$O/summary.txt")
echo "QUICK STUTTER GATE: $n of $all rows PASS (records under $O)"
[ "$n" = "$all" ] && [ "$all" -gt 0 ]
```

---

*TNRP's Declassified Recomp Survival Guide*

# Parte III · Imagen y sonido

Paquetes de texturas HD construidos a partir del propio juego, y el audio y las cinemáticas que lo acompañan.

---

<!-- Capítulo 6: Cómo crear paquetes de texturas HD -->

*Capítulo 6 · Gráficos del juego y pipeline de recursos*

# Cómo crear paquetes de texturas HD

Un manual de campo completo y probado en batalla para poner en marcha paquetes de texturas HD de producción en un juego recién recompilado de forma estática: desde la enumeración estática de los bytes de la ROM o del disco y la captura del alfa de GPU, pasando por los niveles de color directo y la codificación BC7/ASTC 4×4 con cadena de mips completa, hasta la verificación en partidas en vivo. Construido con las herramientas, las reglas y las cicatrices de 24 ports nativos publicados en cuatro generaciones de consolas.

GameCube · GX · Game Boy Advance · PPU · PSP · GE · PlayStation 2 · GS · 24 recetas de ports publicados · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## El orden innegociable del pipeline y las reglas de los paquetes

La mayoría de los proyectos de paquetes de texturas HD fracasan la primera tarde por la misma razón: alguien activa un volcador de texturas en ejecución, juega unos cuantos escenarios, pasa los PNG que hayan caído en el disco a un reescalador con IA y publica un zip. El resultado es un paquete imposible de mantener, cuya cobertura cambia con cada escenario nuevo, cuyo alfa rompe las máscaras de la UI o los efectos translúcidos, y cuyos niveles inferiores muestran bordes negros alrededor de cada recorte.

A lo largo de 24 ports nativos de GameCube, GBA, PSP y PlayStation 2, aprendimos a imponer un orden estricto de seis etapas. Cada etapa crea un artefacto inmutable y verificado por hash antes de que se permita empezar la siguiente.

*Figura 1 — El pipeline de seis etapas de los paquetes de texturas HD. Saltarse la etapa 01 (enumeración estática) o la etapa 02 (captura del alfa de GPU en ejecución) provoca fallos de clave silenciosos y transparencias corruptas que solo se descubren tras horas de reescalado en GPU.*

> Etiquetas del diagrama: ORDEN COMPLETO DE OPERACIONES · NINGUNA ETAPA SE SALTA LA ANTERIOR · 01 · INVENTARIO · ROM/disco estático · Decodifica tablas/bancos. · 0 bytes sin explicar. · Compuerta: ≥96.5% cob. · 02 · ALFA + CLAVES · Subida en ejecución · Mide el alfa de GPU · por clase y hash de clave. · No adivines el alfa · 03 · CLASIFICAR · Deduplicar y cadenas · UI, retrato, pers., · escenario, efecto, suelo. · Muestras A/B juzgadas · 04 · MÁSTERES 4x · Másteres sin pérdida · fp32 determinista. · Margen borde/wrap+relleno. · SHA-256 inmutable · 05 · NIVELES + DDS · RGB directo → paquete · 2x/3x RGB+A separados. · BC7 / ASTC 4×4 + mips. · Respaldo ≤2% RMS · 06 · SELLAR + PROBAR · Prueba en el juego · ZIP texpack-seal-v2. · Claves en combate real. · Verifica PC + 2x-lite · Regla de oro: Los volcados jugando NUNCA sustituyen la etapa 01. Tras la etapa 01, los barridos con partida desbloqueada cierran huecos de paleta/layout en ejecución: cada captura remite al inventario.

> **Reglas permanentes para paquetes de producción**
>
> 1. **La enumeración estática va primero: los volcados jugando nunca son el inventario.** Decodifica primero las tablas, los archivos y los contenedores comprimidos reales de la ROM o del disco, y da cuenta de cada byte ("0 unexplained"). Mide la cobertura como `replaced_keys / whole_static_inventory`. **Por debajo de 96.5% es un fallo.** Los barridos jugando con una partida desbloqueada vienen *después* de que exista el inventario estático, solo para resolver paletas o layouts que dependen de la ejecución, y cada captura de un barrido debe coincidir con un registro del inventario.
> 2. **Captura el alfa real de GPU antes de reescalar nada.** Nunca supongas que el rango de alfa de un juego vale para otro juego de la misma consola. Sondea lo que ESTE juego sube realmente a la GPU por clase y registra la regla exacta junto al inventario.
> 3. **Un único máster 4× inmutable; deriva 3× y 2× con redimensionado de color directo.** Nunca reconstruyas los másteres a partir de un paquete comprimido y nunca redimensiones RGBA premultiplicado (eso destruye el RGB oculto bajo `alpha = 0`). Redimensiona los canales RGB y alfa por separado con Lanczos.
> 4. **Compresión de GPU precargada de todo el paquete con cadenas de mips completas.** Publica los paquetes de PC como **BC7 (DXGI 98)** y los de Android como **ASTC 4×4 (DXGI 134)** dentro de contenedores DDS DX10 con cadenas de mips completas construidas fuera de línea: cero generación de mips sobre la marcha y cero decodificación de PNG durante la partida.
> 5. **La regla de excepción por textura del 2% RMS.** Cada textura comprimida se mide contra su máster tanto en RGB como en alfa (`RMS ≤ 0.02`, es decir, `PSNR ≥ 33.98 dB`; los paquetes de GBA por tile usan `3%`). Si un degradado difícil o un elemento de la UI supera el límite, *solo esa textura* va como DDS RGBA8 sin comprimir, marcado y con todos sus mips (`NPSP v3, word 56 = 1`). Nunca metas PNG sueltos dentro de un paquete comprimido y nunca dejes que una textura difícil bloquee el paquete entero.
> 6. **Cinco entregables estándar + 2×-lite para consolas portátiles.** Construye PC 2×, PC 3×, PC 4× (BC7), Android 2×-lite (ASTC 4×4) y Android completo (2×/3×/4× ASTC 4×4 fusionados). Solo el paquete `-Android-2x-lite` va en consolas portátiles con poca memoria.

*Sección 02 · Extracción e inventario estático*

## Enumeración estática, volcado y contabilidad de bytes

Cuando empiezas un juego nuevo, tu primera tarea no es ejecutar un reescalador: es construir un **inventario completo y enlazable** de cada textura guardada en el disco o el cartucho. Sigue el código de carga real del juego (¡ya elevado en tu recompilación estática!) hacia atrás, desde la llamada que vincula la textura, pasando por la descompresión y las lecturas de archivos, hasta los offsets exactos en bytes.

**Cinco tablas de inventario enlazables.** - `ranges.tsv` — Contenedor, miembro, offset en bytes, longitud almacenada, longitud decodificada, formato y propósito. Ordena por offset inicial y verifica que no queden huecos sin explicar.
- `images.tsv` — Aparición, índice de imagen, tamaño nativo, tamaño almacenado, pitch de fila, paleta, recorte y SHA-256 del RGBA decodificado.
- `keys.tsv` — Nombre de búsqueda exacto del renderizador asociado al ID de imagen deduplicado, la variante de paleta y la política de respaldo.
- `class.tsv` — ID de imagen asociado a la clase de contenido (`ui`, `logo`, `portrait`, `skin`, `stage`, `art`, `effect`, `ground`), la cadena de reescalado, el modo de margen y la política de alfa.
- `LAYOUT.tsv` (GBA) — Ruta de la hoja, posición nativa 1× `(x, y)` y hash esperado del tile de 8×8.

**Tres vistas que guardar por recurso.** 1. **Bytes nativos almacenados** — Los bytes exactos que se entregan a la GPU de la consola antes de decodificar. Hacer el hash de un PNG decodificado produce la clave equivocada en GC/PSP/PS2.
2. **PNG RGBA nativo decodificado** — Arte de referencia para deduplicar, clasificar, inspeccionar el alfa y reescalar.
3. **Metadatos de posición y geometría** — Stride de fila, dimensiones con margen, recorte de subrectángulo dentro de un atlas y vínculos de paleta. Dos registros pueden compartir un mismo máster visual y aun así necesitar claves distintas porque su pitch almacenado es diferente.

**Deduplica dos veces:** deduplica el arte RGBA decodificado antes de reescalar (nunca pagues dos veces tiempo de GPU por píxeles idénticos), pero conserva cada clave y cada aparición distintas en `keys.tsv`.

### Cómo volcar y extraer de forma estática en cada consola

**GameCube · Extractor estático de ISO gxtex.** Recorre los archivos de la ISO (`.act`, `.acb`, `.cdd`, `TPL` o paquetes de disco propios) con un pequeño plugin por juego dentro de `gxtex`. Decodifica con un gemelo en Python del decodificador de texturas GX y contrasta con un volcado en ejecución en vivo (`--validate`) para detectar recursos construidos dinámicamente o sin mapear.

```bash
python3 -m gxtex extract --iso GAME.iso --game GAMEID   --out static/ --validate runtime_dump/ --report extract-report.json
```

**GBA · Mapa de toda la ROM (el estándar Taiketsu).** Mapea primero toda la ROM del cartucho: sigue las tablas de punteros (tablas de luchadores, tablas de animación, flujos de tiles/mapas/paletas comprimidos con LZ77 o la BIOS) y clasifica cada región de la ROM hasta que no quede ningún byte sin explicar. Construye un mapa de referencia 1× `NAGBMAP1` que afirme `missing=0, invalid_layout=0` y luego haz barridos con una partida desbloqueada para vincular las combinaciones dinámicas de paleta/OAM al inventario estático.

```bash
python3 tools/agb/agb_rom_inventory.py GAME.gba --out inv/
python3 tools/agb/agb_assets_build.py --original-root static/   --image-root static/ --scale 1 --output yardstick.nagbmap
```

**PSP · Recorredor de archivos + contraste con las claves del renderizador.** Identifica el contenedor del UMD (archivos AFS, un único `PACKFILE.BIN`, FPK/PRS o tablas de bloques del EBOOT) y decodifica el formato nativo (GIM, TIM2, RHG, RTS/RCS). Contrasta siempre las claves extraídas con la propia biblioteca en C de claves y decodificación del renderizador (`tex_decode.c` / `nge_tex_make_key`) y verifica que no quede ningún byte de archivo sin contabilizar.

```bash
python3 build_static.py GAME.iso static/ --ge-check libtex_decode.so
# Cross-check runtime fight keys with a miss-log probe pack:
# NIMBUS_PSP_TEX_MISS_MAX=100000
```

**PS2 · Contenedor del disco + planos de índices.** Desempaqueta el contenedor del disco (AFS+BPE, CVM/CCS cifrado, FPIX/XPIX/TIM2, LGTX/EBTX o bancos #AMT) en PNG decodificados únicos, `keys.tsv` e `images.tsv` (con las claves de la regla B con alfa a cero y también `key_full`). Guarda planos de índices de paleta de 8 bits (`.idx.png`) cuando un juego cambia de CLUT en ejecución, para poder hornear variantes de paleta tardías sin volver a extraer.

```bash
python3 build_static.py disc/ static/
# Verify static keys against live 3D gameplay upload logs
# before running GPU upscaling.
```

*Sección 03 · Identidad en tiempo de dibujado y contrato de alfa*

## Claves en tiempo de dibujado, hashing y captura del alfa de GPU

Una textura de reemplazo solo aparece en pantalla si el nombre de su archivo coincide con la **clave de búsqueda exacta** que construye el renderizador en tiempo de dibujado. Calcula siempre las claves a partir de los bytes nativos del hardware *antes* de reescalar: una textura de `128×64` pasa a ser de `512×256` a 4×, pero su clave de búsqueda sigue llevando `128x64`.

*Figura 2 — Contratos de clave de textura en tiempo de dibujado en las cuatro familias de consolas. Calcula siempre las claves a partir de los bytes nativos en bruto del hardware ANTES de reescalar, redimensionar o corregir el color.*

> Etiquetas del diagrama: CÓMO CONSTRUYE CADA CONSOLA SU CLAVE DE REEMPLAZO AL DIBUJAR · GAMECUBE (GX · esquema tex1_) · tex1_{W}x{H}_{xxh64(base_blocks)}[_{xxh64(tlut[lo..hi])}]_{gxFmt} · Hash de los bloques en tiles completos del nivel 0 (8×8 / 8×4 / 4×4, 32 B o 64 B). · Indexadas (C4/C8/C14X2): hash del tramo contiguo de TLUT [min_idx .. max_idx] incluido. · PSP (GE · KEYS-V2) · tex1_{SW}x{SH}_{xxh64(active_rows)}[_{xxh64(clut_bank)}]_{psm}[s] · Swizzle ('s'): bloques de 16 B × 8 filas (SW=pitch, SH=ceil8). Lineal: filas justas. · Emite respaldo sin CLUT SOLO cuando 2+ paletas comparten los mismos texels. · PLAYSTATION 2 (GS · regla A frente a regla B) · tex1_{W}x{H}_{xxh64(payload)}[_{xxh64(clut)}]_{psm}[@{full_clut}] · Regla A: hash de la CLUT completa. Regla B: CLUT con alfa a cero + variante @full_clut. · Orden: key@full_clut → key → respaldo sin CLUT. Solo DDS alineado a bloques. · GAME BOY ADVANCE (PPU · mapa de tiles NAGBMAP1) · fnv1a64(8x8_RGBA_zero_transparent) [+ 4-neighbor] → tile DDS · Expande el tile a RGBA 8×8, pon a cero los 4 bytes si A=0, hash de 256 B (4 giros). · Divide hojas en DDS por tile (8·N)² para que los mips no se mezclen entre tiles.

### Trampas de stride y margen en el hash de claves

Uno de los errores más comunes al escribir un extractor para un juego nuevo es hacer el hash de bytes de píxel contiguos en lugar de filas con el pitch del hardware. Supón que una textura lineal de 8 bits mide `13` píxeles de ancho con un pitch de fila de `16` bytes: hay `3` bytes de relleno sin usar al final de cada fila. Si tu extractor hace el hash de `13 × height` bytes contiguos desde el offset 0, la fila 1 incluye esos 3 bytes de relleno y desalinea todas las filas siguientes. En las texturas con swizzle de PSP, el pitch de fila se rellena hasta `16` bytes y la altura se redondea hacia arriba a un múltiplo de `8` filas: en Ridge Racer 2, **292 de 5,445 claves** diferían de las dimensiones almacenadas ingenuas exactamente por esta razón.

### Captura del alfa real de GPU antes de reescalar

Nunca supongas que el formato de disco de una consola es igual a su formato de subida a la GPU. Mide el alfa en las subidas en vivo de **este juego** antes de quemar una sola hora de GPU reescalando másteres:

- **GameCube:** lo opaco es `255`. El alfa no opaco se reescala copiando el alfa en RGB, ejecutando el modelo y tomando el canal 0 (alfa binario recortado de nuevo en `128`). Los formatos GX `0–3` (I4/I8/IA4/IA8) se fuerzan a escala de grises. **Corrección crucial del HUD:** los reescaladores con IA suelen producir alfa `252–254` en bordes sólidos, lo que falla las pruebas de alfa estrictas `alpha == 255` de la UI: hornea `alpha ≥ 252 → 255` (`alpha_snap: 252`) en el paquete.
- **GBA:** el alfa de los tiles del hardware es estrictamente binario `{0, 255}` (el índice de paleta 0 es transparente). Verifícalo con una sonda del alfa subido en fotogramas en vivo, afirma `np.isin(alpha, (0, 255))` antes de codificar y recorta el alfa en `128` después de reducir con Lanczos.
- **PSP:** *¡el alfa varía muchísimo de un juego a otro!* Algunos títulos (Tenkaichi Tag Team, Shin Budokai) suben `128` como opaco y esperan que los paquetes mantengan el alfa máximo por imagen `M = 128`. Otros (Bleach: Heat the Soul 7) guardan `0..128` en el disco en paletas TIM2, intercambian las entradas T8 `8–15 ↔ 16–23` en cada bloque de 32 entradas y reescalan a `min(255, a * 255 // 128)` antes de subir a la GPU (así que los valores de disco `129..254` se saturan a `255`). **Cómo demostrarlo en 2 minutos:** enlaza un paquete sonda diminuto a través del lanzador con `NIMBUS_PSP_TEX_MISS_MAX=100000`, recoge las claves dibujadas en vivo y prueba reglas candidatas de conversión de paleta contra esa lista de fallos hasta que la tasa de aciertos llegue a ~99.5%+.
- **PlayStation 2:** el GS usa `0x80` como opaco (`1.0`). Impón los dos invariantes de alfa de PS2 en cada máster y en cada nivel: **regla (a)**, nunca sobrescribas el RGB bajo `orig_alpha == 0`; **regla (b)**, conserva la paridad del bit 7 (MSB) `(hd_a >= 0x80) == (orig_a >= 0x80)` en cada texel.

*Figura 4 — La geometría del alfa del GS de PlayStation 2 y el contrato de horneado fuera de línea implementado en ps2_fixup.py (port exacto bit a bit de la corrección en ejecución del renderizador de PS2, para que los paquetes se precarguen con cero trabajo de CPU en ejecución).*

> Etiquetas del diagrama: ESCALA DE ALFA DEL GRAPHICS SYNTHESIZER DE PS2 (0x80 = OPACO) Y REGLAS DE HORNEADO · 0x00 .. 0x7F (MSB = 0) · 0x80 .. 0xFF (MSB = 1) · 0x00 transparente · 0x01–0x7F translúcido · 0x80 = 1.0 opaco (¡frontera del MSB del GS!) · INVARIANTES DE HORNEADO DE PS2 (ps2_fixup.py) · Regla (a) RGB con alfa 0: nunca reescribas el RGB bajo orig_alpha == 0 (restaura · bilineal desde los texels originales si a0=True: máscaras de efectos limpias). · Regla (b) paridad del MSB: (hd_a >= 0x80) == (orig_a >= 0x80) en cada texel: · orig>=0x80 && hd<0x80 → clamp 0x80 | orig<0x80 && hd>=0x80 → clamp 0x7F · Mips: RGB ponderado por alfa; alfa del texel superior izquierdo con la regla MSB. · Por qué cruzar el MSB rompe los juegos de PS2: · Muchos shaders de PS2 prueban el bit 7 (AEM / alpha test / máscara de contorno). · Una deriva de 1 LSB del reescalador (0x80→0x7F) agujerea modelos sólidos.

*Sección 04 · Preservación del arte e inferencia*

## Clasificación, reescalado con IA y reglas de margen

Pasar todas las texturas de un juego por un único reescalador genérico o bien derrite la tipografía nítida del HUD, o bien deja a los personajes con cel shading con un aspecto aceitoso y plástico. Separa tu inventario nativo deduplicado en clases revisadas a mano, juzga entre 40–150 muestras representativas en hojas de contacto A/B lado a lado y fija los pesos exactos del modelo (por SHA-256) antes de ejecutar el lote completo.

| Clase de contenido | Receta de cadena publicada | Herramientas y modelos externos (solo nombrados) | Margen y tratamiento de bordes |
|---|---|---|---|
| **UI, HUD, logotipos, glifos** | `pp` (4× limpio) o `pp-checker` | PyTorch + Spandrel ejecutando `4x-PixelPerfectV4` | **Margen de borde (replicado)**: ¡el margen wrap hace que los trazos se cuelen por los bordes opuestos del glifo! |
| **Retratos y arte de la plantilla** | `b50` (50% modelo + 50% vecino más cercano 4×) | `4xHDCube4Compact` (PyTorch + Spandrel) | Margen de borde; conserva el grosor del trazo dibujado a mano sin suavizarlo de más. |
| **Personajes, escenarios, arte, efectos** | `b18s` (0.823 modelo + 0.177 original, alfa suave) | `4xHDCube4Compact` (sprites de GBA: `pp60rb40` + B18) | Margen automático por eje (wrap en texturas que se repiten, borde en recortes); relleno RGB obligatorio bajo los recortes. |
| **Suelo y superficies naturales** | `gtav` (mezcla del modelo a 0.823) | `4xTextures_GTAV_rgt-s_dither` (fondos de GBA: `dd-usv2` + B18) | Margen wrap de `min(16, axis)` para que los tiles de suelo continuos nunca muestren costuras en los bordes de los fragmentos. |
| **Rampas toon y arte en ejecución** | **Excluir (paso directo a 1×)** | Ninguno: deja que sirvan los texels originales de hardware a 1× | Las rampas toon 1D (p. ej., 876 rampas en BT3, 17 en UN5) y las tiras o textos teñidos en ejecución nunca van en paquetes estáticos. |

> **Reescalado determinista en varias GPU y relleno de color en recortes**
>
> Usa inferencia por tiles (núcleo de tile de `256 px` + `32 px` de contexto solapado; reduce el núcleo a la mitad hasta `32` si te quedas sin memoria), `fp32` determinista (semilla 0), y verifica una muestra compartida entre GPU antes de repartir una ejecución: nuestros fragmentos de la RTX 5070 y la RTX 2080 SUPER coincidieron con `≤ 1/255` por canal. Extiende siempre los colores visibles del borde bajo los píxeles transparentes del follaje recortado y las calcomanías antes de reescalar: en Ridge Racer 2, saltarse el relleno de color en los recortes desplazó los bordes de alfa de las flechas de la carretera `+2.56 px`; añadir el relleno por sangrado de color redujo el desplazamiento a `-0.41 px`.
>
> *Las herramientas de terceros nombradas arriba (PyTorch, Spandrel, Pillow, NumPy, los pesos de los modelos Real-ESRGAN/ESRGAN, y los codificadores Compressonator/BC7 y astcenc) son herramientas externas: su código fuente nunca se reproduce aquí.*

*Sección 05 · Niveles y empaquetado con compresión de GPU*

## Niveles de color directo, división en tiles de GBA y empaquetado DDS

Cuando tus másteres 4× superan la validación y sus hashes SHA-256 quedan registrados, deriva los niveles inferiores (`3×` y `2×`) a partir de los másteres 4×, nunca de un zip comprimido antiguo ni de un WebP con pérdida. En GameCube, PSP y PS2, nunca llames directamente a `RGBA.resize()` de Pillow: separa primero `RGB` y `A` en canales distintos para que el RGB oculto bajo `alpha = 0` sobreviva intacto.

*Figura 3 — Redimensionado de color directo con canales separados frente a redimensionado de RGBA premultiplicado. Esta sola corrección reparó el RGB oculto en 4,104 másteres de Budokai, 6,079 másteres de Budokai 2, 1,812 másteres de Sagas y 25,690 másteres de Taiketsu.*

> Etiquetas del diagrama: POR QUÉ LOS NIVELES INFERIORES REDIMENSIONAN RGB Y ALFA APARTE ("REPARACIÓN DE COLOR DIRECTO") · ✗ MAL: Pillow RGBA.resize((2W, 2H), LANCZOS) · Pillow premultiplica RGB × alfa internamente antes de remuestrear: · Borde máster 4x · RGB=(255,210,80) · A=0 (RGB oculto) · → · Premultiplica · RGB × 0 = (0,0,0) · → · Salida 2x / 3x · ¡Borde negro! · El RGB oculto bajo A=0 se borra a negro; el filtrado bilineal y · los shaders que leen RGB sin mirar el alfa muestran costuras y pierden color. · ✓ BIEN: separa canales → redimensiona aparte → une · Conserva el RGB directo y la política exacta de alfa (repair.py): · rgb = im.convert('RGB') · .resize(sz, LANCZOS) · + · a = im.getchannel('A') · .resize(sz, LANCZOS) · → · putalpha · ¡Limpio! · El RGB oculto sobrevive intacto; el alfa binario se recorta en 128 si hace falta; · se verifica exigiendo coincidencia del 100% en los bytes del canal alfa.

### Aislamiento por tile y relleno del RGB oculto en GBA

En Game Boy Advance, codificar hojas completas de sprites o fondos como BC7/ASTC hace que los tiles de 8×8 vecinos se mezclen entre sí a través de los niveles de mip y de los límites de los bloques de 4×4. En su lugar, `gba_tile_split.py` recorta cada tile `(8·N)²` referenciado de su hoja, hornea fuera de línea cualquier curva de LUT de color de 5 bits lineal a tramos (`lut_id`), afirma un alfa estrictamente binario `{0, 255}`, deduplica por el SHA-256 de los píxeles horneados y rellena cada texel con `alpha = 0` con el RGB del texel visible más cercano dentro del **mismo bloque de 4×4**, para que el codificador de bloques no desperdicie bits ajustando el ruido de ringing de Lanczos.

*Figura 5 — Por qué los paquetes de GBA dividen las hojas en texturas DDS por tile y rellenan los texels transparentes con el RGB visible más cercano del mismo bloque (gba_tile_split.py) antes de la compresión BC7 / ASTC 4×4.*

> Etiquetas del diagrama: PAQUETES DE TILES REGLA 3.8 DE GBA: AISLAR TILES DE 8×8 Y RELLENAR RGB OCULTO PARA BC7/ASTC · 1. Hoja máster (4× = 32 px/tile) · Tile A · Tile B · Tile C · Tile D · Codificar hojas enteras · deja que los mips bajos · mezclen el tile B con el A · entre bloques de 4×4. · → · 2. gba_tile_split.py (DDS por tile) · • Recorta el tile (8·N)² exacto de la hoja · • Hornea la curva LUT (lut_id → 0) · • Afirma alfa binario {0, 255} · • Deduplica por píxeles (SHA-256) · tiles/<hh>/<hash16>.dds + map.nagbmap · Cada tile tiene su propia cadena de mips aislada. · → · 3. RGB oculto más cercano 4×4 · A=0 toma RGB del bloque · Texels A=0 heredan el RGB · del texel A>0 más cercano · en el MISMO bloque 4×4. · Cero cambios visibles; · ¡sin desperdicio BC7/ASTC!

### Formato DDS DX10 final y respaldo del 2% por textura

Las cuatro consolas comparten un mismo contenedor DDS DX10 final construido por `texpack.py` + `texpack_codec` (un envoltorio compilado en C++ sobre los codificadores BC7/ASTC). Cada textura lleva una cadena de mips completa hasta `1×1` (RGB ponderado por alfa; alfa superior izquierdo para la regla MSB de PS2, alfa medio en los demás casos) y metadatos NPSP en las palabras reservadas de la cabecera `32..68` (alfa máximo horneado, número mágico `0x5053504E`, versión `2` comprimida / `3` excepción original, dimensiones lógicas, alfa máximo/mínimo decodificado medido e indicadores de horneado de PS2).

*Figura 6 — El contrato DDS DX10 final y la compuerta de excepción del 2% RMS por textura. Un degradado o una tira de UI difícil recurre por sí solo al respaldo como DDS RGBA8 marcado con todos sus mips, sin frenar ni inflar nunca el resto del paquete.*

> Etiquetas del diagrama: COMPUERTA DE CALIDAD POR TEXTURA Y CONTRATO DDS DX10 FINAL (texpack.py) · PNG del nivel + horneado · • GC: alpha≥252 → 255 · • PS2: hd_fix + MSB · • Cadena de mips completa · Comprimir + medir · PC: BC7 (DXGI 98, q=2) · Android: ASTC 4×4 (134) · Decodif. U8 + FP16 · Compuerta por textura · RGB RMS ≤ 2% (≥33.98 dB) · Alfa RMS ≤ 2% · y W%4==0, H%4==0* · PASS · Publica el DDS DX10 comprimido · NPSP v2 · word56=0 · DXGI 98 o 134 · FAIL · Publica DDS original marcado · NPSP v3 · word56=1 · RGBA8 (DXGI 28) · SOLO esta textura usa el respaldo; nunca PNG. · *Las texturas no alineadas a 4×4 en GC/PS2/GBA van como DDS marcado de píxeles originales ("alineación de bloque"), contadas aparte de las excepciones de calidad del 2% RMS.

```bash
# 1. Build the C++ BC7/ASTC codec helper once:
cmake -S tools/texpack -B build-texpack -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-texpack

# 2. Encode one tier (resumable via textures.jsonl):
python3 tools/texpack/texpack.py build masters-4x.zip   --output out/pc-4x --report rep/pc-4x   --format bc7 --quality 2 --codec build-texpack/texpack_codec   --profile gc --tier 4 --jobs 8 --resume

# 3. For Android ASTC 4x4 (measures both U8 and FP16 Vulkan decode against 2% RMS):
python3 tools/texpack/texpack.py build masters-4x.zip   --output out/android-2x --report rep/android-2x   --format astc4 --quality 60 --codec build-texpack/texpack_codec   --profile gc --tier 2 --jobs 8 --resume

# 4. Seal reproducibly and package as a 1980-01-01 stored ZIP:
python3 tools/texpack/texpack_seal.py out/pc-4x rep/pc-4x
python3 tools/texpack/texpack_dist.py dist/GameHD-PC-4x.zip out/pc-4x GameHD
```

*Sección 06 · Reproducibilidad y prueba en vivo*

## Sellado reproducible, cobertura y prueba en vivo

Un zip que termina de construirse *no* demuestra que un paquete funcione. Cada paquete debe superar cuatro comprobaciones objetivas antes de publicarse:

1. **Sellado determinista y relectura (`texpack_seal.py` + `texpack_dist.py`):** cada DDS del disco debe coincidir con el `output_sha256` de su diario. Saca todos los campos que dependen de la ejecución (`generated`, `host`, `elapsed_seconds`, rutas locales) a `seal.json`, marca `"sealed": "texpack-seal-v2"`, verifica que `"game"` y `"keys_version"` aparezcan dentro de los primeros 16 KB de `manifest.json` (para que el escáner rápido del lanzador los encuentre), escribe miembros `ZIP_STORED` ordenados con la marca de tiempo fija `1980-01-01 00:00:00` y el modo `0644`, y luego vuelve a leer el zip entero byte a byte. Las mismas entradas producen exactamente el mismo SHA-256 en cualquier máquina y cualquier día.
2. **Comprobación del paquete frente a los másteres y del cargador de claves:** verifica que cada clave de salida remita al máster original registrado (detecta variantes de paleta equivocadas que comparten una clave, como ocurrió con 6 texturas de Tenkaichi 3) y ejecuta la comprobación real del cargador en C++ contra el zip extraído (el 100% de las búsquedas positivas aciertan, el 100% de las sondas negativas fallan).
3. **Cobertura estática de todo el inventario (≥ 96.5%):** calcula `replaced_in_pack / static_inventory_total` e indica explícitamente ambos números. Contrasta con las claves registradas en un combate o una carrera reales (p. ej., 334/334 claves estáticas de carrera en Ridge Racer 2; 99.517% de aciertos de dibujado sobre un conjunto reservado en Taiketsu).
4. **Prueba real en el lanzador (PC + Android 2×-Lite):** nunca pruebes con una variable de entorno ni con un lanzamiento directo del host (¡eso oculta enlaces rotos del manifiesto del lanzador!). Enlaza el zip a través de la interfaz real del lanzador, empieza un combate o una carrera reales (los menús no son prueba), confirma que no hay trabajo de texturas HD sobre la marcha en el hilo del renderizador e inspecciona a simple vista los bordes de la UI, los recortes de alfa y los trajes tanto en PC como en una consola portátil Android que ejecute `-Android-2x-lite`.

*Sección 07 · Manual de supervivencia*

## 14 trampas curtidas en batalla que rompen los paquetes de texturas

Cada trampa de abajo ocurrió de verdad durante nuestras producciones de 24 juegos y costó horas reales antes de que la convirtiéramos en una comprobación automática. Lee esta lista antes de lanzar tu primer reescalado.

- **1. Volcados jugando disfrazados de extracción** *(GBA / TriBA)* Volcar texturas mientras juegas deja fuera las salas no visitadas, los trajes alternativos y las fases de los jefes: el recuento crece en cada ejecución (¡+5,570 en una sola demo en reposo!) sin denominador. Construye siempre primero el inventario estático de la ROM o el disco (≥96.5% de cobertura).

- **2. Copiar la regla de alfa de otro juego** *(Bleach frente a Tag Team)* Tag Team sube 128 como opaco, así que su paquete conserva 128. Bleach guarda 128 en el disco pero reescala `min(255, a*255//128)` antes de subir a la GPU. Aplicar a Bleach la regla 128 de Tag Team dejó a los personajes medio transparentes y rompió todas las claves de paleta.

- **3. Redimensionado premultiplicado que borra el RGB oculto** *(GC y GBA)* El `Image.resize()` estándar sobre RGBA premultiplica por el alfa, vuelve negro el RGB oculto bajo `A=0` y crea bordes oscuros en los niveles inferiores. Separa siempre los canales RGB y de alfa L y redimensiónalos por separado (`repair.py`).

- **4. Alfa 252–254 del reescalador que falla la prueba de alfa de la UI** *(Budokai 1)* Los reescaladores neuronales dejan 252–254 en los bordes opacos. Los shaders de UI de GameCube que prueban `alpha == 255` descartan esos píxeles y dejan agujeros dentados. Hornea `alpha ≥ 252 → 255` mediante `alpha_snap: 252` en el perfil de paquete de GC.

- **5. Margen wrap que se cuela por los bordes del glifo** *(Tag Team)* El margen wrap funciona para tiles de suelo continuos, pero en glifos de texto e iconos del HUD copia trazos del borde derecho al borde izquierdo. Usa siempre margen replicado/de borde para UI, logotipos, retratos y glifos.

- **6. Ancho/alto almacenados ≠ tamaño de clave del renderizador** *(RR2 y Another Road)* Las texturas de PSP cuyo tamaño no es potencia de dos rellenan el pitch de fila hasta 16 B y la altura hasta 8 filas. Hacer el hash de los tamaños almacenados ingenuos perdió 292 claves en Ridge Racer 2 y 218 en Another Road. Contrasta las claves con la propia función de claves del renderizador.

- **7. Falta de sangrado de color bajo el alfa recortado** *(Ridge Racer 2)* Los recortes de follaje y de flechas de la carretera con RGB negro bajo `A=0` desplazan los bordes al reescalar y generar mips (`+2.56 px` de desplazamiento del borde). Extender el RGB visible bajo los texels transparentes redujo el desplazamiento a `-0.41 px`.

- **8. Recortar en seco el alfa suave en 128** *(Tag Team)* La mezcla B18 de serie umbralizaba el alfa en 128 y destrozaba los degradados suaves de humo, aura y brillo. Reserva los recortes de alfa en seco solo para los tiles de GBA con alfa binario; usa el alfa suave de `b18s` en PSP y PS2.

- **9. Generar de más respaldos sin CLUT en PSP** *(Pipeline de PSP)* Escribe una clave de respaldo sin paleta solo cuando *dos o más paletas* compartan exactamente los mismos texels. Añadir respaldos a texturas de una sola paleta oculta errores de paleta y provoca cambios al traje equivocado.

- **10. Cruce del bit 7 (MSB) del alfa de PS2 y RGB con A=0** *(IW, SDBZ, BT3, UN5)* Una deriva de 1 LSB del reescalador de `0x80` a `0x7F` invierte el bit 7 del GS y abre agujeros en los modelos o rompe las pasadas de contorno. Hornea `ps2_fixup.hd_fix` fuera de línea y refina los bloques cuya decodificación BC7/ASTC cruza `0x80`.

- **11. Mezcla de mips entre tiles de hojas de GBA y ringing de BC7** *(SABA y KirBA)* Las hojas de sprites comprimidas mezclan los tiles de 8×8 adyacentes a partir del mip 1+. Divide las hojas en texturas DDS aisladas por tile (`gba_tile_split.py`) y rellena los texels con `A=0` con el RGB visible más cercano del mismo bloque de 4×4.

- **12. Tratar la regla del 2% como un fallo de todo el paquete** *(Shin Budokai)* Que 186 texturas superen el 2% RMS NO hace fallar el paquete: esas 186 van como excepciones DDS RGBA8 sin comprimir y marcadas, mientras que el ~90% restante sigue comprimido. Informa del número de excepciones; nunca relajes el límite ni hagas fallar el paquete entero.

- **13. Reconstruir másteres a partir de paquetes o de WebP** *(SSW, BT3, UN5)* Reconstruir másteres 4× a partir de un nivel inferior o de un WebP con pérdida solo coincidió en 1 de 346 imágenes en Supersonic Warriors. Los másteres son fuentes sagradas, sin pérdida y fijadas por hash; deriva siempre cada nivel y cada DDS directamente de los másteres originales.

- **14. Pasar tamaños no alineados a 4×4 a los códecs de GPU** *(GC y PS2)* WebGPU y el cargador de PS2 rechazan dimensiones de bloque con relleno en texturas cuyo ancho o alto lógico no es múltiplo de 4. Envía automáticamente las texturas de nivel 0 no alineadas a DDS RGBA8 marcado con los píxeles originales (`block alignment`).

*Sección 08 · Referencia de campo de 24 ports nativos*

## Matriz de referencia de campo de paquetes de texturas de 24 juegos

Antes de diseñar un pipeline para un juego nuevo, busca abajo el título publicado más parecido al tuyo (misma consola y, después, misma familia de archivos/contenedores o mismo comportamiento del alfa) y adopta sus ajustes y lecciones ya probados.

### GameCube · 3 ports publicados (GD7E70 · GZ3E70 · GZEE70)

| Consola | Juego e ID | Fuente estática y escala | Contrato de claves | Contrato de alfa | Receta de modelo y lección clave |
|---|---|---|---|---|---|
| [GameCube] | **DBZ: Budokai**GD7E70 | ISO estática (.act/.acb/.cdd/TPL; 5,281 únicas) | `tex1_ + TLUT [lo..hi]` | Opaco 255 + ajuste ≥252; niveles de RGB directo | 4xHDCube4Compact (fp16); corregido el alfa 252–254 del HUD y 4,104 másteres con RGB oculto |
| [GameCube] | **DBZ: Budokai 2**GZ3E70 | ISO estática (.act/.acb/.cdd; 6,677 únicas) | `tex1_ + TLUT [lo..hi]` | Opaco 255 + ajuste ≥252; niveles de RGB directo | 4xHDCube4Compact; 6,079 másteres con RGB oculto reparados con Lanczos por canales separados |
| [GameCube] | **DBZ: Sagas**GZEE70 | Archivo estático del disco + unión en ejecución (4,167 únicas) | `tex1_ + TLUT [lo..hi]` | Opaco 255 + ajuste ≥252; niveles de RGB directo | 4xHDCube4Compact (tile 256+32, margen wrap 16); paquetes BC7 y ASTC 4×4 |

### Game Boy Advance · 10 ports publicados (2 TNRP · 3 SABA · 2 KirBA · 3 TriBA)

| Consola | Juego e ID | Fuente estática y escala | Contrato de claves | Contrato de alfa | Receta de modelo y lección clave |
|---|---|---|---|---|---|
| [GBA] | **DBZ: Taiketsu (modelo)**BDBE70 | Mapa estático de toda la ROM + tabla de animación @0x6fc9c0 + barridos | `8×8 RGBA FNV-1a (A=0 zeroed) · NAGBMAP1` | Binario {0,255}; reparación de RGB directo (25,690 másteres) | Estándar de GBA: contabilidad de bytes de la ROM, sondeo de dibujado reservado 99.517%, mezcla B18 0.823 |
| [GBA] | **DBZ: Supersonic Warriors**AZJE70 | Tabla estática de luchadores @0x608004 + LZ77 + volcados | `8×8 RGBA FNV-1a · NAGBMAP1 (23,456 char)` | Binario {0,255}; niveles de RGB directo | Cadenas por clase (pp, pp-checker, hdcube-blend, gtav); sin mezcla B18 |
| [GBA] | **Sonic Advance**ASOE78 | Inventario estático de la ROM (68,441 tiles, cota de 96.75%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binario {0,255} verificado con sonda en ejecución | spr: pp60rb40+B18; fondos/metatiles: dd-usv2+B18; DDS por tile + RGB oculto más cercano |
| [GBA] | **Sonic Advance 2**A2NE78 | Inventario estático de la ROM (120,015 tiles, cota de 98.11%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binario {0,255} verificado con sonda en ejecución | 11,328 hojas fusionadas; 5 unidades single-pak con su propio index.tsv; sample40 preaprobada |
| [GBA] | **Sonic Advance 3**B3SE78 | Inventario estático de la ROM (121,937 tiles, cota de 98.37%) | `8×8 RGBA FNV-1a · per-tile DDS (gba-tiles)` | Binario {0,255} verificado con sonda en ejecución | 16,080 archivos fusionados (9,677 spr / 6,403 bg); 98.27% de cobertura del paquete |
| [GBA] | **Kirby: Amazing Mirror**B8KE01 | Inventario estático de la ROM (143,272 no uniformes) + barridos | `8×8 RGBA FNV-1a + 364 4-neighbor contexts` | Binario {0,255} (verificado con agb_alpha_probe) | Detectado un error de recuento de la máscara de carga de 11 bits; 820,348 entradas de tile simples + 364 de contexto |
| [GBA] | **Kirby: Nightmare in Dream Land**A7KE01 | Inventario estático de la ROM (124,514 tiles, 96.67% colocados) | `8×8 RGBA FNV-1a + 635 4-neighbor contexts` | Binario {0,255} (alfa subido auditado) | 33 flujos single-pak divididos; los raíles procedurales de Air Grind, excluidos explícitamente |
| [GBA] | **Zelda: A Link to the Past**AZLE01 | Primer paquete de hojas de GBA (sus lecciones llevaron a la regla estática) | `8×8 RGBA FNV-1a · NAGBMAP1 + LUT curve` | Binario {0,255}; LUT de color de ALTTP horneada | Enseñó por qué la extracción jugando se desvía; dio origen a la regla del inventario estático ≥96.5% |
| [GBA] | **Zelda: Four Swords**AZLE01 | Cartucho AZLE01 compartido (ruta multijugador aparte) | `8×8 RGBA FNV-1a · NAGBMAP1 + FS LUT` | Binario {0,255}; LUT de color FS_TMC horneada | Un cartucho con varios juegos exige contabilizar cada ruta por separado y deduplicar tiles con la LUT horneada |
| [GBA] | **Zelda: The Minish Cap**BZME01 | Primer paquete de hojas de GBA (junto con ALTTP/FS) | `8×8 RGBA FNV-1a · NAGBMAP1 + TMC LUT` | Binario {0,255}; LUT FS_TMC_DARK/BRIGHT | Demostró el horneado de una LUT de color de 5 bits lineal a tramos antes de la compresión por bloques |

### PlayStation Portable · 6 ports publicados

| Consola | Juego e ID | Fuente estática y escala | Contrato de claves | Contrato de alfa | Receta de modelo y lección clave |
|---|---|---|---|---|---|
| [PSP] | **Gundam vs. Gundam NEXT PLUS (modelo)**NPJH50107 | 4 AFS → XOR por palabra → .pzz → GIM (3,456 únicas, 0 fallos) | `KEYS-V2 swizzled 16×8 pitch (0 fallbacks)` | 0..255 completo (M=255; nunca 0x80) | Estándar PSP 2.2/2.4: C1 + suelo gtav_b18s; precarga BC7/ASTC; 37/3,453 exc. del 2% |
| [PSP] | **Bleach: Heat the Soul 7**NPHG00087 | 707 FPK → PRS → TIM2/TTD (3,580 únicas, 0 sin contab.) | `KEYS-V2 tight linear rows + GE palette banks` | Disco 0..128 → GE min(255, a*255//128) + intercambio T8 | Enseñó la lección de alfa #1: mide primero la subida real a la GPU con un paquete sonda de registro de fallos |
| [PSP] | **DBZ: Tenkaichi Tag Team**ULUS10537 | Un único PACKFILE.BIN (14,097 entradas, 71,391 zlib) | `KEYS-V2 level-0 TSIZE; multi-palette fallback` | M por imagen conservado (muchos 128 opacos); b18s suave | Enseñó el alfa suave b18s (no el recorte en seco en 128) y el margen de borde en tiras de glifos |
| [PSP] | **DBZ: Shin Budokai**ULUS10081 | 5 AFS → bancos #AMT + EBOOT (1,524 únicas) | `KEYS-V2 stride×padded rows (9 fallbacks)` | M por imagen de Tag Team conservado (b18s suave) | Enseñó la regla del 2% por textura (186 excepciones informadas, nunca tratadas como fallo del paquete) |
| [PSP] | **DBZ: Shin Budokai Another Road**ULUS10234 | 8 AFS → bancos #AMB/#AMT (2,431 únicas, 0 sin contab.) | `KEYS-V2 stride×padded rows (32 fallbacks)` | M por imagen de Tag Team conservado (b18s suave) | Detectó a tiempo 218 claves con stride equivocado; demostró 99.54% de aciertos de dibujado en vivo con un canonicalizador |
| [PSP] | **Ridge Racer 2**UCES00422 | Tabla de bloques del EBOOT → LZ por bytes de RRP.DAT → .RTS/.RCS | `KEYS-V2 padded pitch & ceil-8 height (5,445)` | M por imagen conservado; relleno RGB obligatorio en recortes | 292 claves NPOT diferían del tamaño almacenado; el relleno de color en recortes eliminó el desplazamiento de bordes |

### PlayStation 2 · 5 ports publicados

| Consola | Juego e ID | Fuente estática y escala | Contrato de claves | Contrato de alfa | Receta de modelo y lección clave |
|---|---|---|---|---|---|
| [PS2] | **Ultimate Ninja 5 (modelo)**SLES55605 | DATA.CVM cifrado → gzip → CCS (9,962 únicas) | `KEYS-V2 Rule B (alpha-0 CLUT) + @fullclut` | ps2-un5: msb=2, own_alpha, a0=off; 0x80 opaco | Modelo PS2 2.2/2.4: horneado hd_fix fuera de línea, 17 rampas omitidas, zips reproducibles byte a byte |
| [PS2] | **Yu Yu Hakusho Forever**SLPS25499 | DATA.DAT (839 entradas) → LZ LGTX/EBTX (2,682 únicas) | `KEYS-V2 Rule A (full CLUT, 2,625 keys)` | Reglas (a) y (b) de PS2; 0x80 opaco | Verificación en un combate 3D en vivo (1,901 fotogramas / 591,759 dibujados de texturas respaldados por subidas) |
| [PS2] | **DBZ: Budokai Tenkaichi 3**SLUS21678 | AFS + BPE → TexFile/TexEntry (13,225 únicas, 0 sin contab.) | `KEYS-V2 Rule B (876 toon ramps pass-through)` | ps2-bt3: msb=2 + own_alpha dentro de ±8, a0=off | 6 errores de paleta con clave compartida detectados por la comprobación paquete-másteres; entre GPU ≤1/255 |
| [PS2] | **DBZ: Infinite World**SLUS21842 | Bancos #AMT de USR en el disco (2,788 bancos, 8,465 únicas) | `KEYS-V2 Rule A + 106 CLUT-free fallbacks` | ps2-iw: msb=1 + a0=on (7,427 texturas limitadas) | 1,086 texturas con todo el alfa a 0 conservadas; 4,722 originales recortados tratados sin problemas |
| [PS2] | **Super Dragon Ball Z**SLUS21442 | Cifrado de GAME.DAT / INFO.DAT → FPIX/XPIX/TIM2 (1,443) | `KEYS-V2 Rule A + 5 CLUT-free fallbacks` | ps2-sdbz: reglas (a) y (b), msb=1 + a0=on (579) | Primer paquete de PS2 en hornear limpiamente las reglas (a) y (b); el validador admite el valor de límite 0x7F |

*Sección 09 · Código completo y reutilizable del kit de herramientas Nimbus*

## Módulos de referencia reutilizables (línea por línea en orden de lectura)

A continuación está el kit de herramientas Nimbus reutilizable, completo y autónomo, que necesitas para calcular el hash de las claves, derivar niveles de color directo, dividir tiles de GBA, hornear las correcciones del GS de PS2, validar paquetes DDS DX10 con la compuerta del 2% RMS por textura y sellar zips de publicación reproducibles para un **juego nuevo** en las cuatro consolas. Las dependencias de terceros (`numpy`, `Pillow`, codificadores BC7/ASTC) se nombran, nunca se reproducen; todas las rutas específicas de cada juego están parametrizadas.

**Listado — 1. xxh64.py — Hasher de claves XXH64 en Python puro (semilla 0)** (Python 3 · 26 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""XXH64 (seed 0 by default) in plain Python, for checking small inputs (palettes) offline. Written from the published XXH64 algorithm
(the xxHash specification); checked in tests against the specification's test vectors."""
M = (1 << 64) - 1
P1, P2, P3, P4, P5 = 0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9, 0x85EBCA77C2B2AE63, 0x27D4EB2F165667C5
def _rotl(x, r): return ((x << r) | (x >> (64 - r))) & M
def _round(acc, lane): acc = (acc + lane * P2) & M; acc = _rotl(acc, 31); return (acc * P1) & M
def _merge(acc, v): acc ^= _round(0, v); return (acc * P1 + P4) & M
def xxh64(data, seed=0):
    b = bytes(data); n = len(b); i = 0
    if n >= 32:
        v1, v2, v3, v4 = (seed + P1 + P2) & M, (seed + P2) & M, seed & M, (seed - P1) & M
        while i + 32 <= n:
            v1 = _round(v1, int.from_bytes(b[i:i + 8], 'little')); v2 = _round(v2, int.from_bytes(b[i + 8:i + 16], 'little'))
            v3 = _round(v3, int.from_bytes(b[i + 16:i + 24], 'little')); v4 = _round(v4, int.from_bytes(b[i + 24:i + 32], 'little')); i += 32
        h = (_rotl(v1, 1) + _rotl(v2, 7) + _rotl(v3, 12) + _rotl(v4, 18)) & M
        for v in (v1, v2, v3, v4): h = _merge(h, v)
    else: h = (seed + P5) & M
    h = (h + n) & M
    while i + 8 <= n: h ^= _round(0, int.from_bytes(b[i:i + 8], 'little')); h = (_rotl(h, 27) * P1 + P4) & M; i += 8
    if i + 4 <= n: h ^= (int.from_bytes(b[i:i + 4], 'little') * P1) & M; h = (_rotl(h, 23) * P2 + P3) & M; i += 4
    while i < n: h ^= (b[i] * P5) & M; h = (_rotl(h, 11) * P1) & M; i += 1
    h ^= h >> 33; h = (h * P2) & M; h ^= h >> 29; h = (h * P3) & M; h ^= h >> 32
    return h
def hexdigest(data, seed=0): return '%016x' % xxh64(data, seed)
```

**Listado — 2. gx.py — Tamaños de bloque GX de GameCube, rango contiguo de TLUT y nombres de clave tex1_** (Python 3 · 88 líneas)

```python
"""GX texture format facts, buffer-size rules, and the tex1_ naming used by the GXRuntime renderer's texture dump
(gxcore_draw.cpp sagas_texture_dump / texture_replacement.cpp compute_referenced_tlut_hash)."""
from .xxh64 import xxh64

I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8, C4, C8, C14X2, CMPR = 0, 1, 2, 3, 4, 5, 6, 8, 9, 10, 14
TL_IA8, TL_RGB565, TL_RGB5A3 = 0, 1, 2

FORMAT_NAMES = {I4: 'I4', I8: 'I8', IA4: 'IA4', IA8: 'IA8', RGB565: 'RGB565', RGB5A3: 'RGB5A3', RGBA8: 'RGBA8',
                C4: 'C4', C8: 'C8', C14X2: 'C14X2', CMPR: 'CMPR'}
TLUT_NAMES = {TL_IA8: 'IA8', TL_RGB565: 'RGB565', TL_RGB5A3: 'RGB5A3'}

# (block width, block height) in texels; every block is 32 bytes except RGBA8 (64)
BLOCK = {I4: (8, 8), C4: (8, 8), CMPR: (8, 8),
         I8: (8, 4), IA4: (8, 4), C8: (8, 4),
         IA8: (4, 4), RGB565: (4, 4), RGB5A3: (4, 4), RGBA8: (4, 4), C14X2: (4, 4)}

def is_ci(fmt):
    return fmt in (C4, C8, C14X2)

def tex_buffer_size(w, h, fmt, mips=False, max_lod=0):
    """GXGetTexBufferSize."""
    bw, bh = BLOCK.get(fmt, (1, 1))
    bits = 64 if fmt == RGBA8 else 32
    if not mips:
        return bits * ((w + bw - 1) // bw) * ((h + bh - 1) // bh)
    total = 0
    while max_lod:
        total += bits * ((w + bw - 1) // bw) * ((h + bh - 1) // bh)
        if w == 1 and h == 1:
            return total
        w = 1 if w < 2 else w // 2
        h = 1 if h < 2 else h // 2
        max_lod -= 1
    return total

def referenced_range(fmt, base):
    """(lo, hi) palette indices referenced by the base-level bytes, or None (lo > hi)."""
    if fmt == C4:
        if not base:
            return None
        lo = min(min(b & 0xF, b >> 4) for b in set(base))
        hi = max(max(b & 0xF, b >> 4) for b in set(base))
    elif fmt == C8:
        if not base:
            return None
        lo, hi = min(base), max(base)
    else:
        vals = [((base[i] << 8) | base[i + 1]) & 0x3FFF for i in range(0, len(base) - 1, 2)]
        if not vals:
            return None
        lo, hi = min(vals), max(vals)
    return (lo, hi) if lo <= hi else None

def texture_name(w, h, fmt, data, tlut=None, ext='png'):
    """Renderer dump name for a texture, or None when the renderer would not dump it (CI without enough TLUT).
    data: texel bytes starting at the base level (may extend past it); tlut: palette bytes from the TLUT
    address on (as much as is available)."""
    base = bytes(data[:tex_buffer_size(w, h, fmt)])
    th = xxh64(base)
    if is_ci(fmt):
        if tlut is None:
            return None
        r = referenced_range(fmt, base)
        if r is None:
            return None
        lo, hi = r
        if 2 * (hi + 1) > len(tlut):
            return None
        lh = xxh64(bytes(tlut[2 * lo:2 * (hi + 1)]))
        return f'tex1_{w}x{h}_{th:016x}_{lh:016x}_{fmt}.{ext}'
    return f'tex1_{w}x{h}_{th:016x}_{fmt}.{ext}'

def parse_name(name):
    """tex1_ name -> dict(w, h, texhash, tluthash|None, fmt) or None."""
    stem = name.rsplit('/', 1)[-1].split('.', 1)[0]
    p = stem.split('_')
    if len(p) not in (4, 5) or p[0] != 'tex1':
        return None
    try:
        w, h = (int(v) for v in p[1].split('x'))
        return {'w': w, 'h': h, 'texhash': p[2], 'tluthash': p[3] if len(p) == 5 else None, 'fmt': int(p[-1])}
    except ValueError:
        return None
```

**Listado — 3. repair.py — Derivación de niveles inferiores con color directo y alfa separado (4x → 3x / 2x)** (Python 3 · 185 líneas)

```python
#!/usr/bin/env python3
"""Rebuild lower GX texture tiers without alpha-premultiplying their RGB.

Sources are read only. Candidate packs are immutable: masters and unchanged
lower images are hardlinks, never opened for writing. Never edit them in place.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
from io import BytesIO
import json
import os
from pathlib import Path
import re
import shutil
import sys
import time

import numpy as np
from PIL import Image, __version__ as pillow_version

def sha(data):
    return hashlib.sha256(data).hexdigest

def read_image(path):
    before = path.stat
    data = path.read_bytes
    with Image.open(BytesIO(data)) as opened:
        if opened.mode != 'RGBA':
            raise ValueError(f'Expected RGBA master/tier: {path}: {opened.mode}')
        image = opened.copy
    after = path.stat
    if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns):
        raise ValueError(f'Source changed while reading: {path}')
    return image, {'sha256': sha(data), 'bytes': len(data), 'mtime_ns': after.st_mtime_ns}

def resize_channels(master, size, binary):
    """Straight RGB and independent alpha; never resize an RGBA image."""
    rgb = master.convert('RGB').resize(size, Image.Resampling.LANCZOS)
    alpha = master.getchannel('A').resize(size, Image.Resampling.LANCZOS)
    if binary:
        alpha = alpha.point(lambda x: 255 if x >= 128 else 0)
    rgb.putalpha(alpha)
    return rgb

def binary_alpha(image):
    histogram = image.getchannel('A').histogram
    return not any(histogram[1:255])

def hidden_count(image):
    a = np.asarray(image)
    return int(np.count_nonzero((a[:, :, 3] == 0) & np.any(a[:, :, :3] != 0, axis=2)))

def process(job):
    source, destination, name = job
    source = Path(source)
    destination = Path(destination) if destination else None
    m = re.match(r'^tex1_(\d+)x(\d+)_', name)
    if not m:
        raise ValueError(f'Unrecognized texture key: {name}')
    width, height = map(int, m.groups)
    master, metadata = read_image(source / '4x' / name)
    if master.size != (width * 4, height * 4):
        raise ValueError(f'Wrong master dimensions: {name}: {master.size}')
    result = {'name': name, 'master': metadata, 'master_hidden_rgb_pixels': hidden_count(master), 'tiers': {}}
    for tier in (2, 3):
        old, oldmeta = read_image(source / f'{tier}x' / name)
        size = (width * tier, height * tier)
        if old.size != size:
            raise ValueError(f'Wrong lower dimensions: {name}: {old.size}')
        # Infer the existing threshold policy from both the master and lower
        # tier, then REQUIRE exact alpha agreement. This also handles masters
        # whose originally continuous alpha happened to saturate to 0/255.
        binary = binary_alpha(master) and binary_alpha(old)
        repaired = resize_channels(master, size, binary)
        if repaired.getchannel('A').tobytes != old.getchannel('A').tobytes:
            raise ValueError(f'Alpha-policy mismatch; source must be reviewed: {tier}x/{name}')
        changed = repaired.tobytes != old.tobytes
        entry = {'source': oldmeta, 'rgb_changed': changed, 'binary_alpha': binary,
                 'alpha_identical': True, 'old_hidden_rgb_pixels': hidden_count(old),
                 'new_hidden_rgb_pixels': hidden_count(repaired)}
        if changed:
            encoded = BytesIO
            repaired.save(encoded, format='PNG', compress_level=6)
            payload = encoded.getvalue
            entry.update(bytes=len(payload), sha256=sha(payload), storage='new-png')
            if destination:
                # Conservative reserve against concurrent builds. Individual
                # jobs are bounded; at most --workers writes race this check.
                if shutil.disk_usage(destination).free < len(payload) + 2 * 1024**3:
                    raise OSError('Less than 2 GiB reserve; refusing further output')
                with (destination / f'{tier}x' / name).open('xb') as stream:
                    stream.write(payload)
        else:
            entry.update(bytes=oldmeta['bytes'], sha256=oldmeta['sha256'], storage='source-hardlink')
            if destination:
                os.link(source / f'{tier}x' / name, destination / f'{tier}x' / name)
        result['tiers'][str(tier)] = entry
    if destination:
        os.link(source / '4x' / name, destination / '4x' / name)
    return result

def main:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('source', type=Path)
    p.add_argument('--output', type=Path, help='Fresh candidate directory; omit for audit only')
    p.add_argument('--report', required=True, type=Path)
    p.add_argument('--sample', type=int, default=0, help='Deterministic hash-ranked sample, audit only')
    p.add_argument('--workers', type=int, default=4)
    args = p.parse_args
    if args.workers < 1 or args.sample < 0:
        p.error('workers must be positive and sample nonnegative')
    source = args.source.resolve(strict=True)
    if args.report.resolve.is_relative_to(source):
        p.error('Reports must not be written into the source tree')
    if args.report.exists or args.report.with_suffix('.jsonl').exists:
        p.error('Report already exists; choose a fresh report path')
    names = sorted(x.name for x in (source / '4x').glob('*.png'))
    if not names:
        p.error('No PNG masters')
    for tier in (2, 3):
        if set(names) != {x.name for x in (source / f'{tier}x').glob('*.png')}:
            p.error(f'{tier}x filename set differs from 4x')
    if args.output and args.sample:
        p.error('Sampling is audit only')
    total = len(names)
    if args.sample:
        names = sorted(names, key=lambda s: sha(s.encode))[:args.sample]
    destination = args.output.absolute if args.output else None
    if destination:
        if destination.resolve.is_relative_to(source) or source.is_relative_to(destination.resolve):
            p.error('Output and source must be separate trees')
        destination.mkdir(parents=True, exist_ok=False)
        for tier in (2, 3, 4):
            (destination / f'{tier}x').mkdir
        (destination / 'IMMUTABLE-CANDIDATE.txt').write_text(
            '4x masters and pixel-identical lower tiers are hardlinks to the source.\n'
            'Do not edit ANY candidate image in place: replace files with new inodes.\n'
            f'Source: {source}\n', encoding='utf-8')
    args.report.parent.mkdir(parents=True, exist_ok=True)
    started = time.monotonic
    records = []
    with args.report.with_suffix('.jsonl').open('x') as log:
        with ProcessPoolExecutor(max_workers=args.workers) as executor:
            for record in executor.map(process, [(str(source), str(destination) if destination else None, n) for n in names], chunksize=1):
                records.append(record)
                log.write(json.dumps(record, sort_keys=True) + '\n')
                log.flush
                if len(records) % 100 == 0:
                    print(f'{source.name}: {len(records)}/{len(names)}', flush=True)
    tiers = {}
    for tier in ('2', '3'):
        entries = [r['tiers'][tier] for r in records]
        tiers[tier] = {'images': len(entries), 'rgb_changed': sum(e['rgb_changed'] for e in entries),
                       'hidden_rgb_restored_images': sum(e['new_hidden_rgb_pixels'] > e['old_hidden_rgb_pixels'] for e in entries),
                       'source_bytes': sum(e['source']['bytes'] for e in entries),
                       'destination_logical_bytes': sum(e['bytes'] for e in entries),
                       'new_storage_bytes': sum(e['bytes'] for e in entries if e['rgb_changed']),
                       'alpha_identical_images': sum(e['alpha_identical'] for e in entries)}
    summary = {'schema': 1, 'source': str(source), 'destination': str(destination) if destination else None,
               'method': 'independent RGB/L alpha LANCZOS, existing binary threshold 128, exact alpha gate',
               'source_images': total, 'audited_images': len(records), 'tiers': tiers,
               'masters_hidden_rgb_images': sum(r['master_hidden_rgb_pixels'] > 0 for r in records),
               'master_logical_bytes': sum(r['master']['bytes'] for r in records), 'master_new_storage_bytes': 0,
               'estimated_full_new_storage_bytes': round(sum(t['new_storage_bytes'] for t in tiers.values) * total / len(records)),
               'python': sys.version.split[0], 'pillow': pillow_version, 'elapsed_seconds': round(time.monotonic - started, 2)}
    args.report.write_text(json.dumps(summary, indent=2) + '\n')
    if destination:
        metadata = json.loads((source / 'manifest.json').read_text)
        metadata['repair'] = summary
        (destination / 'manifest.json').write_text(json.dumps(metadata, indent=2) + '\n')
        if (source / 'README.txt').exists:
            shutil.copyfile(source / 'README.txt', destination / 'UPSTREAM-README.txt')
    print(json.dumps(summary, indent=2), flush=True)

if __name__ == '__main__':
    main
```

**Listado — 4. gba_tile_split.py — Divisor de tiles NAGBMAP1 de GBA, horneador de LUT y relleno del RGB oculto por bloque 4×4** (Python 3 · 198 líneas)

```python
#!/usr/bin/env python3
"""GBA tier -> one texture per unique HD tile, the input form of texpack.py's gba profile for a rule 3.8 tile pack.

A GBA tier is master sheets addressed by a NAGBMAP1 map (renderer/base/native/sagas/agb_assets.cpp open_source). Encoded as
sheets, a sheet's mip levels blend neighbouring tiles, so a loader cannot give each tile its own chain (sheet mip-bleed rule).
This writes every distinct replacement tile as its own PNG and a map that points each entry at it:

  OUT/<N>x/tiles/<hh>/<hash16>.png   one (8*N)^2 RGBA tile, cropped from its sheet as agb_assets.cpp crops it, the entry's
                                     lut_id curve baked in (agb_assets.cpp apply_lut, before any reduction: gba #2374);
                                     deduplicated by the resulting pixels (never by the plain lookup hash)
  OUT/<N>x/map.nagbmap               NAGBMAP1, the same entries in the same order; image = the tile, x = y = 0, lut_id = 0
                                     (baked); flips unchanged (applied at sampling: plain = entry flips, context = display flips)
  OUT/<N>x/split.json                counts and hashes
  OUT/../manifest.json               the pack source's manifest (texpack.py build needs one): game id, the masters list hash,
                                     one row per tier split so far

Hidden RGB (offline codec fix-up): a texel with alpha 0 is never shown (GBA shader: alpha 0 = empty) and has zero
weight in every mip (gecore append_pack_mips weights RGB by alpha) and in the old run-time reduction (agb_compositor.cpp), but its
RGB still costs the block codec: Lanczos ringing divided by a tiny alpha leaves pure red / green / white under alpha 0, and BC7 /
ASTC must fit those beside the real colours. --hidden-rgb nearest (the default) gives every alpha-0 texel the RGB of the nearest
alpha > 0 texel in its own 4x4 block, else in the tile (all zero for a fully transparent tile). Visible texels and every alpha
value stay bit-identical; --hidden-rgb keep leaves the crop as it is.

Nothing is resampled; the sheets and the input map are only read. Usage:
  gba_tile_split.py --map TIER/map.nagbmap --images TIER_IMAGE_ROOT --out OUT/<N>x --game-id ID --title NAME --pack-name STEM --masters-tsv masters-4x.tsv [--jobs N]
"""
import argparse, hashlib, json, os, struct, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image

ENTRY = struct.Struct('<QQIHHBB6x')

def rep5(c): return (c << 3) | (c >> 2)

def build_lut256(xs, ys):
    """agb_assets.cpp build_lut256: piecewise-linear 8-bit curve through the knots, C integer rounding."""
    n, out = len(xs), []
    for v in range(256):
        if v <= xs[0]: out.append(ys[0]); continue
        if v >= xs[n - 1]: out.append(ys[n - 1]); continue
        k = 0
        while k + 1 < n and xs[k + 1] < v: k += 1
        dx, dy, t = xs[k + 1] - xs[k], ys[k + 1] - ys[k], v - xs[k]
        num = dy * t
        q = (num + dx // 2) // dx if num >= 0 else -((-num + dx // 2) // dx)
        out.append(max(0, min(255, ys[k] + q)))
    return bytes(out)

def lut_id5(dst5): return build_lut256([rep5(i) for i in range(32)], [rep5(d) for d in dst5])

def lut_alttp(src5, dst5): return build_lut256([rep5(s) for s in src5[:26]] + [255], [rep5(d) for d in dst5[:26]] + [255])

ID5 = list(range(32))
BRIGHTEN1 = list(range(1, 32)) + [31]
FS_TMC_DARK = [0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 27, 28, 30, 31]
FS_TMC_BRIGHT = [0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 30, 31, 31, 31]
ALTTP1 = [0, 3, 4, 5, 6, 7, 8, 9, 11, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 31, 31, 31, 31, 31]
ALTTP2 = [0, 0, 1, 2, 3, 4, 5, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 27, 28, 29, 29, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31]
LUT256 = [lut_id5(ID5), lut_id5(BRIGHTEN1), lut_id5(FS_TMC_DARK), lut_id5(FS_TMC_BRIGHT), lut_alttp(ALTTP1, ID5), lut_alttp(ALTTP1, ALTTP2)]
# agb_assets.cpp static_asserts (the same knots), so a drift from the runtime table stops here
assert LUT256[1][rep5(20)] == rep5(21) and LUT256[1][rep5(28)] == rep5(29) and LUT256[1][255] == 255
assert LUT256[2][rep5(2)] == 0 and LUT256[2][rep5(27)] == rep5(25) and LUT256[3][rep5(1)] == rep5(4)
assert LUT256[4][rep5(3)] == rep5(1) and LUT256[4][rep5(30)] == rep5(25) and LUT256[4][255] == 255
assert LUT256[5][rep5(3)] == 0 and LUT256[5][rep5(30)] == rep5(30) and LUT256[5][255] == 255

def apply_lut(rgba, lut_id):
    """agb_assets.cpp apply_lut: an id outside the table is identity; alpha-0 texels keep their RGB."""
    if not lut_id or lut_id >= len(LUT256): return rgba
    t = np.frombuffer(LUT256[lut_id], np.uint8)
    out = rgba.copy
    vis = out[..., 3] != 0
    out[..., :3][vis] = t[out[..., :3][vis]]
    return out

def read_map(path):
    data = Path(path).read_bytes
    magic, scale, np_, nc, ni = struct.unpack_from('<8s4I', data)
    if magic != b'NAGBMAP1': sys.exit(f'{path}: not NAGBMAP1')
    at, entries = 24, []
    for _ in range(np_ + nc):
        entries.append(list(ENTRY.unpack_from(data, at))); at += ENTRY.size
    paths = []
    for _ in range(ni):
        n, = struct.unpack_from('<I', data, at); at += 4
        paths.append(data[at:at + n].decode('utf-8')); at += n
    if at != len(data): sys.exit(f'{path}: {len(data) - at} trailing bytes')
    return scale, np_, nc, entries, paths, hashlib.sha256(data).hexdigest

def fill_hidden(tile):
    """alpha-0 texels take the RGB of the nearest alpha > 0 texel of their 4x4 block, else of the tile (squared distance, lowest
    index on a tie); a tile with no visible texel becomes all zero. Alpha and visible texels are untouched."""
    vis = tile[..., 3] != 0
    if vis.all: return tile
    out = tile.copy
    if not vis.any:
        out[...] = 0; return out
    side = tile.shape[0]
    yy, xx = np.mgrid[0:side, 0:side]
    vy, vx = yy[vis], xx[vis]
    hy, hx = yy[~vis], xx[~vis]
    d = (hy[:, None] - vy[None, :]) ** 2 + (hx[:, None] - vx[None, :]) ** 2
    same_block = ((hy[:, None] >> 2) == (vy[None, :] >> 2)) & ((hx[:, None] >> 2) == (vx[None, :] >> 2))
    d = np.where(same_block, d, d + (1 << 20))   # a visible texel of the same block always wins over one outside it
    pick = d.argmin(1)
    out[hy, hx, :3] = tile[vy[pick], vx[pick], :3]
    return out

def crop_sheet(job):
    """Every (x, y, lut) crop of one sheet -> [(entry indices, sha256, rgba bytes)]."""
    root, rel, side, scale, wants, hidden = job
    im = np.asarray(Image.open(Path(root) / rel).convert('RGBA'))
    out = []
    for (x, y, lut), idx in wants.items:
        px, py = x * scale, y * scale
        if py + side > im.shape[0] or px + side > im.shape[1]:
            raise SystemExit(f'{rel}: tile ({x},{y}) outside the {im.shape[1]}x{im.shape[0]} sheet')
        tile = apply_lut(im[py:py + side, px:px + side], lut)
        if not np.isin(tile[..., 3], (0, 255)).all:   # the renderer's compressed-alpha rule rests on this (agb_compositor_shader.h hd_load)
            raise SystemExit(f'{rel}: tile ({x},{y}) has alpha other than 0 / 255')
        if hidden == 'nearest': tile = fill_hidden(tile)
        tile = np.ascontiguousarray(tile)
        b = tile.tobytes
        out.append((idx, hashlib.sha256(b).hexdigest, b))
    return out

def main:
    ap = argparse.ArgumentParser
    ap.add_argument('--map', type=Path, required=True)
    ap.add_argument('--images', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True, help='the tier folder to write, <...>/<N>x (must not exist)')
    ap.add_argument('--game-id', required=True)
    ap.add_argument('--title', required=True, help='the brand-clean game name the launcher shows ("game" in the manifest)')
    ap.add_argument('--pack-name', required=True, help='the pack stem, e.g. SABA-Speedster-Advance-1')
    ap.add_argument('--masters-tsv', type=Path, required=True, help='the 4x masters record the tier was made from')
    ap.add_argument('--hidden-rgb', choices=('nearest', 'keep'), default='nearest', help='RGB under alpha 0 (see above)')
    ap.add_argument('--jobs', type=int, default=os.cpu_count or 4)
    a = ap.parse_args
    scale, np_, nc, entries, paths, map_sha = read_map(a.map)
    if a.out.name != f'{scale}x': sys.exit(f'--out must end in {scale}x (the map scale)')
    if a.out.exists: sys.exit(f'{a.out} exists; write a new folder')
    side = 8 * scale
    per_sheet = {}
    for i, (tile, ctx, image, x, y, flips, lut) in enumerate(entries):
        per_sheet.setdefault(image, {}).setdefault((x, y, lut), []).append(i)
    a.out.mkdir(parents=True)
    tiles, entry_tile, written = {}, [None] * len(entries), 0
    jobs = [(str(a.images), paths[img], side, scale, wants, a.hidden_rgb) for img, wants in sorted(per_sheet.items)]
    with ProcessPoolExecutor(a.jobs) as pool:
        for result in pool.map(crop_sheet, jobs, chunksize=8):
            for idx, h, b in result:
                if h not in tiles:
                    rel = f'tiles/{h[:2]}/{h[:16]}.png'
                    tiles[h] = (len(tiles), rel)
                    dst = a.out / rel
                    dst.parent.mkdir(parents=True, exist_ok=True)
                    Image.frombytes('RGBA', (side, side), b).save(dst, optimize=False)
                    written += 1
                for i in idx: entry_tile[i] = tiles[h][0]
    rels = [None] * len(tiles)
    for h, (n, rel) in tiles.items: rels[n] = rel
    if len(set(r[-20:] for r in rels)) != len(rels): sys.exit('tile name collision on 16 hex digits')
    with open(a.out / 'map.nagbmap', 'wb') as f:
        f.write(struct.pack('<8s4I', b'NAGBMAP1', scale, np_, nc, len(rels)))
        for (tile, ctx, image, x, y, flips, lut), t in zip(entries, entry_tile):
            f.write(ENTRY.pack(tile, ctx, t, 0, 0, flips, 0))
        for rel in rels:
            e = rel.encode; f.write(struct.pack('<I', len(e)) + e)
    lut_entries = sum(1 for e in entries if e[6])
    report = {'tool': 'gba_tile_split.py', 'scale': scale, 'side': side, 'plain': np_, 'contexts': nc, 'source_images': len(paths),
              'source_map_sha256': map_sha, 'unique_tiles': len(rels), 'entries_with_lut': lut_entries, 'hidden_rgb': a.hidden_rgb,
              'map_sha256': hashlib.sha256((a.out / 'map.nagbmap').read_bytes).hexdigest,
              'tile_bytes_rgba8': len(rels) * side * side * 4}
    (a.out / 'split.json').write_text(json.dumps(report, indent=2) + '\n')
    mf = a.out.parent / 'manifest.json'
    man = json.loads(mf.read_text) if mf.exists else {'game': a.title, 'game_id': a.game_id, 'pack': a.pack_name, 'form': 'gba-tiles-v1 (gba_tile_split.py): one texture per unique tile',
                                                          'masters_tsv_sha256': hashlib.sha256(a.masters_tsv.read_bytes).hexdigest, 'tiers': {}}
    if man['game_id'] != a.game_id or man['masters_tsv_sha256'] != hashlib.sha256(a.masters_tsv.read_bytes).hexdigest:
        sys.exit(f'{mf}: another game or masters record')
    man['tiers'][f'{scale}x'] = report
    mf.write_text(json.dumps(man, indent=2) + '\n')
    print(json.dumps(report))

if __name__ == '__main__':
    main
```

**Listado — 5. ps2_fixup.py — Límite del MSB del alfa del GS de PS2 fuera de línea y exacto bit a bit, restauración del RGB con A=0 y cadenas de mips** (Python 3 · 83 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""PS2 HD fix-up, done offline: a bit-exact port of the run-time steps of the shared PS2 renderer, so the pack builder can bake them.

Source of truth (read-only, <NIMBUS_ROOT>): renderer/base/graphics/gscore/src/gs_hw.cpp
  hd_fix          :2045-2085  (struct HdJob :2016; the job is set up in select_texture :1872-1874)
  hd_build_mips   :2027-2042
Every integer step below follows those lines; tests/test_ps2_fixup.py checks this port against a C++ build of the SAME function bodies
(tests/hd_fix_ref.cpp, the lines copied verbatim) on random inputs.

Inputs are numpy arrays:
  px    (h, w, 4) uint8   the pack image (straight RGBA, GS alpha scale: 0x80 = opaque), level 0, logical size = key size x tier
  orig  (oh, ow, 4) uint8 the original texture's texels as the renderer decodes them (decode_upload_tex): offline, the extraction's PNG of
                          the key's disc palette (rows in stored order = GS order: GS row-order contract)
Settings (what select_texture gives the job, by game flag):
  msb       0 off, 1 MSB clamp, 2 the original's alpha    (kGs21KeyColours games: 2; others: NIMBUS_PS2_HD_ALPHA_MSB, default 1)
  own_alpha bool   (kGs21KeyColours && GSCORE_BT3_HD_RGB default on: True for SLUS21678 and SLES55605)
  a0        bool   alpha-0 RGB restore (NIMBUS_PS2_HD_A0_RGB default on, but off for a kGs21KeyColours game: job->a0 = hd_a0 && !(kc && bt3_hd_rgb))
"""
import numpy as np

def hd_fix(px, orig, msb, own_alpha, a0):
    """returns (fixed px copy, info dict): info = msb (after the 2 -> 1 decision), changed, a0px, max_alpha, min_alpha"""
    px = np.array(px, dtype=np.uint8, copy=True)
    h, w = px.shape[:2]
    info = {'msb_in': msb, 'msb': msb, 'changed': 0, 'a0px': 0, 'orig_alo': None, 'orig_ahi': None, 'hd_alo': None, 'hd_ahi': None}
    if orig is not None and orig.size:
        oh, ow = orig.shape[:2]
        oa = orig[..., 3].astype(np.int64)
        if msb == 2 and own_alpha:   # :2051-2056
            olo, ohi = int(oa.min), int(oa.max); ha = px[..., 3]; hlo, hhi = int(ha.min), int(ha.max)
            info.update(orig_alo=olo, orig_ahi=ohi, hd_alo=hlo, hd_ahi=hhi)
            if abs(ohi - hhi) <= 8 and abs(olo - hlo) <= 8: msb = 1
        info['msb'] = msb
        x = np.arange(w, dtype=np.int64); y = np.arange(h, dtype=np.int64)
        ox = np.minimum(ow - 1, ((x * 2 + 1) * ow) // (w * 2))                     # :2058 (uint64 division of non-negatives)
        fx = ((x * 2 + 1) * ow * 128) // w - 128                                    # int64; the numerator is positive, so C++ '/' = floor
        x0 = np.maximum(0, fx >> 8); x1 = np.minimum(ow - 1, x0 + (fx >= 0)); wx = np.where(fx < 0, 0, fx & 255)
        oy = np.minimum(oh - 1, ((y * 2 + 1) * oh) // (h * 2))                     # :2060
        fy = ((y * 2 + 1) * oh * 128) // h - 128
        y0 = np.maximum(0, fy >> 8); y1 = np.minimum(oh - 1, np.maximum(0, fy >> 8) + (fy >= 0)); wy = np.where(fy < 0, 0, fy & 255)
        ov = orig[oy[:, None], ox[None, :]]                                         # (h, w, 4): the nearest original texel (centre)
        ova = ov[..., 3].astype(np.int64)
        if a0:   # :2066-2074
            m = ova == 0
            if m.any:
                c00 = orig[y0[:, None], x0[None, :]].astype(np.int64); c10 = orig[y0[:, None], x1[None, :]].astype(np.int64)
                c01 = orig[y1[:, None], x0[None, :]].astype(np.int64); c11 = orig[y1[:, None], x1[None, :]].astype(np.int64)
                WX = wx[None, :, None]; WY = wy[:, None, None]
                top = c00[..., :3] * (256 - WX) + c10[..., :3] * WX; bot = c01[..., :3] * (256 - WX) + c11[..., :3] * WX
                rgb = ((top * (256 - WY) + bot * WY + 32768) >> 16).astype(np.uint8)
                px[..., :3][m] = rgb[m]; info['a0px'] = int(m.sum)
        if msb:   # :2075-2079
            a = px[..., 3].astype(np.int64)
            if msb == 2: na = ova
            else:
                om = ova >= 0x80
                na = np.where(om & (a < 0x80), 0x80, np.where(~om & (a >= 0x80), 0x7F, a))
            info['changed'] = int((na != a).sum); px[..., 3] = na.astype(np.uint8)
    info['max_alpha'] = int(px[..., 3].max); info['min_alpha'] = int(px[..., 3].min)   # :2083
    return px, info

def hd_build_mips(px, msb):
    """levels 1.. of gs_hw.cpp hd_build_mips (:2027-2042): RGB = alpha-weighted mean of the 2x2 (plain mean where all four alpha are 0);
    alpha = the top-left texel's when msb != 0 (the MSB / slot-number rule), else the plain mean. Returns a list of (h, w, 4) uint8."""
    out = []; src = px.astype(np.int64); h, w = src.shape[:2]
    while w > 1 or h > 1:
        nw, nh = max(1, w // 2), max(1, h // 2)
        xs = np.arange(nw); ys = np.arange(nh)
        X0 = np.minimum(2 * xs, w - 1); X1 = np.minimum(2 * xs + 1, w - 1); Y0 = np.minimum(2 * ys, h - 1); Y1 = np.minimum(2 * ys + 1, h - 1)
        q = [src[Y0[:, None], X0[None, :]], src[Y0[:, None], X1[None, :]], src[Y1[:, None], X0[None, :]], src[Y1[:, None], X1[None, :]]]
        a = [t[..., 3] for t in q]; asum = a[0] + a[1] + a[2] + a[3]
        d = np.zeros((nh, nw, 4), dtype=np.int64)
        for ch in range(3):
            c = sum(q[k][..., ch] * a[k] for k in range(4)); cu = sum(q[k][..., ch] for k in range(4))
            d[..., ch] = np.where(asum > 0, (c + asum // 2) // np.maximum(asum, 1), (cu + 2) // 4)
        d[..., 3] = q[0][..., 3] if msb else (asum + 2) // 4
        d = d.astype(np.uint8); out.append(d); src = d.astype(np.int64); w, h = nw, nh
    return out

def append_pack_mips(px):
    """levels 1.. of the PSP rule (PSP mip-chain reference append_pack_mips): RGB alpha-weighted, alpha the plain mean; for comparison only"""
    return hd_build_mips(px, 0)
```

**Listado — 6. texpack.py (contrato central) — Validador de DDS DX10, compuerta del 2% RMS, reescritor de archivos auxiliares y planificador de variantes de PS2** (Python 3 · 186 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""tools/texpack: the shared Nimbus pack builder (full preload, compressed packs.

generalised by a PROFILE (profiles/<name>.json):
  psp      PSP reference behaviour unchanged: same policy, codec arguments, DDS bytes, journal rows, summary and manifest (tests/test_texpack.py
           runs both on the same inputs and compares). PSP packs (Gundam vs. Gundam NEXT PLUS and the other PSP games).
  ps2-un5  Naruto Shippuden: Ultimate Ninja 5 (SLES55605): the run-time steps of the PS2 renderer's HD path are BAKED here
           (ps2_fixup.py = gs_hw.cpp hd_fix; the codec's PS2 profile = hd_build_mips), palette variants become their own files, the PS2
           header words 60 / 64 / 68 are written, a pack-root ps2-bake.tsv records each bake, the report labels resident sizes "calculated".
Commands:
  build   SOURCES... --output DIR --report DIR --format bc7|astc4 --codec CODEC [--profile NAME] [--jobs N] [--resume] [--tier N]
          (--tier N: only tier N of the sources: a master zip that holds 2x / 3x / 4x gives three one-tier packs, each naming that master)
          [ps2: --orig DIR --keys keys.tsv --images images.tsv [--extra-palettes FILE.jsonl --indices DIR] [--release-name NAME]]
  merge   PACK... --output DIR --report DIR          one multi-tier pack from finished one-tier packs of the same profile and format
          (byte copies, every DDS re-validated; summary = the tiers' summaries)
Contract, journal, strict resume and the quality rule: README.md. Never executes pack data.
"""
import argparse, concurrent.futures, hashlib, io, json, math, os, re, shutil, struct, subprocess, sys, tempfile, threading, time, zipfile
from pathlib import Path, PurePosixPath
HERE = Path(__file__).resolve.parent
sys.path.insert(0, str(HERE))

# PER-TEXTURE QUALITY RULE, unchanged from the GvG builder: the quality check is PER TEXTURE, about 2% RMS against
# the master, colour and alpha each; a texture that fails ships its ORIGINAL pixels in a marked full-mip DDS; one texture never withholds the
# pack. Never tighten this, add a per-pixel or endpoint rule, or make a failure fatal without explicit review.
RMS_MAX = 0.02
PSNR_MIN = -20 * math.log10(RMS_MAX)   # 33.98 dB

def load_profile(name):
    p = Path(name) if name.endswith('.json') else HERE / 'profiles' / (name + '.json')
    prof = json.loads(p.read_text); prof['_file'] = str(p); prof['_sha256'] = hashlib.sha256(p.read_bytes).hexdigest; return prof

def psnr(sse, count): return None if not sse else 10 * math.log10(65025 * count / sse)
def within_rms(sse, pixels, rms_max=RMS_MAX):
    floor = -20 * math.log10(rms_max)   # a profile may carry the owner's own bound ("rms_max"); RMS_MAX otherwise
    rgb = psnr(sum(sse[:3]), pixels * 3); alpha = psnr(sse[3], pixels) if len(sse) > 3 else None
    return (rgb is None or rgb >= floor) and (alpha is None or alpha >= floor)
def digest(path):
    with Path(path).open('rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest

def validate(path, fmt, ps2=False):
    """the finished-DDS contract (DX10 DDS validator, plus the PS2 words when ps2); returns the resident payload bytes"""
    b = Path(path).read_bytes
    if len(b) < 148: raise ValueError('truncated DDS')
    u = lambda off: struct.unpack_from('<I', b, off)[0]
    w, h, lw, lh = u(16), u(12), u(44), u(48)
    original = u(128) == 28
    levels = max(w, h).bit_length
    size = sum(max(1, w >> m) * max(1, h >> m) * 4 if original else ((max(1, w >> m) + 3) // 4) * ((max(1, h >> m) + 3) // 4) * 16 for m in range(levels))
    physical = (w == lw and h == lh) if original else (w == (lw + 3) & ~3 and h == (lh + 3) & ~3)
    metadata = (u(40) == 3 and u(56) == 1) if original else (u(40) == 2 and u(56) == 0 and u(128) == {'bc7': 98, 'astc4': 134}[fmt])
    if (original and (not u(8) & 8 or u(20) != w * 4)): raise ValueError('original-pixel DDS pitch is invalid')
    if (u(0) != 0x20534444 or u(4) != 124 or u(76) != 32 or not u(80) & 4 or u(84) != 0x30315844 or u(136) != 0 or u(112) != 0 or u(24) > 1 or not u(8) & 0x20000
            or w > 16384 or h > 16384 or u(36) != 0x5053504e or not metadata or u(28) != levels or not lw or not lh or not physical
            or u(32) > 255 or u(52) > 255 or u(132) != 3 or u(140) != 1 or len(b) != 148 + size):
        raise ValueError('invalid finished DDS contract: ' + str(path))
    if ps2:
        if not u(68) & 1 or u(60) > u(52) or not (u(64) & 0xffff) or not (u(64) >> 16): raise ValueError('invalid PS2 words 60/64/68: ' + str(path))
    elif u(60) or u(64) or u(68): raise ValueError('PSP DDS carries PS2 words: ' + str(path))
    return size

# ------------------------------------------------------------------------------------------------ sources
TIER_PNG = re.compile(r'(?:^|/)([1-9][0-9]*x/(?:[^/]+/)*tex1_[^/]+\.png)$', re.IGNORECASE)
ANY_TIER_PNG = re.compile(r'(?:^|/)([1-9][0-9]*x/(?:[^/]+/)*[^/]+\.png)$', re.IGNORECASE)   # profiles with "path_keys" (GBA sheets: <set>/<hash>.png)
def scan_sources(sources, ap, pattern=None):
    pattern = pattern or TIER_PNG
    entries = {}; source_manifest = []; pack_manifests = []
    for src in sources:
        source_manifest.append({'path': str(src), 'sha256': digest(src) if src.is_file else None})
        if src.is_file:
            with zipfile.ZipFile(src) as archive:
                names = [i.filename for i in archive.infolist if not i.is_dir]
                for n in names:
                    if PurePosixPath(n).name == 'manifest.json': pack_manifests.append(json.loads(archive.read(n)))
        else:
            if any(p.is_symlink for p in src.rglob('*')): ap.error('source symlinks unsupported')
            names = [p.relative_to(src).as_posix for p in src.rglob('*') if p.is_file]
            for n in names:
                if PurePosixPath(n).name == 'manifest.json': pack_manifests.append(json.loads((src / n).read_text))
        for name in names:
            if '..' in PurePosixPath(name).parts or '\\' in name: ap.error('unsafe source name')
            match = pattern.search(name)
            if not match: continue
            rel = match[1]
            if rel in entries: ap.error('duplicate texture path: ' + rel)
            entries[rel] = (src, name)
    return entries, source_manifest, pack_manifests

def read_sidecar(sources, rel):
    """a non-texture file of the sources by its tier-relative name (profile "sidecars", e.g. 2x/map.nagbmap); None when no source has it"""
    for src in sources:
        if src.is_file:
            with zipfile.ZipFile(src) as archive:
                hit = [n for n in archive.namelist if n == rel or n.endswith('/' + rel)]
                if len(hit) > 1: raise ValueError('several ' + rel + ' in ' + str(src))
                if hit: return archive.read(hit[0])
        else:
            hit = [p for p in src.rglob(PurePosixPath(rel).name) if p.is_file and p.as_posix.endswith('/' + rel)]
            if len(hit) > 1: raise ValueError('several ' + rel + ' in ' + str(src))
            if hit: return hit[0].read_bytes
    return None

def nagbmap_dds(data):
    """a GBA tile map (NAGBMAP1: magic8, scale, plain, context, images u32; 32-byte entries; images x (u32 length, path): agb_assets.cpp open_source)
    with every image path's .png turned into .dds: the same entries naming the finished DDS sheets"""
    if data[:8] != b'NAGBMAP1': raise ValueError('not a NAGBMAP1 map')
    scale, n_plain, n_context, n_images = struct.unpack_from('<4I', data, 8); pos = 24 + 32 * (n_plain + n_context); out = [data[:pos]]
    for _ in range(n_images):
        n, = struct.unpack_from('<I', data, pos); path = data[pos + 4:pos + 4 + n]; pos += 4 + n
        if len(path) != n or not path.lower.endswith(b'.png'): raise ValueError('map image path is not a .png: ' + repr(path[:80]))
        path = path[:-4] + b'.dds'; out.append(struct.pack('<I', len(path)) + path)
    if pos != len(data): raise ValueError('map has bytes after its image table')
    return b''.join(out)
SIDECAR_REWRITE = {'nagbmap-dds': nagbmap_dds}

_zips = threading.local
def read_source(entries, rel):
    src, name = entries[rel]
    if src.is_file:   # one open archive per worker thread: a master zip of 100,000 members (the GBA sheets) is not re-indexed for every texture
        if not hasattr(_zips, 'open'): _zips.open = {}
        if src not in _zips.open: _zips.open[src] = zipfile.ZipFile(src)
        return _zips.open[src].read(name)
    return (src / name).read_bytes

# ------------------------------------------------------------------------------------------------ PS2 bake inputs
def read_tsv(path):
    lines = Path(path).read_text.splitlines; hdr = lines[0].split('\t')
    return [dict(zip(hdr, l.split('\t'))) for l in lines[1:] if l]

def ps2_plan(a, prof, entries, ap):
    """per output: (output rel, source rel, orig spec, variant clut or '', bake clut). orig spec = ('png', name) or ('pal', index-plane, palette)"""
    keys = {r['key']: r for r in read_tsv(a.keys)}
    variants = {}
    import csv
    csv.field_size_limit(10 ** 9)
    with open(a.images, newline='') as f:
        rd = csv.reader(f, delimiter='\t'); hdr = next(rd); ix = {k: i for i, k in enumerate(hdr)}
        for row in rd:
            k, png, full = row[ix['key']], row[ix['png']], row[ix['key_full']]
            if not k or not png or k not in keys: continue
            fc = full.split('_')[3] if full.count('_') == 4 else ''
            variants.setdefault(k, {}).setdefault(png, set).add(fc)
    extra = {}
    if a.extra_palettes:
        for line in Path(a.extra_palettes).read_text.splitlines:
            if not line.strip: continue
            e = json.loads(line); k = e['key']; fc = e['full_clut'].lower; pal = bytes.fromhex(e['palette'])
            if k not in keys: ap.error('extra palette for a key the pack does not have: ' + k)
            need = {'19': 1024, '20': 64}.get(k.rsplit('_', 1)[1])
            if need is None or len(pal) != need or not re.fullmatch(r'[0-9a-f]{16}', fc): ap.error('extra palette: a T8 key takes 256, a T4 key 16 RGBA entries, full_clut 16 hex: ' + k)
            import xxh64
            if xxh64.hexdigest(pal) != fc: ap.error(f'extra palette: full_clut {fc} is not the xxh64 of the palette given ({xxh64.hexdigest(pal)}): {k}')
            import xxh64 as _x; cc = bytearray(pal); cc[3::4] = bytes(len(pal) // 4)
            if _x.hexdigest(bytes(cc)) != k.split('_')[3]: ap.error(f'extra palette: its colours-only hash is not the key\'s CLUT part (rule B): {k}')
            extra.setdefault(k, {})[fc] = pal
    plan = []
    for rel in sorted(entries):
        tier_dir = PurePosixPath(rel).parts[0]; key = PurePosixPath(rel).stem
        if key not in keys: ap.error('a source texture has no keys.tsv row: ' + rel)
        owner = keys[key]['png']; vs = variants.get(key, {})
        owner_cluts = sorted(vs.get(owner, {''}))
        if len(owner_cluts) != 1: ap.error(f'{key}: the owner PNG has {len(owner_cluts)} full CLUT hashes')
        bake = owner_cluts[0]
        out = PurePosixPath(rel).with_suffix('.dds').as_posix
        plan.append((out, rel, ('png', owner), '', bake))
        seen = {bake}
        for png in sorted(vs):
            if png == owner: continue
            for fc in sorted(vs[png]):
                if fc in seen: continue
                seen.add(fc); plan.append((PurePosixPath(rel).parent.joinpath(f'{key}@{fc}.dds').as_posix, rel, ('png', png), fc, fc))
        for fc in sorted(extra.get(key, {})):
            if fc in seen: continue
            if not a.indices: ap.error('extra palettes need --indices (the index planes of the textures)')
            seen.add(fc); plan.append((PurePosixPath(rel).parent.joinpath(f'{key}@{fc}.dds').as_posix, rel, ('pal', key, extra[key][fc].hex), fc, fc))
    return plan

def orig_rgba(a, spec, np, Image):
    if spec[0] == 'png':
        return np.asarray(Image.open(a.orig / spec[1]).convert('RGBA'), dtype=np.uint8)
    # the key's index plane (DIR/<key>.idx.png: 8-bit grey, one CLUT index per texel, written by tools/texpack/un5_index_planes.py) + the palette
    idx = np.asarray(Image.open(Path(a.indices) / (spec[1] + '.idx.png')), dtype=np.uint8)
    pal = np.frombuffer(bytes.fromhex(spec[2]), dtype=np.uint8).reshape(-1, 4)
    if int(idx.max) >= len(pal): raise ValueError('index plane names an entry the palette lacks: ' + spec[1])
    return pal[idx]
```

**Listado — 7. Contratos de perfil por consola (gc / gba / gba-tiles / psp / ps2)** (JSON · 54 líneas)

```json
{
  "gc": {
    "name": "gc",
    "console": "gc",
    "policy": "gc-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 12,
    "alpha_snap": 252,
    "unaligned_original": true,
    "keys_version_optional": true
  },
  "gba": {
    "name": "gba",
    "console": "gba",
    "policy": "gba-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 12,
    "path_keys": true,
    "unaligned_original": true,
    "keys_version_optional": true,
    "sidecars": {
      "map.nagbmap": "nagbmap-dds"
    }
  },
  "gba-tiles": {
    "name": "gba-tiles",
    "console": "gba",
    "policy": "gba-tiles-fullmip-original-exceptions-v1-rms3",
    "rms_max": 0.03,
    "max_jobs": 12,
    "path_keys": true,
    "unaligned_original": true,
    "keys_version_optional": true,
    "sidecars": {
      "map.nagbmap": "nagbmap-dds"
    }
  },
  "psp": {
    "name": "psp",
    "console": "psp",
    "policy": "psp-fullmip-original-exceptions-v3-rms2",
    "max_jobs": 12
  },
  "ps2-un5": {
    "name": "ps2-un5",
    "console": "ps2",
    "policy": "ps2-fullmip-original-exceptions-v1-rms2",
    "max_jobs": 6,
    "fixup": {
      "msb": 2,
      "own_alpha": true,
      "a0": false
    },
    "msb_refine": true
  }
}
```

**Listado — 8. texpack_seal.py — Sellador de paquetes determinista y reproducible (texpack-seal-v2)** (Python 3 · 101 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Seal a finished pack so its zip is REPRODUCIBLE (Nimbus build contract: the same inputs give the same zip sha256 on any machine, any day).

  texpack_seal.py PACK_DIR REPORT_DIR [--journal JOURNAL.jsonl]

1. Every DDS in PACK_DIR is checked against the build journal (REPORT_DIR/textures.jsonl, or --journal): the same file set, every file's
   sha256 equal to its row's output_sha256. Nothing is re-encoded.
2. manifest.json is rewritten without anything that depends on the run rather than on the inputs: build_summary.elapsed_seconds, the
   source archives' local paths (their names and sha256 stay), the "generated" date and "host" copied from the source PNG pack's manifest
   (top level and in source_pack_metadata), a merged pack's merged_from (local folders, the parts' unsealed manifest hashes). The removed values go to REPORT_DIR/seal.json (the run record),
   never into the pack. The manifest gets "sealed": "texpack-seal-v2". Key order is kept (the launcher reads "game" and "keys_version"
   from the first 16 KB), JSON indent 2, a final newline: the same input manifest always gives the same bytes.
3. ps2-bake.tsv (PS2) is written from the journal, one row per DDS sorted by file, no run-dependent field. v2 (2026-11-16): pack_alpha_lo /
   pack_alpha_hi are the BAKED texels' range (what the PS2 preload uses for a draw's alpha bounds); source_alpha_* the upscale before the
   fix-up (the builder's own table had put that range under pack_alpha_*: wrong for the 41 fixed-up textures per tier, 5 of them variants
   whose maximum is 255).
texpack.py (the builder) is not changed by this, so a sealed pack stays resumable by its journal (extra palettes); seal again after a resume.
texpack_dist.py refuses to zip an unsealed pack.
"""
import hashlib, json, sys
from pathlib import Path, PurePosixPath

SEAL = 'texpack-seal-v2'
RUN_KEYS_TOP = ('generated', 'host')

def sha(p):
    with open(p, 'rb') as f: return hashlib.file_digest(f, 'sha256').hexdigest

# ps2-bake.tsv, the contract the PS2 preload reads (renderer/base/native/sagas/ps2_pack_preload.hpp: columns file, pack_alpha_lo, pack_alpha_hi
# by name): pack_alpha_lo / pack_alpha_hi = the alpha range of the BAKED texels (the image the codec was given: after the fix-up, before
# compression, level 0; under the MSB mip rule no mip holds another alpha). source_alpha_lo / _hi = the upscaled PNG before the fix-up.
BAKE_COLS = ['file', 'key', 'tier', 'variant_clut', 'bake_clut', 'owner_bake_class', 'msb_in', 'msb_out', 'alpha_changed_texels', 'a0_texels',
             'orig_alpha_lo', 'orig_alpha_hi', 'pack_alpha_lo', 'pack_alpha_hi', 'source_alpha_lo', 'source_alpha_hi', 'decoded_alpha_lo',
             'decoded_alpha_hi', 'storage', 'msb_flips', 'alpha_class', 'msb_flips_uncovered', 'output_sha256']
def bake_table(jrows, dds):
    out = ['\t'.join(BAKE_COLS)]
    for d in dds:
        r = jrows[d]; b = r['bake']
        cls = '-' if b['variant_clut'] else ('msb1-any-palette-keeping-msb' if b['msb_out'] == 1 else 'msb2-exact-for-bake-palette-only' if b['msb_out'] == 2 else 'msb0')
        out.append('\t'.join(str(x) for x in [d, b['key'], r['tier'], b['variant_clut'] or '-', b['bake_clut'] or '-', cls, b['msb_in'], b['msb_out'], b['alpha_changed_texels'],
                                               b['a0_texels'], b['orig_alpha_lo'], b['orig_alpha_hi'], b['baked_alpha_lo'], b['baked_alpha_hi'], b['pack_alpha_lo'], b['pack_alpha_hi'],
                                               r.get('decoded_alpha_min'), r['decoded_alpha_max'], r['storage_format'], r.get('msb_flips'), r.get('alpha_class'), r.get('msb_flips_uncovered'), r['output_sha256']]))
    return '\n'.join(out) + '\n'

def main:
    a = sys.argv[1:]; jpath = None
    if '--journal' in a: i = a.index('--journal'); jpath = Path(a[i + 1]); del a[i:i + 2]
    derivs = []
    while '--derived' in a: i = a.index('--derived'); derivs.append(json.loads(Path(a[i + 1]).read_text)); del a[i:i + 2]   # derive_tiers.py records (2.2 masters rule)
    pack, rep = Path(a[0]), Path(a[1]); jpath = jpath or rep / 'textures.jsonl'
    rows = {}
    for l in jpath.read_text.splitlines:
        if l.strip: r = json.loads(l); rows[r['output']] = r['output_sha256']
    dds = sorted(p.relative_to(pack).as_posix for p in pack.rglob('*.dds'))
    if set(dds) != set(rows): sys.exit(f'DDS set differs from the journal: {len(set(dds) - set(rows))} not in the journal, {len(set(rows) - set(dds))} missing')
    bad = [d for d in dds if sha(pack / d) != rows[d]]
    if bad: sys.exit(f'{len(bad)} DDS differ from their journal rows, e.g. {bad[:3]}')
    bake = pack / 'ps2-bake.tsv'
    if bake.is_file:   # v2: the table is written here from the journal (the builder's own table named the PRE-fix-up range pack_alpha_*)
        jrows = {}
        for l in jpath.read_text.splitlines:
            if l.strip: r = json.loads(l); jrows[r['output']] = r
        if any('bake' not in jrows[d] for d in dds): sys.exit('a DDS has no bake record in the journal: not a PS2 pack')
        bake.write_text(bake_table(jrows, dds))
    mp = pack / 'manifest.json'; m = json.loads(mp.read_text); removed = {}
    for k in RUN_KEYS_TOP:
        if k in m: removed[k] = m.pop(k)
    s = m.get('build_summary') or {}
    if 'elapsed_seconds' in s: removed['build_summary.elapsed_seconds'] = s.pop('elapsed_seconds')
    if 'merged_from' in s: removed['build_summary.merged_from'] = s.pop('merged_from')   # local folders and the parts' unsealed manifest hashes: run record only
    if derivs:   # pack provenance rule: a pack names ONLY its original 4x master; tiers derived from it name the master and carry the derivation record
        mast = {d['master']['sha256']: d['master']['file'] for d in derivs}
        if len(mast) != 1: sys.exit('the derivation records name more than one master')
        msha, mname = next(iter(mast.items)); src = m.get('source_archives') or []
        for x in src:
            if not isinstance(x, dict) or (x.get('sha256') not in (None, msha)): sys.exit(f'source {x} is neither the master nor a derived folder')
        removed['source_archives'] = src; m['source_archives'] = [{'name': mname, 'sha256': msha}]
        m['derivation'] = [{k: v for k, v in d.items if k != 'outputs_list'} for d in derivs]
    elif isinstance(m.get('source_archives'), list) and any('path' in x for x in m['source_archives'] if isinstance(x, dict)):
        removed['source_archives'] = m['source_archives']
        m['source_archives'] = [{'name': x.get('name') or PurePosixPath(str(x.get('path', ''))).name, 'sha256': x.get('sha256')} for x in m['source_archives']]   # a merged pack: a part sealed before the merge already carries its name
    for i, x in enumerate(m.get('source_pack_metadata') or []):
        for k in RUN_KEYS_TOP:
            if isinstance(x, dict) and k in x: removed[f'source_pack_metadata[{i}].{k}'] = x.pop(k)
    s2 = m.get('build_summary') if isinstance(m.get('build_summary'), dict) else {}
    if not (m.get('resident_basis') or s2.get('resident_basis') or s2.get('resident_label')):   # PSP profile (PSP manifest): state the basis (pack verification contract)
        m['resident_basis'] = 'calculated'; added = True
    else: added = False
    m['sealed'] = SEAL
    text = json.dumps(m, indent=2) + '\n'
    if '"game"' not in text[:16384] or ('"keys_version"' not in text[:16384] and 'pack_profile' not in m): sys.exit('the sealed manifest lacks "game" / "keys_version" in its first 16 KB')
    before = sha(mp); mp.write_text(text)
    rec = {'seal': SEAL, 'pack': str(pack), 'added_resident_basis': added, 'manifest_sha256_before': before, 'manifest_sha256_after': sha(mp), 'dds_checked': len(dds), 'removed': removed}
    prev = json.loads((rep / 'seal.json').read_text) if (rep / 'seal.json').is_file else None
    if prev and prev.get('removed') and not removed: rec['removed'] = prev['removed']; rec['note'] = 'already sealed; first seal record kept'
    (rep / 'seal.json').write_text(json.dumps(rec, indent=2) + '\n')
    print(f'sealed {pack}: {len(dds)} DDS equal to the journal; manifest {before[:12]} -> {rec["manifest_sha256_after"][:12]}; removed {sorted(removed)}')

if __name__ == '__main__':
    main
```

**Listado — 9. texpack_dist.py — Empaquetador reproducible de ZIP almacenado con fecha 1980-01-01 y relectura exacta byte a byte** (Python 3 · 54 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""One release zip of a finished pack, in the shape the launcher's pack link reads (launcher/trilogy_mode.inc pack_scan / probe_pack:
a folder with tier folders and manifest.json; the manifest's first "keys_version" and "game" within its first 16 KB).

  texpack_dist.py OUT.zip PACK_DIR ARC_ROOT [--add FILE=ARCNAME ...] [--check-platform linux|windows|android --packrule PATH]
REPRODUCIBLE: the pack must be sealed (texpack_seal.py: no run-dependent field in the files); members sorted by name, all STORED, fixed
time 1980-01-01, mode 0644, create_system 3: the same files give the same zip sha256 on any machine on any day. Written to OUT.zip.part
and renamed. Then the zip is read back: every member's CRC, every DDS byte-equal to the pack folder, and (with --check-platform) the 3.8
gate's pack part run on the zip itself. Prints the zip's size and sha256.
"""
import hashlib, json, os, sys, zipfile
from pathlib import Path

def main:
    a = sys.argv[1:]; adds = []; plat = None; packrule = None
    while '--add' in a: i = a.index('--add'); adds.append(a[i + 1].split('=', 1)); del a[i:i + 2]
    if '--check-platform' in a: i = a.index('--check-platform'); plat = a[i + 1]; del a[i:i + 2]
    if '--packrule' in a: i = a.index('--packrule'); packrule = a[i + 1]; del a[i:i + 2]
    out, pack, root = Path(a[0]), Path(a[1]), a[2]
    if out.exists: sys.exit(f'{out} exists: choose a new name')
    files = sorted(p for p in pack.rglob('*') if p.is_file)
    head = (pack / 'manifest.json').read_bytes[:16384]
    if b'"game"' not in head or (b'"keys_version"' not in head and 'pack_profile' not in json.loads((pack / 'manifest.json').read_text)): sys.exit('manifest.json lacks "game" / "keys_version" in its first 16 KB (the launcher reads only those)')
    if json.loads((pack / 'manifest.json').read_text).get('sealed') != 'texpack-seal-v2': sys.exit('the pack is not sealed: run texpack_seal.py PACK REPORT first (reproducible zips)')
    # REPRODUCIBLE (Nimbus build contract:: members sorted by name, every member STORED (no compressor version can change a byte), fixed time
    # 1980-01-01 00:00:00, fixed mode 0644 regular file, create_system 3, no extra fields: the same files give the same zip on any machine.
    members = sorted([(root + '/' + p.relative_to(pack).as_posix, p) for p in files] + [(root + '/' + arc, Path(src)) for src, arc in adds])
    if len({m[0] for m in members}) != len(members): sys.exit('duplicate member names')
    with zipfile.ZipFile(str(out) + '.part', 'w', allowZip64=True) as z:
        for arc, p in members:
            zi = zipfile.ZipInfo(arc, date_time=(1980, 1, 1, 0, 0, 0)); zi.compress_type = zipfile.ZIP_STORED; zi.create_system = 3; zi.external_attr = 0o100644 << 16
            z.writestr(zi, p.read_bytes)
    os.replace(str(out) + '.part', out)
    with zipfile.ZipFile(out) as z:
        bad = z.testzip
        if bad: sys.exit('CRC error in ' + bad)
        names = set(z.namelist); n = 0
        for p in files:
            arc = root + '/' + p.relative_to(pack).as_posix
            if arc not in names: sys.exit('missing member ' + arc)
            if p.suffix.lower == '.dds':
                if z.read(arc) != p.read_bytes: sys.exit('member differs ' + arc)
                n += 1
    if plat:
        sys.path.insert(0, str(Path(packrule).parent)); import pack_check
        r = pack_check.check_pack(out, plat); print(('ok   ' if r['ok'] else 'FAIL ') + 'pack_check pack part on the zip: ' + '; '.join(r['why']) if r['why'] else 'ok')
    h = hashlib.sha256
    with open(out, 'rb') as f:
        for blk in iter(lambda: f.read(1 << 20), b''): h.update(blk)
    print(f'{out.name}\t{out.stat.st_size}\t{h.hexdigest}\t{len(files) + len(adds)} members, {n} DDS byte-equal to the pack folder, testzip ok')

if __name__ == '__main__':
    main
```

---

<!-- Capítulo 7: Sonido y cinemáticas -->

*Capítulo 7 · Sonido y cinemáticas*

# Sonido y cinemáticas

Un port que se ve bien pero suena mal sigue pareciendo roto. Este capítulo explica cómo nuestros ports reproducen con exactitud el hardware de audio de cada consola, con aritmética entera sobre tiempo virtual, para que el sonido sea idéntico en un PC y en un teléfono. Muestra por qué el audio forma parte del determinismo y de cada estado guardado, cómo una herramienta, y no un nombre de archivo, elige el decodificador correcto, y cómo las cinemáticas siguen siendo las del propio juego mientras una capa compartida pone en su lugar fotogramas HD.

GameCube · mezclador DSP · GBA · PWM + PSG · PSP · SAS + códecs · PS2 · SPU2 + IOP · Paquetes de cinemáticas HD · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## El sonido forma parte del estado del juego

Los juegos esperan a su sonido. Un secuenciador avanza con el reloj de audio, una escena intermedia espera a una línea de voz, un bucle de streaming decide qué cargar a continuación según cuánto ha avanzado la reproducción. Así que el audio no es algo que puedas reproducir "más o menos bien": si el modelo se desvía, el juego se desvía, y dos dispositivos en una partida en línea discrepan. Todos los modelos de audio de este capítulo siguen cuatro reglas:

**Aritmética entera.** El procesador de sonido de PS2, las voces de PSP, el mezclador de GameCube y el decodificador del flujo del disco usan solo aritmética entera, con los desplazamientos escritos de forma explícita para que el modo en que un compilador trate los números negativos no pueda cambiar ninguna muestra. Los decodificadores de audio comprimido de PSP usan coma flotante, pero en un orden fijo, con la contracción desactivada y las tablas guardadas como patrones de bits, así que son idénticos bit a bit en todas partes.

**Tiempo virtual.** Nada lee el reloj del host. El procesador de E/S de PS2 avanza solo desde el planificador de la CPU principal, a una muestra cada 6,144 ciclos de la CPU principal (48 kHz). La salida de PSP despierta en tiempos virtuales exactos a 44.1 kHz. El sonido de GBA avanza con marcas de tiempo en ciclos que le da el host.

**En cada estado guardado.** Cada voz, envolvente, búfer circular y registro de decodificador se guarda y se restaura. Un estado inicial toma una instantánea de todo ello, así que **cualquier cambio en un modelo de sonido obliga a rehacer todos los estados iniciales**.

**Ruidoso, nunca silencioso.** Un microcódigo no admitido, un componente de audio que falta o un formato desconocido detienen la ejecución con un mensaje. Un respaldo silencioso ocultó una vez un componente que faltaba, hasta que una comparación de digest con otra plataforma lo dejó al descubierto.

*Figura 1 — Exacto hasta el último paso: solo el remuestreador del dispositivo queda fuera del juego determinista.*

> Etiquetas del diagrama: DEL CÓDIGO HUÉSPED AL ALTAVOZ · EXACTO HASTA EL ÚLTIMO PASO · 01 · CÓDIGO HUÉSPED · Secuenciador, streaming y · mezclador del juego, elevados · 02 · MODELO DE HARDWARE · Enteros, tiempo virtual, · guardado en cada estado · 03 · ANILLO DEL HOST · Unos 40 ms en cola, · un hash de cada muestra · 04 · DISPOSITIVO · Remuestreado a la tasa del · dispositivo; único paso inexacto · Todo hasta el anillo del host es idéntico bit a bit en x86-64 y arm64, y el hash del anillo lo demuestra.

*Sección 02 · GameCube*

## GameCube: el DSP, modelado de forma nativa

En GameCube, los mezcladores, el streaming y el secuenciador de música del propio juego son código huésped recompilado. Lo que el host aporta de forma nativa es el DSP con el que habla el juego: el buzón, el microcódigo que sube el juego, el mezclador de voces que ese microcódigo habría ejecutado, la temporización DMA de la memoria de muestras y el decodificador del audio que se lee en streaming directamente del disco.

**Identifica el microcódigo y luego sírvelo.** El juego sube microcódigo DSP a través del buzón. El host calcula su hash y lo busca en un catálogo de 30 huellas conocidas repartidas en cinco familias. Solo está implementada la familia que usan nuestros juegos; cualquier otra detiene la ejecución. Budokai y Sagas suben un microcódigo de 7,872 bytes, Budokai 2 otro de 7,936 bytes, y el mismo mezclador sirve a ambos.

**El mezclador.** 160 muestras por lista de comandos (5 ms a 32 kHz), 9 buses, decodificación ADPCM con un predictor de 11 bits limitado a ±32,767, un remuestreador polifásico de 4 tomas y un compresor, con una ruta vectorial para ganar velocidad. El mensaje de lista terminada vuelve tras un número fijo de ciclos, como lo haría el del DSP real.

**Audio en streaming desde el disco.** Una trama de disco de 32 bytes se convierte en 28 muestras estéreo mediante cuatro filtros ADPCM y un desplazamiento explícito con redondeo hacia abajo (mostrado en la Sección 11). El host lee el disco a través de una caché de 32 KiB.

**Por qué el hilo de trabajo está desactivado.** Se probó a mezclar en un segundo hilo. Su plazo estaba en ciclos del huésped, y el salto de inactividad hace avanzar el tiempo del huésped en bloque, así que el hilo de la CPU esperó 41,622 veces (3.2 s) y perdió un 9.3% de velocidad. Sigue desactivado por defecto.

*Sección 03 · Game Boy Advance*

## Game Boy Advance: PWM, FIFO y PSG

El sonido de GBA es totalmente nativo: dos FIFO de sonido directo de 32 bytes que la DMA alimenta cuando les quedan pocos datos, desbordamientos de temporizador que llegan del host y marcan la salida de las muestras, y los cuatro canales de tono clásicos (dos de onda cuadrada, uno de onda y uno de ruido) que avanzan por eventos en lugar de muestra a muestra. El período de PWM da 32,768 Hz por defecto. Todo el estado es un blob versionado de 537 bytes dentro de la instantánea de la máquina, y al cargarlo se comprueba cada campo. Un host que entrega un tiempo anterior al último recibe un error, no una suposición.

*Sección 04 · PSP*

## PSP: voces, códecs y un componente aparte

**Salida y voces.** Ocho canales de salida más una segunda salida, con un reloj de 44.1 kHz, un anillo de 16,384 tramas y conversión exacta entre nanosegundos y tramas. El procesador de voces ejecuta 32 voces del formato ADPCM de la consola con remuestreo lineal y una fracción de 12 bits. Una salida bloqueante despierta en un tiempo virtual exacto (mostrado en la Sección 11).

**Los formatos comprimidos.** Los juegos guardan la música y las voces en los formatos de audio comprimido propios de la consola: uno más antiguo y sencillo, y otro más reciente. El formato sencillo tiene un decodificador de sala limpia en el árbol. El más reciente lo decodifica nuestro propio código de síntesis con un componente compilado aparte, que se compila para cada plataforma en la máquina de compilación y nunca se sube al control de versiones.

**Decide una herramienta, no un nombre de archivo.** Si un juego necesita el componente lo decide una herramienta de necesidad a partir de dos tipos de pruebas: el código del juego llama al decodificador *y* el disco contiene datos en ese formato, buscados también dentro de contenedores. Un juego que necesita el componente y no lo tiene se detiene de forma ruidosa; el silencio solo se permite con un interruptor de desarrollo.

**Medido.** Tag Team: 8,318 de 8,318 flujos se decodifican con 0 errores, a 1 LSB como máximo de la referencia, a unas 710× el tiempo real en x86 y 284× en el RP5. Another Road: 1,439 de 1,439 flujos en el formato más reciente, con PCM idéntico byte a byte en x86 y arm64.

*Sección 05 · PlayStation 2*

## PlayStation 2: SPU2 y el procesador de E/S

En PS2, los controladores de sonido se ejecutan en el procesador de E/S como módulos cargados desde el disco. Esos módulos se elevan igual que el ejecutable principal, se vuelven a enlazar a partir del propio disco del jugador y se comprueban por hash cuando el juego los carga. Debajo de ellos hay un modelo nativo del procesador de sonido, solo con enteros: dos núcleos de 24 voces, 2 MB de memoria de muestras, envolventes ADSR, ADPCM, una tabla de interpolación gaussiana de 512 entradas y reverberación con un filtro de media tasa de 39 tomas. Un bloque de estadísticas cuenta todo lo que el modelo no cubre, así que una carencia se ve en lugar de quedar en silencio.

| Medido | Resultado |
|---|---|
| Multiplataforma | El mismo hash de audio en los 55 puntos de comprobación en x86, Windows y arm64 |
| Tabla de interpolación | 512 de 512 entradas coinciden con la tabla publicada |
| Coste | Toda la ruta de audio queda por debajo del 0.5% de un fotograma de combate |
| Una corrección del latch | Un hash de 42,000 fotogramas de Infinite World que la corrección del latch de bucle no cambió |

*Sección 06 · Salida*

## Del modelo al altavoz

Cada consola entrega sus muestras al sumidero de audio del renderizador compartido: un flujo por canal, remuestreado a la tasa del dispositivo, que descarta bloques si alguna vez hay más de 150 ms en cola. Los hosts de PS2 y PSP marcan el ritmo de sus propios anillos delante de él: unos 40 ms en cola, con un tope de 120 ms, y silencio precargado una vez después de quedarse sin datos. El anillo de PS2 se vacía cada 4 ms en su propio hilo y calcula el hash de cada muestra que emite; así se demuestra la identidad entre arquitecturas.

> **Android en segundo plano**
>
> Cuando la app pasa a segundo plano, los flujos de audio se cierran, no se pausan: un flujo en pausa mantenía despierta la ruta de audio del dispositivo. Al volver hay un fundido de entrada de 10 ms.

*Sección 07 · Video de movimiento completo*

## Cinemáticas: el juego las reproduce, nosotros cambiamos los fotogramas

Nunca sustituimos el reproductor de cinemáticas de un juego. El juego recompilado sigue leyendo, decodificando y temporizando su propia cinemática, y reproduce su propio sonido. El host solo informa de **qué cinemática y qué fotograma** hay en pantalla, y el renderizador cambia esa imagen completa por el fotograma HD correspondiente de un paquete de cinemáticas. Si el fotograma HD va más de dos fotogramas por detrás, se muestra el original, así que un dispositivo lento nunca detiene el juego.

| Consola | En el disco | Cómo sabe el host el fotograma |
|---|---|---|
| [GameCube] | Un formato de video con licencia, decodificado por el propio código nativo del juego | Al arrancar, recorre la tabla de archivos en busca de rangos de cinemáticas; encuentra la estructura del reproductor en la RAM por su ancho, su alto y su número de fotogramas, y lee su número de fotograma en cada campo |
| [PSP] | H.264 en el contenedor de cinemáticas de la consola, decodificado por nuestra capa de sistema con un decodificador de código abierto | Un fotograma muestra la imagen P exactamente cuando toma su textura del búfer en el que se decodificó P; no se cuenta ni se adivina nada |
| [PS2] | Flujos MPEG-2, decodificados por el propio código del juego en la unidad de procesamiento de imagen modelada | Fotograma = la k-ésima imagen completa convertida desde que empezó la cinemática, mostrada cuando la subida de gráficos lee su búfer |
| [GBA] | Sin video | Un recorrido de toda la ROM lo demuestra |

Para que los estados guardados sigan siendo exactos mientras se reproduce una cinemática, la capa de PSP vuelve a introducir, después de una carga, los bytes desde el último fotograma clave. En PS2, los informes de cinemática se ponen en cola junto con la imagen a la que pertenecen, así que cada informe se aplica exactamente a esa imagen.

*Sección 08 · Cinemáticas HD*

## Paquetes de cinemáticas HD

**Cómo se crea un paquete.** Extrae cada cinemática a fotogramas PNG y audio sin pérdidas. Reescala 4× con un único modelo en una sola pasada y luego codifica dos veces: AV1 para PC y HEVC para Android. El número de fotogramas debe ser igual al del disco, y el PSNR RGB debe llegar a 36 dB en los fotogramas primero, central y último. Las escenas intermedias más pequeñas pueden centrarse antes en un fotograma negro de tamaño completo.

**Cómo se vincula un paquete.** Un manifiesto nombra el juego y cada cinemática con sus fotogramas, su tamaño y su tasa. El lanzador tiene una ranura de cinemáticas por juego y acepta un paquete solo por el id de juego del manifiesto, nunca por el nombre de archivo. El equipo de escritorio toma el paquete AV1, Android el paquete HEVC, y cada uno rechaza el del otro.

**La regla.** Todo juego con cinemáticas tiene cinemáticas HD, decodificadas por hardware en Android, y las cinemáticas de un juego nunca van por debajo del tiempo real en ningún dispositivo compatible. AV1 por software costaba 79 ms (RP5) y 152 ms (RG Slide) de CPU por fotograma; HEVC por hardware, 5.6 y 33.7 ms. Por eso Android usa HEVC.

**Calibración en Android.** Al cargar el paquete, el reproductor decodifica un fotograma de dos maneras y usa la ruta más rápida solo si ambos resultados son iguales byte a byte. El decodificador de una consola portátil escribía un formato en mosaico que el reproductor leía como lineal, lo que daba una imagen verde parpadeante, hasta que la calibración lo detectó.

| Juego | Cinemáticas | Fotogramas |
|---|---|---|
| [GC] Sagas | 52 | 57,999 (paquete a 2560×1920, AV1 1.30 GB) |
| [PS2] Yu Yu Hakusho Forever | 77 | 83,436 |
| [PS2] Infinite World | 38 | 56,845 |
| [PS2] Ultimate Ninja 5 | 11 | 25,654 |
| [PSP] Ridge Racer 2 | 14 | 39,185 (cuatro intros de distintos idiomas comparten un archivo: idénticas píxel a píxel en 1,710 fotogramas) |

*Sección 09 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Cinco horas de prueba y error** *(PSP · Bleach)* Se pasaron cinco horas intentando adivinar la decodificación de estéreo conjunto sin haber leído las referencias. Los cinco bits que siguen a la ganancia lateral son un recuento de componentes tonales, no relleno. Lee primero el formato.

- **2. Un códec decidido por un recuento de archivos** *(PSP · Bleach)* Los flujos se leyeron como si fueran del formato más reciente; la herramienta de necesidad decía que eran del sencillo. Pregunta a la herramienta.

- **3. Un respaldo silencioso** *(PSP · Ridge Racer 2)* La música y las voces no sonaban en los paquetes de prueba de Linux y Windows; solo una discrepancia de digest con Android lo reveló. Ahora la falta de un componente detiene la ejecución de forma ruidosa.

- **4. Cinemáticas escondidas dentro de un contenedor** *(PSP · Gundam)* La herramienta de necesidad solo miraba los archivos de cinemática del nivel superior, así que el juego se publicó sin el componente de audio y se detenía en cada cinemática en los equipos de escritorio. Ahora busca también dentro de los contenedores.

- **5. Un estado inicial hecho antes de una corrección de sonido** *(PS2 · Super DBZ)* La corrección del bucle ya estaba integrada, pero Quick Play seguía repitiendo palabras hasta que se rehízo el estado inicial. Rehaz todos los estados después de cualquier cambio de sonido.

- **6. Sonidos de un solo disparo que se repetían sin fin** *(PS2 · SPU2)* El latch de bucle se borraba en el key-on diferido en lugar de en la escritura del registro.

- **7. Ningún efecto de sonido llegaba a empezar** *(PSP · voces)* "Reproducción terminada" por sí sola hacía que todas las voces parecieran ocupadas; una marca de fin de un solo disparo debe terminar la voz aunque el bucle esté activado.

- **8. Los datos reales usan filtros que la especificación no usa** *(PSP · Ridge Racer 2)* Unos bytes de cabecera escritos en el anillo de voces parecían filtros ADPCM por encima de 4 y detuvieron una carrera a los 7m44s. Ahora se decodifican como filtro 0 y se cuentan.

- **9. Una cinemática que terminó demasiado pronto, dos veces** *(GC y PS2)* Los reproductores leen por adelantado, así que una cinemática termina 20 campos después de que su número de fotograma deje de avanzar, no cuando se detienen las lecturas del disco. En PS2, la llamada de fin cortaba el último fotograma hasta que los informes se pusieron en cola con sus imágenes.

- **10. Cinemáticas HD que nunca aparecían** *(PSP · Ridge Racer 2)* El punto de entrada de PSP nunca se exportó, y a cada nombre de cinemática se le añadía la extensión equivocada. Los nombres que ya llevan extensión ahora se usan tal cual.

*Sección 10 · Trae tu propio juego*

## Lo que puedes copiar ya mismo

**Salida en tiempo virtual.** Una salida de audio bloqueante que despierta en un tiempo virtual exacto en lugar de usar el reloj del host: determinista por construcción.

**Envolventes enteras.** La envolvente de un procesador de sonido como tablas de enteros y una máquina de estados: idéntica en cualquier CPU.

**Cambia fotogramas, no reproductores.** Deja que el juego reproduzca su propia cinemática e informe del fotograma; cambia solo la imagen. La temporización y el sonido del juego nunca cambian.

**Paquetes comprobados por manifiesto.** Acepta un paquete por el id de juego que lleva dentro, nunca por su nombre de archivo, y rechaza el códec equivocado para la plataforma.

*Sección 11 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Cada listado es un archivo completo de Nimbus, o un extracto marcado con sus números de línea. Se acortaron los comentarios que nombraban a revisores internos o un producto; no se cambió ninguna línea de código. Las rutas son relativas al árbol de código fuente.

**Listado — 1. runtime/nimbus-psp-hle/src/audio_hle/audio_out.c — Salida determinista en tiempo virtual** (C · 142 líneas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// sceAudio: 8 normal channels (sceAudioChReserve / sceAudioOutputBlocking) and the Output2 channel (index 8).
// Model (deterministic, virtual time): every channel owns a queue of 44.1 kHz stereo frames. A blocking output copies the block into
// the queue at call time (so the guest buffer is free at once, as with the HLE-1 rule), applies the volume, and returns when at most
// `lead_blocks` blocks of this size are still queued. Queues are consumed one frame per output frame (nimbus_psp_audio_advance), so in
// steady state one call takes sample_count/44100 s of virtual time; the first `lead_blocks` calls return at once.
#include "audio_internal.h"

static int valid_count(uint32_t n) { return n >= 64 && n <= AUD_MAX_BLOCK && (n % 64u) == 0; }

static int enqueue_block(NimbusPspCtx* c, NimbusPspAudio* a, AudChan* ch, uint32_t vl, uint32_t vr, uint32_t buf, const char* who, int nonblock) {
  uint32_t n = ch->sample_count;
  uint32_t bytes = n * (ch->mono ? 2u : 4u);
  const uint8_t* src = NULL;
  if (buf) {
    src = aud_ptr(c, buf, bytes);
    if (!src) return aud_stop(c, a, 0, who, "sample buffer 0x%08x (%u bytes) is not guest memory", buf, bytes);
  }
  if (nonblock && ch->qlen + n > AUD_QCAP) { AUD_RET(c, 0); return NIMBUS_PSP_RUN; }   /* non-blocking output into a full queue: the block is dropped (UNVERIFIED) */
  if (ch->qlen + n > AUD_QCAP) return aud_stop(c, a, 1, who, "output queue overflow (%u queued + %u): more than 3 blocks in flight", ch->qlen, n);
  nimbus_psp_audio_advance(a, a->cfg.host.now_ns(a->cfg.host.user));
  for (uint32_t i = 0; i < n; i++) {
    int32_t l = 0, r = 0;                                   /* buf == NULL: a silent block (the game does this) */
    if (src) {
      if (ch->mono) { int16_t s = (int16_t)(uint16_t)(src[i * 2] | src[i * 2 + 1] << 8); l = r = s; }
      else {
        l = (int16_t)(uint16_t)(src[i * 4] | src[i * 4 + 1] << 8);
        r = (int16_t)(uint16_t)(src[i * 4 + 2] | src[i * 4 + 3] << 8);
      }
    }
    int64_t pl = ((int64_t)l * vl) / 0x8000, pr = ((int64_t)r * vr) / 0x8000;   /* C division: truncates toward zero, symmetric */
    uint32_t w = (ch->qhead + ch->qlen + i) % AUD_QCAP;
    ch->q[w * 2] = aud_clamp16(pl); ch->q[w * 2 + 1] = aud_clamp16(pr);
  }
  ch->qlen += n;
  uint64_t lead = (uint64_t)a->cfg.lead_blocks * n;
  uint64_t need = ch->qlen > lead ? ch->qlen - lead : 0;
  AUD_RET(c, 0);
  if (!need || nonblock) return NIMBUS_PSP_RUN;
  uint64_t wake = nimbus_psp_audio_frames_to_ns(a->out.frames_out + need);
  return a->cfg.host.sleep_until(a->cfg.host.user, c, wake);
}

/* sceAudioOutput2Reserve(sampleCount) */
int aud_sceAudioOutput2Reserve(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  uint32_t n = AUD_A0(c);
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioOutput2Reserve", "sampleCount %u > %u not supported", n, AUD_MAX_BLOCK);
  if (ch->reserved) { AUD_RET(c, AUD_E_CH_BUSY); return NIMBUS_PSP_RUN; }
  ch->reserved = 1; ch->mono = 0; ch->sample_count = n; ch->qhead = ch->qlen = 0; ch->vol_l = ch->vol_r = 0x8000;
  AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
int aud_sceAudioOutput2Release(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  memset(ch, 0, offsetof(AudChan, q)); ch->vol_l = ch->vol_r = 0x8000; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioOutput2OutputBlocking(vol, buf): vol 0..0x8000 (0x8000 = unity) */
int aud_sceAudioOutput2OutputBlocking(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudChan* ch = &a->out.ch[AUD_CH_OUT2];
  uint32_t vol = AUD_A0(c);
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vol > 0x8000u) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vol, vol, AUD_A1(c), "sceAudioOutput2OutputBlocking", 0);
}

/* sceAudioChReserve(channel, sampleCount, format): channel -1 = first free; format 0 stereo, 0x10 mono. Returns the channel. */
int aud_sceAudioChReserve(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); AudOut* o = &a->out;
  int32_t chn = (int32_t)AUD_A0(c); uint32_t n = AUD_A1(c), fmt = AUD_A2(c);
  if (chn < -1 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (fmt != 0 && fmt != 0x10) { AUD_RET(c, AUD_E_INVALID_FORMAT); return NIMBUS_PSP_RUN; }
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioChReserve", "sampleCount %u > %u not supported", n, AUD_MAX_BLOCK);
  if (chn == -1) { for (int i = 0; i < 8; i++) if (!o->ch[i].reserved) { chn = i; break; } if (chn < 0) { AUD_RET(c, AUD_E_NO_CHANNELS); return NIMBUS_PSP_RUN; } }
  else if (o->ch[chn].reserved) { AUD_RET(c, AUD_E_CH_BUSY); return NIMBUS_PSP_RUN; }
  AudChan* ch = &o->ch[chn];
  memset(ch, 0, offsetof(AudChan, q));
  ch->reserved = 1; ch->mono = fmt == 0x10; ch->sample_count = n; ch->vol_l = ch->vol_r = 0x8000;
  AUD_RET(c, chn); return NIMBUS_PSP_RUN;
}
int aud_sceAudioChRelease(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  memset(ch, 0, offsetof(AudChan, q)); ch->vol_l = ch->vol_r = 0x8000; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioOutputBlocking(channel, vol, buf): vol 0..0xFFFF, 0x8000 = unity (both sides) */
int aud_sceAudioOutputBlocking(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t vol = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vol > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vol, vol, AUD_A2(c), "sceAudioOutputBlocking", 0);
}
/* sceAudioChangeChannelVolume(channel, volL, volR) */
int aud_sceAudioChangeChannelVolume(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (AUD_A1(c) > 0xFFFFu || AUD_A2(c) > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  ch->vol_l = AUD_A1(c); ch->vol_r = AUD_A2(c); AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
/* sceAudioGetChannelRestLength(channel): frames still queued */
int aud_sceAudioGetChannelRestLength(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  nimbus_psp_audio_advance(a, a->cfg.host.now_ns(a->cfg.host.user));
  AUD_RET(c, a->out.ch[chn].qlen); return NIMBUS_PSP_RUN;
}
int aud_sceAudioSetChannelDataLen(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t n = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (!a->out.ch[chn].reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (!n || (n % 64u)) { AUD_RET(c, AUD_E_NOT_ALIGNED); return NIMBUS_PSP_RUN; }
  if (!valid_count(n)) return aud_stop(c, a, 1, "sceAudioSetChannelDataLen", "sampleCount %u outside 64..%u not supported", n, AUD_MAX_BLOCK);
  a->out.ch[chn].sample_count = n; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}
int aud_sceAudioChangeChannelConfig(NimbusPspCtx* c) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t fmt = AUD_A1(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  if (!a->out.ch[chn].reserved) { AUD_RET(c, AUD_E_NOT_RESERVED); return NIMBUS_PSP_RUN; }
  if (fmt != 0 && fmt != 0x10) { AUD_RET(c, AUD_E_INVALID_FORMAT); return NIMBUS_PSP_RUN; }
  a->out.ch[chn].mono = fmt == 0x10; AUD_RET(c, 0); return NIMBUS_PSP_RUN;
}

/* sceAudioOutputPannedBlocking(channel, leftVol, rightVol, buf) / sceAudioOutputPanned (same arguments, does not wait): each side
 * 0..0xFFFF, 0x8000 = unity; a mono channel feeds both sides from the one sample. Pan is two independent gains (no extra pan law). */
static int panned(NimbusPspCtx* c, const char* who, int nonblock) {
  NimbusPspAudio* a = aud_of(c); int32_t chn = (int32_t)AUD_A0(c); uint32_t vl = AUD_A1(c), vr = AUD_A2(c);
  if (chn < 0 || chn >= 8) { AUD_RET(c, AUD_E_INVALID_CH); return NIMBUS_PSP_RUN; }
  AudChan* ch = &a->out.ch[chn];
  if (!ch->reserved) { AUD_RET(c, AUD_E_CH_NOT_INIT); return NIMBUS_PSP_RUN; }
  if (vl > 0xFFFFu || vr > 0xFFFFu) { AUD_RET(c, AUD_E_INVALID_VOLUME); return NIMBUS_PSP_RUN; }
  return enqueue_block(c, a, ch, vl, vr, AUD_A3(c), who, nonblock);
}
int aud_sceAudioOutputPannedBlocking(NimbusPspCtx* c) { return panned(c, "sceAudioOutputPannedBlocking", 0); }
int aud_sceAudioOutputPanned(NimbusPspCtx* c) { return panned(c, "sceAudioOutputPanned", 1); }
```

**Listado — 2. runtime/nimbus-ps2-hle/src/ps2_spu2.c lines 330–453 — Envolventes enteras** (C · 124 líneas)

```c
/* ------------------------------------------------------------- envelope */
/* psx-spx "SPU Envelope": one engine for ADSR and volume sweeps.
 *   shift = rate>>2; step = (inc ? 7-(rate&3) : -8+(rate&3)) << max(0,11-shift)
 *   cycles = 1 << max(0,shift-11)
 *   exponential increase and level > 0x6000: cycles *= 4
 *   exponential decrease: step = (step*level) >> 15
 *   every `cycles` ticks: level += step, saturate 0..0x7FFF                                       */
/* envelope engine tables, generated from the formula below: step magnitude (<< max(0,11-shift))
 * and cycle count (1 << max(0,shift-11)) per 7-bit rate */
static const int32_t g_env_inc[128] = {
    14336, 12288, 10240, 8192, 7168, 6144, 5120, 4096,
    3584, 3072, 2560, 2048, 1792, 1536, 1280, 1024,
    896, 768, 640, 512, 448, 384, 320, 256,
    224, 192, 160, 128, 112, 96, 80, 64,
    56, 48, 40, 32, 28, 24, 20, 16,
    14, 12, 10, 8, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
    7, 6, 5, 4, 7, 6, 5, 4,
};
static const int32_t g_env_dec[128] = {
    -16384, -14336, -12288, -10240, -8192, -7168, -6144, -5120,
    -4096, -3584, -3072, -2560, -2048, -1792, -1536, -1280,
    -1024, -896, -768, -640, -512, -448, -384, -320,
    -256, -224, -192, -160, -128, -112, -96, -80,
    -64, -56, -48, -40, -32, -28, -24, -20,
    -16, -14, -12, -10, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
    -8, -7, -6, -5, -8, -7, -6, -5,
};
static const uint32_t g_env_cyc[128] = {
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 4, 4, 4, 4,
    8, 8, 8, 8, 16, 16, 16, 16,
    32, 32, 32, 32, 64, 64, 64, 64,
    128, 128, 128, 128, 256, 256, 256, 256,
    512, 512, 512, 512, 1024, 1024, 1024, 1024,
    2048, 2048, 2048, 2048, 4096, 4096, 4096, 4096,
    8192, 8192, 8192, 8192, 16384, 16384, 16384, 16384,
    32768, 32768, 32768, 32768, 65536, 65536, 65536, 65536,
    131072, 131072, 131072, 131072, 262144, 262144, 262144, 262144,
    524288, 524288, 524288, 524288, 1048576, 1048576, 1048576, 1048576,
};
static inline int32_t env_advance(int32_t level, uint32_t* cnt, uint32_t rate, int dec, int ex)
{
    uint32_t cyc = g_env_cyc[rate];
    int32_t step = dec ? g_env_dec[rate] : g_env_inc[rate];
    if (ex) {
        if (!dec) {
            if (level > 0x6000) cyc <<= 2;
        } else {
            step = asr(step * level, 15);
        }
    }
    if (++*cnt < cyc) return level;
    *cnt = 0;
    level += step;
    if (level < 0) level = 0;
    if (level > 0x7FFF) level = 0x7FFF;
    return level;
}

static void sweep_write(Ps2Spu2* s, Sweep* w, uint16_t v)
{
    w->reg = v;
    if (!(v & 0x8000u)) {
        int32_t cur = s16((uint32_t)v << 1);  /* fixed volume: 15-bit signed value * 2 */
        int32_t lv = cur < 0 ? -cur : cur;
        w->cur = (int16_t)cur;
        w->level = lv > 0x7FFF ? 0x7FFF : lv;
    } else {
        w->cnt = 0;
        if (v & 0x1000u) s->st.sweep_phase_neg++;
    }
}
static inline void sweep_tick(Sweep* w)
{
    uint32_t r = w->reg;
    if (!(r & 0x8000u)) return;
    w->level = env_advance(w->level, &w->cnt, r & 0x7Fu, (int)((r >> 13) & 1u), (int)((r >> 14) & 1u));
    w->cur = (int16_t)((r & 0x1000u) ? -w->level : w->level);
}

static inline void adsr_tick(Voice* vo)
{
    switch (vo->phase) {
    case PH_ATTACK:
        vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr1 >> 8) & 0x7Fu, 0, (int)(vo->adsr1 >> 15));
        if (vo->env >= 0x7FFF) { vo->phase = PH_DECAY; vo->envcnt = 0; }
        break;
    case PH_DECAY:
        vo->env = env_advance(vo->env, &vo->envcnt, ((vo->adsr1 >> 4) & 0xFu) << 2, 1, 1);
        if (vo->env <= (int32_t)(((vo->adsr1 & 0xFu) + 1u) << 11)) { vo->phase = PH_SUSTAIN; vo->envcnt = 0; }
        break;
    case PH_SUSTAIN:
        vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr2 >> 6) & 0x7Fu,
                              (int)((vo->adsr2 >> 14) & 1u), (int)(vo->adsr2 >> 15));
        break;
    default: /* release */
        if (vo->env > 0)
            vo->env = env_advance(vo->env, &vo->envcnt, (vo->adsr2 & 0x1Fu) << 2, 1, (int)((vo->adsr2 >> 5) & 1u));
        break;
    }
}
```

**Listado — 3. runtime/nimbus-gcdev/nimbus_gcdev.c lines 1–94 — Decodificador ADPCM del flujo del disco** (C · 94 líneas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
#include "nimbus_gcdev.h"

#include <string.h>

/* --- small numeric helpers ------------------------------------------- */

/* Divide by 2^bits rounding toward negative infinity, for either sign.
   Written out so the result does not depend on how a compiler shifts
   negative values. */
static inline __attribute__((always_inline)) int64_t gcdev_shift_down(int64_t value, unsigned bits)
{
    if (value >= 0 || bits == 0u)
        return value >> bits;
    return -(((-value - 1) >> bits) + 1);
}

static inline __attribute__((always_inline)) int32_t gcdev_limit_sample(int64_t value)
{
    if (value > 32767)
        return 32767;
    if (value < -32768)
        return -32768;
    return (int32_t)value;
}

static inline __attribute__((always_inline)) int32_t gcdev_limit_prediction(int64_t value)
{
    if (value > 2097151)
        return 2097151;
    if (value < -2097152)
        return -2097152;
    return (int32_t)value;
}

/* One step of the card serial generator. Inputs and outputs stay in
   unsigned 64-bit arithmetic. */
static uint64_t gcdev_card_step(uint64_t state)
{
    return (state * UINT64_C(0x41C64E6D) + UINT64_C(0x3039)) >> 16;
}

/* --- DTK stream decoding --------------------------------------------- */

static inline __attribute__((always_inline)) int32_t gcdev_prediction(unsigned filter, int32_t newest, int32_t older)
{
    int64_t wide;

    switch (filter) {
    case 1u:
        wide = (int64_t)newest * 60;
        break;
    case 2u:
        wide = (int64_t)newest * 115 - (int64_t)older * 52;
        break;
    case 3u:
        wide = (int64_t)newest * 98 - (int64_t)older * 55;
        break;
    default:
        wide = 0;
        break;
    }
    return gcdev_limit_prediction(gcdev_shift_down(wide + 32, 6u));
}

static inline __attribute__((always_inline)) int16_t gcdev_one_sample(unsigned filter, unsigned shift, unsigned nibble,
                                int32_t *newest, int32_t *older)
{
    int32_t forecast = gcdev_prediction(filter, *newest, *older);
    int32_t placed = (nibble < 8u) ? (int32_t)(nibble << 12)
                                   : (int32_t)(nibble << 12) - 65536;
    int32_t stepped = (int32_t)gcdev_shift_down(placed, shift);
    int32_t current = (int32_t)((int64_t)stepped * 64 + forecast);

    *older = *newest;
    *newest = current;
    return (int16_t)gcdev_limit_sample(gcdev_shift_down(current, 6u));
}

void nimbus_dtk_decode(NimbusDtkHistory *h, const uint8_t frame[32], int16_t out[56])
{
    unsigned left_filter = (unsigned)(frame[0] >> 4);
    unsigned left_shift = (unsigned)(frame[0] & 0x0F);
    unsigned right_filter = (unsigned)(frame[1] >> 4);
    unsigned right_shift = (unsigned)(frame[1] & 0x0F);
    unsigned i;

    for (i = 0u; i < 28u; i++) {
        uint8_t packed = frame[4u + i];
        out[2u * i] = gcdev_one_sample(left_filter, left_shift,
                                       (unsigned)(packed & 0x0F), &h->l1, &h->l2);
        out[2u * i + 1u] = gcdev_one_sample(right_filter, right_shift,
                                            (unsigned)(packed >> 4), &h->r1, &h->r2);
    }
```

**Listado — 4. renderer/base/native/sagas/movie_player.cpp lines 67–119 — Cómo cargar un paquete de cinemáticas** (C++ · 53 líneas)

```cpp
std::size_t MoviePlayer::load_pack(const std::string& dir) {
  std::ifstream f(dir + "/manifest.json");
  if (!f) return 0;
  std::stringstream ss; ss << f.rdbuf(); const std::string j = ss.str();
  if (j.find("nimbus.movies.v1") == std::string::npos) return 0;
  std::size_t p = j.find("\"movies\"");
  while (p != std::string::npos && (p = j.find('{', p)) != std::string::npos) {
    const std::size_t e = j.find('}', p); if (e == std::string::npos) break;
    const std::string name = json_value(j, p, e, "name"), file = json_value(j, p, e, "file");
    if (!name.empty() && !file.empty()) {
      Entry en; en.name = name; en.file = file;
      en.frames = std::uint32_t(std::strtoul(json_value(j, p, e, "frames").c_str(), nullptr, 10));
      en.width = std::uint32_t(std::strtoul(json_value(j, p, e, "width").c_str(), nullptr, 10));
      en.height = std::uint32_t(std::strtoul(json_value(j, p, e, "height").c_str(), nullptr, 10));
      const std::uint32_t fn = std::uint32_t(std::strtoul(json_value(j, p, e, "fps_num").c_str(), nullptr, 10)), fd = std::uint32_t(std::strtoul(json_value(j, p, e, "fps_den").c_str(), nullptr, 10));
      if (fn && fd) { en.fps_num = fn; en.fps_den = fd; }
      // the key is the disc file's basename as the host reports it: an entry name with an extension is used as it is ("RRS2_OP.pmf",
      // "OPENING.PSS"); Sagas' names have none and stand for its disc movie files ("ch01/ch01_1" -> "ch01_1.bik"). (2.2 MOVIE: before, every key got
      // ".bik", so Ridge Racer 2's "RRS2_OP.pmf" became "rrs2_op.pmf.bik" and never matched.)
      const std::size_t slash = name.find_last_of('/');
      const std::string base = lower(slash == std::string::npos ? name : name.substr(slash + 1));
      by_name_[base.find('.') == std::string::npos ? base + ".bik" : base] = en;
    }
    p = e + 1;
  }
  dir_ = dir;
  if (!by_name_.empty() && !worker_.joinable()) worker_ = std::thread([this] { decode_main(); });
  std::fprintf(stderr, "[movies] HD pack %s: %zu movies\n", dir.c_str(), by_name_.size());
  return by_name_.size();
}

void MoviePlayer::set_frame(const char* name, int frame) {
  std::string key = name ? lower(name) : std::string();
  if (!key.empty() && (!by_name_.count(key) || !enabled_.load(std::memory_order_relaxed))) key.clear();  // no HD version (or off): the original shows
  const auto now = std::chrono::steady_clock::now();
  {
    std::lock_guard l(mutex_);
    if (key != want_) {
      report_end_locked(); want_ = key; ready_.clear();
#if !defined(__ANDROID__)
      if (key.empty()) std::vector<Decoded>().swap(spare_);   // 2.4: no movie: the deeper desktop buffer's memory is not kept idle
#endif
    }
    else if (!key.empty() && rep_.last >= 0 && frame < rep_.last) report_end_locked();   // the game went back (a replay): one line per play
    if (!key.empty() && frame >= 0) {
      if (rep_.key.empty()) { rep_.key = key; rep_.first = rep_.last = frame; rep_.t_first = rep_.t_last = now; rep_.first_hd = -1; }
      else if (frame > rep_.last) { rep_.last = frame; rep_.t_last = now; }
    }
    want_frame_ = key.empty() ? -1 : frame;
    showing_ = !key.empty();
  }
  cv_.notify_all();
}
```

**Listado — 5. launcher/tests/movie_pack_test.c — Las reglas de la ranura de cinemáticas del lanzador** (C · 106 líneas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
/* movie_pack_test (2.0 PLUMB, HD movies column): the movie link is a column of the slot table (any game can have a SK_MOV row), and Find My Files recognises a movie pack
 * by its structure and by the game its manifest.json names, never by file or folder names. Synthetic packs only (a few bytes of "video"); zips written by python3.
 * Build with ASan/UBSan like the other launcher tests (build_psp_probe_test.sh). */
#define main launcher_main_unused
#include "../nimbus_launcher.c"
#undef main
#include <assert.h>
#include <stdarg.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void sh(const char* fmt, ...) { char c[4000]; va_list a; va_start(a, fmt); vsnprintf(c, sizeof c, fmt, a); va_end(a); int r = system(c); (void)r; }
static void load_games_fixture(void) {
    ngames = 0; FILE* f = fopen("../games.tsv", "r"); if (!f) f = fopen("games.tsv", "r"); assert(f); char line[512];
    while (ngames < MAXG && fgets(line, sizeof line, f)) { char* t = strtok(line, "\t"); if (!t || line[0] == '#') continue; Game* g = &games[ngames++]; memset(g, 0, sizeof *g); snprintf(g->id, sizeof g->id, "%s", t); }
    fclose(f);
}
static int mslot(const char* json) { return movie_slot_from_manifest(json, strlen(json)); }
static void write_pack(const char* root, const char* manifest) {   /* a folder pack: manifest.json + movies/intro.ivf (2 MB of bytes) */
    char p[1500]; snprintf(p, sizeof p, "%s/movies", root); sh("mkdir -p '%s'", p);
    snprintf(p, sizeof p, "%s/manifest.json", root); FILE* f = fopen(p, "w"); assert(f); fputs(manifest, f); fclose(f);
    snprintf(p, sizeof p, "%s/movies/intro.ivf", root); f = fopen(p, "wb"); assert(f); for (int i = 0; i < 512 * 1024; i++) fputs("DKIF", f); fclose(f);   /* 2 MB: Find ignores packs under 1 MB */
}
static int found_slot(const char* dirname, const char* fname) {   /* what Find offers for one entry: its slot, -1 = nothing */
    find_n = 0; fq_entries = 0; fq_curdepth = 0; find_cb(NULL, dirname, fname); return find_n ? find_it[0].slot : -1;
}
int main(void) {
    load_games_fixture(); CHECK(ngames == 16);
    /* ---- the table: a movie row per game is a row of slot_def, found by game id, not by a hard-coded slot number */
    CHECK(NSLOT == 36 && slot_def[28].kind == SK_MOV && !strcmp(slot_def[28].game, "SLES55605") && slot_def[23].kind == SK_MOV && !strcmp(slot_def[23].game, "UCES00422") && slot_def[6].kind == SK_MOV && !strcmp(slot_def[6].game, "GZEE70"));
    CHECK(movie_slot_of_game("SLPS25499") == 35 && slot_game(35) == 15 && !slot_capsule(35));
    CHECK(movie_slot_of_game("NPJH50107") == 0);   /* GvG merge (owner 2026-11-16: GvG ships 2.2 with HD textures only): no HD MOVIES slot; slots 29 / 30 are its disc and pack */
    CHECK(movie_slot_of_game("UCES00422") == 23 && movie_slot_of_game("GZEE70") == 6 && movie_slot_of_game("ULUS10537") == 0 && movie_slot_of_game("") == 0 && movie_slot_of_game("nonsense") == 0);
    CHECK(slot_game(23) >= 0 && slot_game(6) >= 0 && !slot_capsule(23) && slot_capsule(22));   /* the movie link is on the console file group, never the handheld one */
    /* ---- the manifest rules */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\", \"movies\": []}") == 23);
    CHECK(mslot("{\"schema\":\"nimbus.movies.v1\",\"game\":\"SLPS25499\"}") == 35);
    CHECK(mslot("{\n \"schema\": \"nimbus.movies.v1\",\n \"game\": \"GZEE70\",\n \"model\": {\"name\": \"x\"}\n}") == 6);      /* the shipped Sagas pack has the same two fields */
    CHECK(mslot("{\"game\":\"UCES00422\",\"schema\":\"nimbus.movies.v1\"}") == 23);                                              /* any key order, no spaces */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"movies\": []}") == 0);                                                    /* no game: refused, never guessed */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v2\", \"game\": \"UCES00422\"}") == 0 && mslot("{\"game\": \"UCES00422\"}") == 0);   /* other or no schema */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"ULUS10537\"}") == 0);                                            /* a game with no movie row */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"\"}") == 0 && mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": 5}") == 0 && mslot("") == 0 && mslot("not json") == 0);
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"source\": {\"game\": \"UCES00422\"}}") == 0);                              /* a nested game is not the pack's game */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES004220\"}") == 0 && mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"uces00422\"}") == 0);   /* exact id only */
    CHECK(mslot("{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422") == 0);                                              /* truncated */
    { char big[300]; memset(big, 'A', sizeof big - 1); big[sizeof big - 1] = 0; char j[700]; snprintf(j, sizeof j, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"%s\"}", big); CHECK(mslot(j) == 0); }   /* an over-long value never overflows (ASan) */
    for (size_t n = 0; n < 60; n++) { const char* full = "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}"; CHECK(movie_slot_from_manifest(full, n) == 0 || n >= strlen(full) - 1); }   /* every cut-off is refused or complete */
    /* ---- Find My Files: folders. Names mean nothing: the manifest decides */
    char dir[1100]; snprintf(dir, sizeof dir, "%s/nimbus-movie-test-%d", getenv("TMPDIR") ? getenv("TMPDIR") : "/tmp", (int)getpid()); sh("rm -rf '%s'; mkdir -p '%s'", dir, dir);
    char q[1400], r[1400];
    snprintf(q, sizeof q, "%s/found", dir); sh("mkdir -p '%s'", q);
    snprintf(r, sizeof r, "%s/RidgeRacer2HD-Movies", q); write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}");
    snprintf(r, sizeof r, "%s/pack-one", q);              write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"UCES00422\"}");   /* a plain name: still ball 23 */
    snprintf(r, sizeof r, "%s/RidgeRacer2-Movies-NoGame", q); write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"movies\": []}");       /* the right NAME, no game id: refused */
    snprintf(r, sizeof r, "%s/Sagas-Movies-WrongGame", q);    write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"ULUS10537\"}"); /* a Sagas name but another game: refused */
    snprintf(r, sizeof r, "%s/sagas-hd", q);                  write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"GZEE70\"}");   /* Sagas by its manifest: ball 6 as before */
    snprintf(r, sizeof r, "%s/yyh-hd", q);                    write_pack(r, "{\"schema\": \"nimbus.movies.v1\", \"game\": \"SLPS25499\"}");
    CHECK(found_slot(q, "RidgeRacer2HD-Movies") == 23);
    CHECK(found_slot(q, "pack-one") == 23);
    CHECK(found_slot(q, "RidgeRacer2-Movies-NoGame") == -1);
    CHECK(found_slot(q, "Sagas-Movies-WrongGame") == -1);
    CHECK(found_slot(q, "sagas-hd") == 6);
    CHECK(found_slot(q, "yyh-hd") == 35);
    /* ---- linking a folder by hand (probe_pack): the manifest must name THIS slot's game, for every game with a movie row */
    { char res[1100], err[300]; snprintf(r, sizeof r, "%s/RidgeRacer2HD-Movies", q);
      CHECK(probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(res, "RidgeRacer2HD-Movies"));
      CHECK(!probe_pack(6, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));                 /* an RR2 pack into the Sagas ball */
      snprintf(r, sizeof r, "%s/sagas-hd", q); CHECK(probe_pack(6, r, res, sizeof res, err, sizeof err));
      CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));                 /* the Sagas pack into the RR2 ball */
      snprintf(r, sizeof r, "%s/yyh-hd", q); CHECK(probe_pack(35, r, res, sizeof res, err, sizeof err) && !probe_pack(23, r, res, sizeof res, err, sizeof err));
      snprintf(r, sizeof r, "%s/RidgeRacer2-Movies-NoGame", q); CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err) && strstr(err, "NOT FOR THIS GAME"));   /* right name, no game id */
      snprintf(r, sizeof r, "%s/found", dir); CHECK(!probe_pack(23, r, res, sizeof res, err, sizeof err));   /* a folder holding several packs is not a pack */ }
    /* ---- Find My Files: zips (the manifest is read out of the archive) */
    snprintf(r, sizeof r, "%s/mk.py", dir);
    { FILE* f = fopen(r, "w"); assert(f); fputs("import os, sys, zipfile\n"
        "out, game, prefix, extra = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]\n"
        "z = zipfile.ZipFile(out, 'w', zipfile.ZIP_DEFLATED)\n"
        "m = '{\"schema\": \"nimbus.movies.v1\"' + (', \"game\": \"%s\"' % game if game else '') + '}'\n"
        "z.writestr(prefix + 'manifest.json', m)\n"
        "z.writestr(prefix + 'movies/intro.ivf', os.urandom(1500000))\n"
        "for e in extra: z.writestr(e, b'x' * 16)\n"
        "z.close()\n", f); fclose(f); }
    sh("python3 '%s' '%s/RidgeRacer2HD-Movies-Android-2x-lite-x.zip' UCES00422 ''", r, q);   /* android name: not offered on the desktop (it is the Android pack) */
    sh("python3 '%s' '%s/mv-a.zip' UCES00422 ''", r, q);
    sh("python3 '%s' '%s/mv-b.zip' UCES00422 'RidgeRacer2HD-Movies/'", r, q);                  /* one folder down */
    sh("python3 '%s' '%s/RidgeRacer2-nogame.zip' '' ''", r, q);                                /* right name, no game id: refused */
    sh("python3 '%s' '%s/mv-wrong.zip' ULUS10537 ''", r, q);
    sh("python3 '%s' '%s/mv-sagas.zip' GZEE70 ''", r, q);
    sh("python3 '%s' '%s/mv-deep.zip' UCES00422 'a/b/c/'", r, q);                              /* manifest buried two folders down: not a pack root */
    CHECK(found_slot(q, "mv-a.zip") == 23);
    CHECK(found_slot(q, "mv-b.zip") == 23);
    CHECK(found_slot(q, "RidgeRacer2-nogame.zip") == -1);
    CHECK(found_slot(q, "mv-wrong.zip") == -1);
    CHECK(found_slot(q, "mv-sagas.zip") == 6);
    CHECK(found_slot(q, "mv-deep.zip") == -1);
#ifndef __ANDROID__
    CHECK(found_slot(q, "RidgeRacer2HD-Movies-Android-2x-lite-x.zip") == -1);
#endif
    /* a movie zip is never filed as a texture pack and a texture pack never as a movie: textures stay by name */
    CHECK(slot_for_pack("/x/ridgeracer2hd-pc-3x", 0, 0) == 22 && slot_for_pack("/x/ridgeracer2hd-movies", 1, 0) == 0 && slot_for_pack("/x/sagas", 1, 0) == 0 && slot_for_pack("/x/sagas", 0, 0) == 5);
    sh("rm -rf '%s'", dir);
    if (fails) { fprintf(stderr, "%d of %d check(s) failed\n", fails, checks); return 1; }
    printf("movie packs: %d checks passed (slot table, manifest rules incl. refusals, folders, zips).\n", checks);
    return 0;
}
```

---

*TNRP's Declassified Recomp Survival Guide*

# Parte IV · Publicación

Juego en línea entre plataformas, versiones que nunca rompen los juegos anteriores y un solo motor publicado como varias apps.

---

<!-- Capítulo 8: Cómo llevar en línea un juego recompilado -->

*Capítulo 8 · En línea*

# Cómo llevar en línea un juego recompilado

Un juego recompilado de forma nativa es determinista, y eso es todo lo que necesita el juego en línea. Si cada dispositivo ejecuta el mismo código con las mismas entradas desde el mismo estado inicial, cada dispositivo calcula el mismo juego, y solo las entradas del mando tienen que cruzar la red. Este capítulo muestra cómo nuestros ports llegaron al juego en línea en Linux, Windows y Android: lockstep de entradas para los juegos de consola de TNRP y rollback al estilo GGPO para las apps independientes de GBA. Trata cómo elegir el diseño a partir del propio juego, cómo mantener x86-64 y arm64 idénticos bit a bit, la identidad de netplay, los estados iniciales de Quick Match, cómo llevar en línea los cables link y la conexión inalámbrica ad hoc, y cómo cazar las desincronizaciones que se cuelan de todos modos.

GameCube · lockstep · GBA · rollback · PSP · ad hoc · PS2 · lockstep · Ejemplos resueltos de ports publicados · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## Mismo código, mismas entradas, mismo juego

Los cuatro hosts de consola comparten un único módulo de netplay, escrito para el proyecto, sin ningún protocolo de terceros y sin nada más allá de libc y zstd. Cada botón de juego en línea del lanzador inicia el juego por la misma ruta. El módulo transporta un pequeño conjunto de mensajes: hello, welcome, refuse, ping, blob, start, input, bye, desync, resync. Cada paquete de entrada repite los últimos 16 campos, así que perder un paquete no cuesta nada.

*Figura 1 — Lockstep de entradas con retardo de entrada, el diseño con el que se publican los juegos de consola de TNRP. Las apps independientes de GBA usan rollback en su lugar (sección 07).*

> Etiquetas del diagrama: LOCKSTEP DE ENTRADAS · SOLO LOS MANDOS CRUZAN LA RED · DISPOSITIVO ANFITRIÓN · PUERTO 0 · Lee su mando en el campo F, · lo programa para el campo F + D · y ejecuta el campo F solo cuando · llega la entrada de F de cada par · DISPOSITIVO INVITADO · PUERTO 1 · La misma consola, el mismo · núcleo, el mismo estado inicial, · el mismo par de mandos capturado · → el mismo fotograma, bit a bit · ENTRADA · cada campo, con los 16 últimos · DIGEST DE RAM · cada 60 campos, comparado · D sale del tiempo de ida y vuelta medido. Si un digest difiere, se envía el estado del anfitrión y la sesión se resincroniza.

> **Reglas del juego en línea**
>
> 1. **Primero, el determinismo.** El juego en línea solo es tan bueno como dos dispositivos que calculan el mismo fotograma; todo lo que sigue existe para que eso se cumpla.
> 2. **Rechaza una discrepancia en lugar de desincronizarte por ella.** Una imagen de disco, una versión del núcleo o unos ajustes distintos se rechazan en el saludo inicial con un mensaje que dice por qué.
> 3. **El menú del juego nunca pausa una sesión**, y la velocidad queda fijada al 100%.
> 4. **Cada inicio de un juego de lucha llega directo al combate** mediante Quick Match, con un estado inicial creado por el mismo host y el mismo núcleo con los que se juega.
> 5. **Solo cuenta como prueba el juego renderizado desde el lanzador.** Hubo ejecuciones headless (sin ventana) con ritmo fijo que pasaron mientras un combate en tiempo real nunca llegaba a una pantalla de resultados.

*Sección 02 · No hay una talla única*

## Elige el diseño a partir del juego

El diseño correcto es el que el juego ya tiene para el multijugador local. Llévalo a través de la red y no hace falta cambiar nada en el juego.

| El juego tiene… | Diseño | Cómo funciona | Modelos |
|---|---|---|---|
| [GC] [PS2] un modo para dos jugadores en una consola | **Lockstep de entradas** | Ambos dispositivos ejecutan la consola entera; el mando de quien se une pasa a ser el puerto 1. Retardo de entrada D a partir del tiempo de ida y vuelta medido. | Budokai 2, Ultimate Ninja 5, Yu Yu Hakusho |
| [GBA] 2–4 consolas enlazadas (apps independientes) | **Rollback, al estilo GGPO** | Cada dispositivo ejecuta todas las consolas enlazadas. La entrada local se usa de inmediato, la remota se predice, y una predicción errónea vuelve a una instantánea y repite los fotogramas, hasta 45 fotogramas con dos consolas o 30 con tres o cuatro. | Four Swords (TriBA), Sonic Advance 1–3 (SABA), Kirby (KirBA) |
| [GBA] un modo de cable link | **Par enlazado en cada dispositivo** | Cada dispositivo ejecuta las dos consolas enlazadas en lockstep por fotograma; solo viajan los mandos. Cada jugador ve y oye la consola que maneja su propio mando. | Taiketsu, Supersonic Warriors |
| [PSP] un modo inalámbrico ad hoc | **Una consola por dispositivo** | Los propios paquetes ad hoc del juego viajan por un canal de datagramas, en estrella a través del anfitrión de la sesión. Una consola portátil no puede ejecutar cuatro PSP, y el intercambio de combate del juego ya es lockstep de entradas. | Gundam vs. Gundam (4 puestos), Another Road, Bleach |

> **¿Por qué no usar rollback en todas partes?**
>
> El rollback necesita que guardar y restaurar una instantánea cueste mucho menos que un fotograma. Un par de GBA tarda 0.16 ms en guardar o cargar, así que las apps independientes publican rollback (sección 07). Una PSP pesa mucho más. Una prueba exploratoria con Tag Team midió una instantánea de 1.2 ms, una restauración de 0.37 ms y 240 rollbacks forzados exactos bit a bit, pero cada restauración real sacaba al juego de su propio lockstep ad hoc, y las consolas portátiles no tenían margen para ello. Por eso los juegos de consola de TNRP se publican con lockstep y un retardo de entrada bien elegido. Another Road no necesitó ningún retardo adicional, porque el propio juego va hasta tres ticks por delante y mantuvo la velocidad completa hasta unos 160 ms de ida y vuelta.

*Sección 03 · Juego cruzado*

## Idénticos bit a bit en x86-64 y arm64

Un PC y un teléfono deben calcular el mismo fotograma. Cuatro cosas lo amenazan, y cada una tiene solución:

**Coma flotante.** Los núcleos de PS2 y PSP se compilan con los mismos flags (impresos en la sección 12): sin contracción en FMA, sin fast-math, con precisión excedente estándar. Los flotantes de PS2 no son IEEE; se calculan en doble precisión y se truncan a 23 bits con código entero, así que el resultado es idéntico en todas partes salvo un ulp en la división y la raíz cuadrada.

**Temporización.** Los dispositivos funcionan en tiempo virtual: los eventos del procesador de E/S en el planificador principal, el host de PSP campo a campo. Nada lee el reloj de pared del host para decidir el comportamiento del juego.

**El reloj de tiempo real.** El reloj del anfitrión viaja en el saludo inicial, y todas las consolas arrancan con el mismo reloj, diga lo que diga su propio reloj de pared.

**Bytes sin inicializar.** Bytes residuales de la pila del host se filtraron a la RAM del sistema invitado a través del listado de un directorio de la tarjeta de memoria y separaron x86 de arm64 en Infinite World. Tras la corrección: 36 puntos de control iguales en x86-64, arm64 y Windows.

| Evidencia | Resultado |
|---|---|
| [GBA] arm64 frente a x86-64 | El mismo hash de RAM durante 4,301 fotogramas |
| [PSP] Tag Team | Digests por campo idénticos en Linux, Windows, RP5 y RG Slide |
| [PSP] Shin Budokai | 100 digests hasta el campo 10,000 iguales en cinco configuraciones |
| [PS2] Infinite World | 36 puntos de control iguales en tres plataformas |
| [PS2] escala de renderizado | 205 puntos de control iguales con escala de renderizado 1 y 4 (se enmascaran las páginas que el juego relee de la GPU) |

*Sección 04 · Rechaza pronto*

## La identidad de netplay

Antes de que empiece una sesión, los dispositivos intercambian una identidad y se niegan a jugar si difiere cualquier cosa que cambie el juego. Un rechazo con un motivo es mucho mejor que una desincronización a los dos minutos de combate.

**Qué contiene.** - id del juego y tamaño de la RAM
- versión del núcleo (debe coincidir)
- hash del núcleo: solo un aviso, ya que los binarios x86 y arm64 difieren; decide el digest de RAM
- compilación del host y una huella de los ajustes (deben coincidir)
- el hash del estado inicial (0 = arrancar desde el disco)

**Qué rechaza.** - un juego, un tamaño de RAM o una versión del núcleo distintos
- imágenes de disco distintas: "NKit or trimmed copy against a full dump"
- ajustes distintos
- un anfitrión que arranca desde el disco frente a un invitado que trae un estado

| Consola | Qué incorpora su host |
|---|---|
| [GameCube] | Hash del núcleo; una huella del disco (cabecera más tabla de archivos); una huella de 15 ajustes de determinismo; se rechazan las opciones que harían que los juegos difirieran |
| [PS2] | Un hash del código fuente del runtime y del host; compilación, juego, hash del ejecutable, recuentos de elevación y flags de determinismo; el hash del cuerpo del estado inicial |
| [PSP] | Ajustes de la máquina, flags de determinismo, versión del núcleo, juego, punto de entrada, hash del ejecutable, ABI ad hoc y constantes de retardo, y el id del componente de sonido solo cuando el juego lo necesita; una constante fija de línea de netplay mantiene compatibles las versiones publicadas antiguas y nuevas |

Dos reglas nacieron de errores. Primero, una identidad que incorpora todo un manifiesto de publicación rechaza a todos los clientes anteriores, así que la compatibilidad es una constante que solo cambia a propósito. Segundo, cualquier cosa específica de una plataforma en la identidad, como un archivo de componente que difiere según el sistema operativo, rompe el juego cruzado: aplica el hash a lo que ve el juego, no al archivo que lo contiene.

*Sección 05 · Directo al combate*

## Quick Match: estados iniciales y partidas guardadas provistas

Nadie quiere que los dos jugadores recorran una pantalla de título y cinco menús. Cada inicio de netplay de un juego de lucha abre en un **estado inicial** publicado, detenido en la pantalla de versus, con una partida guardada de sesión nueva sembrada a partir de una **partida guardada provista** que desbloquea la plantilla de luchadores. La partida guardada propia del jugador nunca se toca.

> **Un estado inicial debe estar**
>
> 1. **Creado desde el arranque por el mismo host y el mismo núcleo con los que se juega**, con un registro de creación (hashes del estado, del host y del núcleo). El host rechaza un estado con otra disposición de memoria, otro ejecutable u otra elevación.
> 2. **Rehecho tras cualquier cambio que congele.** Un estado captura el estado del audio, del sistema y de la temporización, así que un cambio en el modelo de sonido obliga a rehacer todos los estados.
> 3. **Cortado antes de cualquier cosa a medio abrir.** Un estado de PSP cortado mientras se establece una conexión de red rompe esa conexión al cargarlo.
> 4. **Bajo la autoridad del anfitrión.** El estado del anfitrión se envía al invitado que no lo tiene; cargar un estado en ambos lados por separado provocó un bloqueo mutuo.

| Juego | Dónde aterriza Quick Match |
|---|---|
| [PS2] Yu Yu Hakusho | Selección de personaje de Duel, 1P y 2P dentro, nadie elegido; estado en el fotograma 7000 a partir de un script de mando de 35 líneas; la partida guardada provista abre 20 de 20 luchadores |
| [PS2] Ultimate Ninja 5 | Selección de Versus; necesita un segundo mando que pulse START, así que el creador de estados acepta un segundo script de mando; guardado en el campo 4,450 |
| [PSP] Bleach | Lista de rivales de Free Battle con el otro jugador en ella; par anfitrión/invitado cortado en el campo 6100, empaquetado en un solo paquete de 10.6 MB |
| [PSP] Another Road | Lobby de red en el campo 7300, antes de cualquier conexión; rehecho cuatro veces |
| [GBA] Taiketsu | Selección de personaje con la comprobación del enlace superada, fotograma 3000; la partida guardada provista se rehízo sin trucos después de que hubiera asaltos que terminaban con el primer golpe |
| [GC] Budokai | Selección de Duel 1P contra 2P, más una tarjeta de memoria desbloqueada copiada a una tarjeta privada de la sesión |

*Sección 06 · Cables y conexión inalámbrica*

## Cómo llevar en línea el multijugador local

**El cable link de GBA.** El modo serie multijugador está implementado de forma nativa, y cada acceso a un registro del enlace se marca con un ciclo y se aplica en orden. En línea, cada dispositivo ejecuta las dos consolas y solo viajan los mandos; el estado se envía solo para resincronizar. Un error que aparecía solo con el cable se encontró comparando trazas por transferencia: idénticas durante 17,172 transferencias, y luego el hijo repitió su palabra de envío.

**Conexión inalámbrica ad hoc de PSP.** La capa de sistema implementa de forma nativa la pila ad hoc y su servicio de emparejamiento, sobre un "medio": un loopback con semilla para las pruebas, o el canal de datagramas en línea. Las direcciones MAC salen del puesto, así que coinciden en todos los dispositivos. Another Road necesitó una nueva capa de flujo fiable (datagramas de datos de 1,200 bytes como máximo y retransmisión rápida con menos del 5% de pérdida).

**Pantalla dividida.** El modo para dos jugadores de Budokai Tenkaichi 3 divide la pantalla. Los hooks que hacían creer al juego que no estaba dividido se desincronizaban desde el primer segundo. La corrección solo cambia qué cámara *muestra* cada dispositivo, mediante tres hooks de entrada del recompilador, y la sesión aplica el hash al estado del combate en lugar de a toda la RAM.

**Lobbies con cuatro puestos.** El lobby de Gundam aborta cuando la lista de pares contiene cuatro entradas incluida la propia consola, así que la capa de sistema lista solo las otras consolas. Desde la 1.7, las sesiones de PSP también se resincronizan: instantáneas en cortes consistentes y luego un rollback al último corte acordado.

*Sección 07 · Rollback*

## El rollback, tal como lo publican las apps independientes de GBA

TriBA, SABA y KirBA usan rollback al estilo GGPO para 2 a 4 consolas enlazadas. Cada dispositivo ejecuta todas las consolas. Tu propia entrada se aplica de inmediato, la entrada remota se predice a partir de la última recibida, y cuando llega la entrada real y es distinta, la sesión restaura la instantánea de ese fotograma y vuelve a simular hasta el presente. Todo eso ocurre dentro de un único fotograma del host, así que el jugador nunca espera a la red.

| Ajuste | Valor publicado | Por qué |
|---|---|---|
| **Retardo de entrada** | Se elige a partir del tiempo de ida y vuelta medido: 1 fotograma por debajo de 35 ms, 2 por debajo de 85 ms, 3 por debajo de 130 ms, si no 4 (con un tope de 8 si se fija a mano) | Uno o dos fotogramas de retardo eliminan la mayoría de los rollbacks casi sin retraso perceptible |
| **Ventana de predicción** | 45 fotogramas con dos consolas, 30 con tres o cuatro (unos 750 / 500 ms a 59.73 Hz) | Repetir más consolas cuesta más por fotograma |
| **Instantáneas** | Ranuras rápidas en memoria, tantas como la predicción + 2; un estado completo con zstd solo para resincronizar a un par | Guardar y cargar debe costar una fracción de fotograma |
| **Sumas de comprobación** | Cada 30 fotogramas | Detectar una desincronización en menos de medio segundo |
| **Sincronización de tiempo** | Un dispositivo que va por delante de sus pares alarga su tiempo de fotograma hasta un 12% | Mantiene a todos los dispositivos cerca del mismo fotograma para que los rollbacks sean cortos |
| **Entrada** | 2 bytes por jugador y fotograma: los 10 bits de teclas de la GBA | Paquetes pequeños; el anillo de entradas guarda 256 fotogramas |

**Lo que una repetición no debe hacer.** Mientras se vuelven a simular fotogramas, se omiten la captura de video, la presentación y la salida de audio. Tras una carga, el audio hace un fundido cruzado para que un rollback nunca produzca un chasquido. Los resultados del juego (quién ganó) se guardan en la instantánea junto con el estado y se restauran en el rollback, así que nunca se informa de un KO predicho que no llegó a ocurrir.

**Muestreo en el flanco de VBlank.** Un par enlazado se ejecuta exactamente hasta el siguiente flanco de VBlank de la consola 1, el mismo punto donde se detiene una sola consola. Así, las instantáneas, los digests y los estados se toman todos en un lugar bien definido de cada fotograma.

**Synctest antes de la red.** Un modo de desarrollo hace rollback a propósito cada N fotogramas en un solo dispositivo y comprueba que los fotogramas repetidos dan el mismo hash. Si guardar, cargar o avanzar no es determinista, aparece aquí antes de que intervenga ninguna red.

**Medido: cinco horas en línea.** Una sesión en línea de cinco horas de la app de Zelda ejecutó 1,101,357 fotogramas con retardo 1 y predicción 45. Tuvo 854 rollbacks, 5,443 fotogramas vueltos a simular (6.37 de media, 45 como máximo), guardados y cargas con una media de 0.16 ms, 18,354 sumas de comprobación comparadas y 0 desincronizaciones.

El adaptador que conecta las máquinas GBA al motor de rollback, y el selector de retardo, están impresos en la sección 12.

*Sección 08 · Cuando algo sale mal*

## A la caza de desincronizaciones

Una desincronización significa que dos dispositivos no coinciden en un digest. La mayoría de las desincronizaciones no son errores del netcode, así que **compara primero las entradas de la sesión**: imagen de disco, núcleo, partida guardada, estado inicial y ajustes.

**Digests.** Un hash de la RAM cada 60 campos. PS2 y PSP usan un digest FNV-1a paginado sobre páginas de 64 KB, y PS2 enmascara las páginas que el juego relee de la GPU (impreso en la sección 12). Los digests de combate de PSP son listas de rangos indexadas por tick de batalla.

**Haz que falle a propósito.** `--np-desync-at N[:ADDR]` invierte un byte del sistema invitado en un solo dispositivo. Una compuerta o una ruta de resincronización que nunca ha visto una desincronización forzada no prueba nada.

**Resincronización.** El estado del anfitrión se envía como un delta: 46.0 MB como 2.15 MB en 316 ms. Una resincronización completa tardó 612 ms en una LAN y unos 3 s a través de internet. Ultimate Ninja 5 resincronizó una desincronización forzada en el campo 9000 en 361 ms, y después coincidieron 23 de 23 líneas de digest.

**Acota el problema.** Hay herramientas que comparan los flujos de bytes ad hoc de dos consolas, encuentran rangos de memoria que coinciden en ambas, encuentran rangos que coinciden al principio y divergen después, y comparan las entradas por fotograma y los contadores de números aleatorios.

| Caso | Qué dijeron los digests | Causa y corrección |
|---|---|---|
| [GC] Sagas cooperativo | Desfasados en el campo 60 con los mismos dos hashes en cada ejecución | Una imagen de disco comprimida en un lado y un volcado completo en el otro; el juego guarda la tabla de archivos en la RAM. Se añadió la huella del disco a la identidad. |
| [PSP] Shin Budokai | Una ejecución anterior a las filas de identidad: anulada | Con la compilación correcta solo 5 de 2,144 rangos llegaron a diferir; al podarlos, 376 de 376 digests fueron iguales hasta el campo 19,500 |
| [PSP] Another Road | 344–349 rangos diferían en cada clave | Los heaps del anfitrión y del invitado están dispuestos de forma distinta; un conjunto de digests que omitía 364 rangos dio 135 de 135 iguales |
| [PSP] Tag Team | Una "desincronización" en el fotograma 3390, x86 frente a arm64 | Un falso positivo del conjunto de digests; repetir cinco sesiones reales (unos 21,000 fotogramas de combate) en x86 dio digests idénticos byte a byte |

*Sección 09 · Ejemplo resuelto*

## Ejemplo resuelto: un día para llegar al juego en línea

Yu Yu Hakusho Forever (PS2) pasó de una carpeta de Quick Match a un resultado multiplataforma verificado por el lobby en un solo día, el 28 de noviembre.

| Cuándo | Qué pasó |
|---|---|
| **Mañana** | Se creó la carpeta de Quick Match: estado inicial en el fotograma 7000 a partir de un script de mando que solo maneja el puerto 1; la primera versión elegía un luchador por error y se corrigió |
| **Regla de victoria** | Encontrada comparando la RAM entre combates iniciados desde el estado de Quick Match: una palabra pasa de 0 → 1 cuando termina el combate; pierde el lado cuya salud es 0.0 (impresa en la sección 12) |
| **12:17** | Primer combate en línea a través del lanzador, con el portátil como anfitrión en una LAN y la RP5 uniéndose con código, disputado hasta un resultado |
| **Campo 11,280** | Una desincronización entre x86-64 y arm64 en una compilación piloto; resincronizada desde el anfitrión en 1.2 s, ninguna después; ahora el estado del invitado se guarda antes de cargar el del anfitrión, para poder estudiar la siguiente |
| **15:34** | Primer Quick Match a través del lobby, de consola portátil a consola portátil: llegó a la selección de personaje con 0 desincronizaciones, pero el enlace de subida de una de las consolas portátiles perdió la mayoría de los paquetes |
| **19:20** | Combate completo en juego cruzado, Windows contra la RP5: 12,010 campos, 0 desincronizaciones, retardo de entrada adaptándose entre 6 y 12 campos, ping de unos 35 ms |
| **23:05** | Resultado verificado por el lobby en Windows: "State DONE / YOU LOST" |

El lockstep avanza al ritmo del dispositivo más lento: una consola portátil limitada por la GPU llevó una sesión al 31–33% de velocidad. El rendimiento en cada dispositivo forma parte del juego en línea.

*Sección 10 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Se culpó al netcode de una imagen de disco** *(GC · Sagas)* Se revirtieron los hosts de cinco juegos para nada antes de encontrar la imagen comprimida. Compara primero las entradas de la sesión.

- **2. Una compuerta que probaba el binario antiguo** *(GC · anterior a 1.0)* Un desplazamiento en la disposición del estado hizo que las repeticiones difirieran en 870 de 6,912 fotogramas, y la compuerta pasó. Fija el binario que se prueba y comprueba la disposición.

- **3. Una identidad que rechazaba a todos los clientes anteriores** *(PSP · 2.0)* Incorporar todo un manifiesto de publicación a la identidad hizo que un anfitrión 2.0 rechazara a un invitado 1.9. Lo sustituyó una constante fija de línea de netplay.

- **4. Un archivo propio de cada plataforma en la identidad** *(PSP · Another Road, Gundam)* El archivo de un componente de sonido difiere según el sistema operativo, así que el PC rechazaba al teléfono. Aplica el hash a lo que ve el juego, y solo en los juegos que lo usan.

- **5. Hosts compilados antes de la corrección** *(PSP · corrección urgente de Gundam)* Una corrección urgente reutilizó hosts de escritorio antiguos, así que la identidad dejó de coincidir con Android y Quick Match se cancelaba 3 s después de crear la sala. Comprueba la hora de compilación de cada plataforma.

- **6. Ambos lados cargaban el estado inicial** *(GBA · 1.4)* Los dos dispositivos quedaron en bloqueo mutuo, el anfitrión en el campo 3403 y el invitado en el 5. El estado del anfitrión es el que manda.

- **7. Un estado cortado a mitad del saludo inicial** *(PSP · Another Road)* Cortado en la selección de personaje, rompía la conexión a medio abrir. Ahora se corta en el lobby, antes de cualquier conexión.

- **8. Estados creados antes de una corrección de sonido** *(PS2 · Super DBZ)* Un estado captura el estado de las voces. Rehaz todos los estados después de un cambio de audio.

- **9. Quick Match aterrizaba en el menú principal** *(PSP · Gundam)* Los estados los había creado un host anterior. Rehazlos con el host que se publica.

- **10. Cero líneas de desincronización, nada comparado** *(PSP · Bleach)* Un juego sin perfil de digest no imprime desincronizaciones porque no comprueba nada. Asegúrate de que de verdad se compara un digest.

- **11. Nunca se probó la salida** *(PS2 · Yu Yu Hakusho)* Salir durante una espera agotaba el tiempo límite de 30 s, y salir después de la despedida del otro lado congelaba una consola portátil. Prueba la salida con tanto cuidado como la unión.

- **12. Pruebas headless, juego real roto** *(PSP · Tag Team)* Las ejecuciones headless con ritmo fijo pasaban mientras ningún combate en línea en tiempo real llegaba a una pantalla de resultados. Solo cuenta el juego renderizado desde el lanzador.

*Sección 11 · Trae tu propio juego*

## Lo que puedes copiar ya mismo

**Un juego de prueba determinista.** `np_mock.c`: un "juego" diminuto y completo sobre la API pública de lockstep, con identidad, hash cada N campos, desincronización forzada, resincronización y salida. Deja bien tu netcode con él antes de que intervenga un juego real.

**Los flags de determinismo.** Una línea de flags del compilador que mantiene x86-64 y arm64 idénticos bit a bit para el código que hace su propio redondeo de coma flotante.

**Un digest paginado.** FNV-1a sobre páginas de 64 KB, con las páginas que el juego relee de la GPU enmascaradas, para que la escala de renderizado nunca parezca una desincronización.

**Un adaptador de rollback.** Cuatro callbacks (guardar, cargar, avanzar, exportar) son todo lo que un motor de rollback necesita de un núcleo determinista, más un retardo elegido a partir del tiempo de ida y vuelta. El adaptador de GBA y su selector de retardo están impresos en la sección 12.

**Un estado inicial a partir de un script de mando.** El creador de estados de Yu Yu Hakusho y su script de mando: arrancar, recorrer los menús con un solo script, guardar en un fotograma fijo. Reconstrúyelo cada vez que cambien el host o el núcleo.

*Sección 12 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Cada listado es un archivo completo de Nimbus tal como lo usan los ports publicados, salvo los extractos marcados con sus números de línea: la regla de victoria de PS2 y, del host independiente de GBA, el adaptador de rollback y el selector de retardo. Se acortaron los comentarios que nombraban líneas de trabajo, puestos o registros internos; no se cambió ninguna línea de código. Ninguno de estos archivos contiene una dirección, una clave ni ningún detalle de servidores. Las rutas son relativas a la carpeta de herramientas o al árbol de código fuente.

**Listado — 1. runtime/nimbus-cpu-ps2/determinism.flags — Flags del compilador para núcleos idénticos bit a bit** (Text · 1 líneas)

```text
-ffp-contract=off -fno-fast-math -fexcess-precision=standard -fno-math-errno -fwrapv -fno-strict-aliasing -fsigned-char
```

**Listado — 2. host-n6/nimbushost_ps2_digest.h — Digest paginado de la RAM** (C · 38 líneas)

```c
/* Copyright (c) 2026 The Nimbus Project. All rights reserved.
 * Paged digest of the PS2 machine (Nimbus 1.8), same definition as nimbushost_psp_digest.h ("DIGEST v2"):
 * 32 MB main RAM cut into 64 KB pages; page digest = FNV-1a 64 over its 64-bit LE words; RAM digest = FNV-1a 64 over the page
 * digests in address order. Scratchpad (16 KB) and VU memory (64 KB) are one page chain each. Pure function of the bytes. */
#ifndef NIMBUSHOST_PS2_DIGEST_H
#define NIMBUSHOST_PS2_DIGEST_H
#include <stdint.h>
#include <string.h>
static inline uint64_t nps2d_fnv_w64(uint64_t h, const uint8_t* p, size_t n) {
  for (size_t i = 0; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h ^= w; h *= 0x100000001B3ull; }
  return h;
}
/* mask: 64 KB RAM pages left out of the digest (bit set = the page holds pixels the guest read back from the GPU, which differ between GPUs and render
 * scales; the guest only sends them back to the GS). Page digest 0 instead of its contents. mask[8] bit 0: the same for the scratchpad. */
static inline uint64_t nps2d_region(const uint8_t* base, size_t bytes) {
  uint64_t h = 0xCBF29CE484222325ull;
  for (size_t off = 0; off < bytes; off += 0x10000u) {
    size_t n = bytes - off < 0x10000u ? bytes - off : 0x10000u;
    uint64_t pd = nps2d_fnv_w64(0xCBF29CE484222325ull, base + off, n);
    h ^= pd; h *= 0x100000001B3ull;
  }
  return h;
}
/* r[0] RAM, r[1] SPR, r[2] VU memory */
static inline uint64_t nps2d_ram(const uint8_t* mem, const uint64_t mask[9]) {
  uint64_t h = 0xCBF29CE484222325ull;
  for (uint32_t i = 0; i < 512u; i++) {
    const uint64_t pd = (mask[i >> 6] >> (i & 63u)) & 1u ? 0u : nps2d_fnv_w64(0xCBF29CE484222325ull, mem + (size_t)i * 0x10000u, 0x10000u);
    h ^= pd; h *= 0x100000001B3ull;
  }
  return h;
}
static inline void nps2d_regions(const uint8_t* mem, uint64_t r[3], const uint64_t mask[9]) {
  r[0] = nps2d_ram(mem, mask);
  r[1] = (mask[8] & 1u) ? 0u : nps2d_region(mem + 0x70000000u, 0x4000u);
  r[2] = nps2d_region(mem + 0x11000000u, 0x10000u);
}
#endif
```

**Listado — 3. host-n6/tests/np4/np_mock.c — Un juego determinista diminuto para probar el netcode** (C · 160 líneas)

```c
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// np_mock: a tiny deterministic "game" driven by Nimbus Netplay (nimbushost_netplay.c) for the N-peer tests.
// Four input channels, a small state (one accumulator per channel + a mixer that couples them, so one wrong pad on one
// channel changes every later hash), the state hash every hash_every fields, a card and rtc_base folded into the start
// state (so the host's card / rtc reaching every joiner is checked), state files for the resync path.
// It uses only the public np_* API, so the same source builds against the v1 sources for the golden trace
// and the v1<->v2 interop tests; the N-peer extras (snapshots for delta resync, slot info) are used when the header
// defines NP_NPEER_API.
//   np_mock --fields N [--seed S] [--ports K] [--pace-us U] [--desync-at F] [--leave-at F] [--quiet] <np args...>
// Prints "MOCK END field F hash H" (H = the state hash after the last field) and "MOCK RESULT ..." lines.
#define _GNU_SOURCE
#include "nimbushost_netplay.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <dlfcn.h>
#include <sys/socket.h>
#include <sys/types.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef int64_t s64;

// ---- packet trace (golden): every datagram this process sends, and in internet mode every plaintext NIMP packet before
// encryption (npnet_wrap), as "S <hex>" / "P <hex>" lines in $NP_TRACE. Linked with -Wl,--wrap=sendto,--wrap=npnet_wrap.
static FILE* trace_f;
static void trace_line(char tag, const void* d, size_t n) {
  if (!trace_f) return; const u8* b = d; fputc(tag, trace_f); fputc(' ', trace_f);
  for (size_t i = 0; i < n; i++) fprintf(trace_f, "%02x", b[i]);
  fputc('\n', trace_f);
}
ssize_t __real_sendto(int fd, const void* buf, size_t n, int flags, const struct sockaddr* to, socklen_t tl);
ssize_t __wrap_sendto(int fd, const void* buf, size_t n, int flags, const struct sockaddr* to, socklen_t tl) {
  trace_line('S', buf, n);
  // test hook: NP4_DROP_BLOBACK_AT=K drops exactly one datagram, the first BLOB_ACK (type 7) of a direct session whose "next" is >= K (K = the chunk count: the FINAL ack)
  { static int drop_at = -2, dropped; if (drop_at == -2) { const char* e = getenv("NP4_DROP_BLOBACK_AT"); drop_at = e ? atoi(e) : -1; }
    if (drop_at >= 0 && !dropped && n >= 16 + 5 && ((const u8*)buf)[5] == 7) { u32 nx; memcpy(&nx, (const u8*)buf + 16 + 1, 4); if ((int)nx >= drop_at) { dropped = 1; fprintf(stderr, "[mock] TEST HOOK: dropped BLOB_ACK next=%u\n", nx); return (ssize_t)n; } } }
  // test hook: NP4_DROP_START_ACKS=K on a JOINER drops its first K START datagrams (type 8: only its START confirms), direct mode
  { static int k = -2, cnt; if (k == -2) { const char* e = getenv("NP4_DROP_START_ACKS"); k = e ? atoi(e) : 0; }
    if (k > 0 && cnt < k && n >= 16 && ((const u8*)buf)[5] == 8) { cnt++; fprintf(stderr, "[mock] TEST HOOK: dropped START confirm %d\n", cnt); return (ssize_t)n; } }
  // test hook (peer_ack window slide): NP4_DROP_INPUT_BURST=START:COUNT drops COUNT consecutive INPUT/INPUTN packets (types 9/13) starting at the START-th sent
  { static int start = -2, count = 0, seen = 0, dropped = 0;
    if (start == -2) { const char* e = getenv("NP4_DROP_INPUT_BURST"); if (!e || sscanf(e, "%d:%d", &start, &count) != 2) { start = -1; count = 0; } }
    if (start >= 0 && n >= 16 && (((const u8*)buf)[5] == 9 || ((const u8*)buf)[5] == 13)) {
      seen++;
      if (seen >= start && dropped < count) {
        dropped++;
        if (dropped == 1 || dropped == count) fprintf(stderr, "[mock] TEST HOOK: dropped INPUT/INPUTN burst %d/%d (seen %d)\n", dropped, count, seen);
        return (ssize_t)n;
      }
    }
  }
  return __real_sendto(fd, buf, n, flags, to, tl);
}
size_t __real_npnet_wrap(const u8* plain, size_t n, u8* out, size_t cap);
size_t __wrap_npnet_wrap(const u8* plain, size_t n, u8* out, size_t cap) { trace_line('P', plain, n); return __real_npnet_wrap(plain, n, out, cap); }

// ---- the mock game
typedef struct { u64 field; u64 acc[4]; u64 mix; u64 card_h; s64 rtc; u64 present_bits; } Game;
static Game G;
static u64 fnv(const void* d, size_t n, u64 h) { const u8* b = d; for (size_t i = 0; i < n; i++) h = (h ^ b[i]) * 1099511628211ull; return h; }
static u64 game_hash(void) { const u64 h = fnv(&G, sizeof G, 1469598103934665603ull); return h ? h : 1; }
static u64 rotl(u64 x, int r) { return (x << r) | (x >> (64 - r)); }
static void game_step(u64 field) {
  for (int c = 0; c < 4; c++) {
    u32 hi, lo; int pr; np_pad(c, &hi, &lo, &pr);
    G.acc[c] = (G.acc[c] ^ hi) * 0x100000001B3ull + lo + (u64)pr * 0x9E37u + field;
    G.mix = rotl(G.mix, 7) ^ (G.acc[c] * (u64)(c + 3));
    G.present_bits = (G.present_bits << 1 | (u64)(pr != 0)) ^ (G.present_bits >> 60);
  }
  G.mix ^= np_modes();
  G.field = field + 1;
}
static u64 mix64(u64 x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33; return x; }
// this device's pad k at field f: buttons change every 3..6 fields, sticks drift; never 0 (bit 0x0080 of the button word set,
// as the EE host does), so "present" survives the v1 encoding
static void local_pad(u64 seed, u64 f, int k, u32* hi, u32* lo) {
  const u64 r = mix64(seed * 0x9E3779B97F4A7C15ull ^ (f / (u64)(3 + k)) * 0xD1B54A32D192ED03ull ^ (u64)k << 56);
  const u32 buttons = (u32)(r & 0x0F7Fu) | 0x0080u;
  *hi = (buttons << 16) | (u32)((r >> 16) & 0xFFFFu); *lo = 0x80800000u | (u32)((r >> 32) & 0xFFFFu);
}
static int save_state(const char* path) { FILE* f = fopen(path, "wb"); if (!f) return 0; const int ok = fwrite(&G, sizeof G, 1, f) == 1; return fclose(f) == 0 && ok; }
static int load_state(const char* path) { FILE* f = fopen(path, "rb"); if (!f) return 0; Game g; const int ok = fread(&g, sizeof g, 1, f) == 1; fclose(f); if (ok) G = g; return ok; }

static volatile sig_atomic_t quit;
static void on_sig(int s) { (void)s; quit = 1; }
static u64 mono_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (u64)t.tv_sec * 1000000u + (u64)t.tv_nsec / 1000u; }

int main(int argc, char** argv) {
  u64 fields = 600, seed = 1, desync_at = 0, leave_at = 0; int ports = 1, pace_us = 0, quiet = 0; const char* tag = "peer";
  setvbuf(stdout, NULL, _IOLBF, 0);
  { const char* t = getenv("NP_TRACE"); if (t && *t) { trace_f = fopen(t, "w"); if (trace_f) setvbuf(trace_f, NULL, _IOFBF, 1 << 16); } }
  for (int i = 1; i < argc; i++) {
    const char* a = argv[i];
    if (!strcmp(a, "--fields") && i + 1 < argc) fields = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--seed") && i + 1 < argc) seed = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--ports") && i + 1 < argc) ports = atoi(argv[++i]);
    else if (!strcmp(a, "--pace-us") && i + 1 < argc) pace_us = atoi(argv[++i]);
    else if (!strcmp(a, "--desync-at") && i + 1 < argc) desync_at = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--leave-at") && i + 1 < argc) leave_at = strtoull(argv[++i], NULL, 10);
    else if (!strcmp(a, "--tag") && i + 1 < argc) tag = argv[++i];
    else if (!strcmp(a, "--quiet")) quiet = 1;
    else if (!np_parse_arg(argc, argv, &i)) { fprintf(stderr, "np_mock: unknown argument %s\n", a); return 2; }
  }
  if (ports < 1) ports = 1; if (ports > 4) ports = 4;
  signal(SIGINT, on_sig); signal(SIGTERM, on_sig);
  NpIdentity id; memset(&id, 0, sizeof id); memcpy(id.game_id, "MOCK01", 6); snprintf(id.core_version, sizeof id.core_version, "mock-core-1");
  snprintf(id.host_build, sizeof id.host_build, "np_mock"); id.settings_fp = 0x5eed5eed; id.ram_size = sizeof(Game);
  // our own card: different on every device; the session must play on the host's (the joiner's start state hashes it)
  u32 card_size = 8192; u8* own = malloc(card_size); for (u32 i = 0; i < card_size; i++) own[i] = (u8)(mix64(seed * 7919 + i / 64) >> (i % 8 * 8));
  u8* card = own; s64 rtc = 1000 + (s64)seed;
#ifdef NP_NPEER_API
  if (!getenv("NP_MOCK_NO_CONTRACT")) np_npeer_caller_ready();   // this mock saves at the boundary and comes back with the same field
#endif
  if (!np_start(&id, &rtc, &card, &card_size, 1, 0x5u, &quit)) { printf("MOCK RESULT %s start-failed\n", tag); return 3; }
  { const char* e = getenv("NP4_POST_START_STALL_MS"); if (e && atoi(e) > 0) usleep((useconds_t)atoi(e) * 1000u); }   // test hook: a core that spends seconds loading after np_start returns
  { const char* e = getenv("NP4_DIE_AFTER_START_MS"); if (e && atoi(e) > 0) { usleep((useconds_t)atoi(e) * 1000u); fprintf(stderr, "[mock] TEST HOOK: process dies %s ms after np_start (no BYE)\n", e); _exit(7); } }   // test hook: a peer that dies while its core boots
  memset(&G, 0, sizeof G); G.card_h = fnv(card, card_size, 1469598103934665603ull); G.rtc = rtc;
  if (!quiet) fprintf(stderr, "[mock] %s: card %016llx rtc %lld\n", tag, (unsigned long long)G.card_h, (long long)rtc);
  const int he = np_hash_every() > 0 ? np_hash_every() : 60;
  u64 f = 0, resyncs = 0, steps = 0; int rc = NP_RUN; const u64 t_start = mono_us(); u64 next_due = t_start;
  char spath[512]; snprintf(spath, sizeof spath, "/tmp/np_mock-%d.state", (int)getpid());
  while (f < fields && !quit) {
    if (leave_at && f == leave_at) { printf("MOCK RESULT %s left-at %llu\n", tag, (unsigned long long)f); np_close(); free(own); return 0; }
    u32 hi[4], lo[4]; int present[4];
    for (int k = 0; k < 4; k++) { local_pad(seed, f, k, &hi[k], &lo[k]); present[k] = k < ports; }
    if (desync_at && f == desync_at) { G.mix ^= 0xDEADBEEFull; desync_at = 0; fprintf(stderr, "[mock] %s: TEST forced desync at field %llu\n", tag, (unsigned long long)f); }
    const u64 h = f % (u64)he == 0 ? game_hash() : 0;
#ifdef NP_NPEER_API
    if (h && np_snapshot_due(f)) np_snapshot_offer(f, (const uint8_t*)&G, sizeof G);
#endif
    char path[512] = "";
    rc = np_field(f, hi, lo, present, 0x5u, h, &quit, path, sizeof path);
    if (rc == NP_RESYNC) {
      if (!path[0]) {   // host: the state of this boundary is wanted; save it now and come back with the same field
        if (!save_state(spath)) { fprintf(stderr, "[mock] cannot save %s\n", spath); break; }
        np_offer_state(spath); continue;
      }
      if (!load_state(path)) { fprintf(stderr, "[mock] cannot load %s\n", path); break; }
      if (strcmp(path, spath)) unlink(path);
      np_state_loaded(); resyncs++; f = G.field; next_due = mono_us();   // pacing restarts after a load (a rejoin waits seconds)
      fprintf(stderr, "[mock] %s: state loaded, continuing at field %llu (hash %016llx)\n", tag, (unsigned long long)f, (unsigned long long)game_hash());
      continue;
    }
    if (rc != NP_RUN) break;
    game_step(f); f++; steps++;
    if (pace_us) { next_due += (u64)pace_us; const u64 now = mono_us(); if (next_due > now) usleep((useconds_t)(next_due - now)); else if (now - next_due > 20000) next_due = now; }   // more than 20 ms behind (a stall): restart the schedule, do not race to catch up
  }
  const double secs = (double)(mono_us() - t_start) / 1e6;
  char st[300]; np_status(st, sizeof st);
  printf("MOCK END %s field %llu hash %016llx resyncs %llu steps %llu rc %d secs %.2f\n", tag, (unsigned long long)f, (unsigned long long)game_hash(), (unsigned long long)resyncs, (unsigned long long)steps, rc, secs);
  printf("MOCK STATUS %s %s\n", tag, st);
#ifdef NP_NPEER_API
  { NpStats s; np_stats(&s); printf("MOCK STATS %s peers %d slot %d slots %d", tag, s.peers, s.slot, s.slot_count);
    for (int p = 0; p < s.slot_count && p < 4; p++) printf(" [%d %s %s %.1fms]", p, s.peer_names[p], s.peer_states[p], s.peer_ping_ms[p]); printf("\n"); }
#endif
  np_close(); unlink(spath); free(own); if (card != own) free(card);
  if (trace_f) fclose(trace_f);
  return rc == NP_END && f < fields ? 1 : 0;
}
```

**Listado — 4. games/SLPS25499/quick-versus/make-start.sh — Estado inicial desde el arranque** (Bash · 20 líneas)

```bash
#!/usr/bin/env bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# Rebuilds the Yu Yu Hakusho Forever Quick Match start state (2.4, copy of games/SLES55605/quick-versus/make-start.sh): boots the user's disc with the
# bundled save, drives the menus with charselect.input (port 1 only: Taiman Shoubu > 2-nin de sanka) to the character select with
# "1P" and "2P" both in, nobody picked, and saves an NPS2 state there. Unlike UN5, port 1 alone chooses the 2-player mode, so there is no second pad
# script (the Super DBZ form).
# RE-RUN AFTER ANY CHANGE to the machine layout (Ps2Machine / Ps2Iop / GS / VU1 / IPU structs), the IOP core or the lift (2.2: the core WILL change when the
# character-layer fix lands): the host refuses a state whose layout, ELF or lift differs; Quick Match then falls back to the disc boot with the bundled card
# (loud message) and netplay refuses to start.
# usage: make-start.sh HOST CORE ISO [OUT_DIR]      env QV_AT / QV_FRAMES override the save frame (see README.txt)
set -euo pipefail
D=$(cd "$(dirname "$0")" && pwd); H=$1; C=$2; I=$3; O=${4:-$D}
AT=${QV_AT:-$(cat "$D/save-frame.txt")}; FR=${QV_FRAMES:-$((AT + 10))}
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
"$H" --iso "$I" --core "$C" --memcard "$T/card" --memcard-seed "$D/memcard/BISLPS-25499-sys" --pad-script "$D/charselect.input" \
     --frames "$FR" --save-state "$O/start.nps2" --save-state-at "$AT" ${QV_EXTRA:-} 2>&1 | grep -E "state saved|cannot|HALT|refus" || true
[ -s "$O/start.nps2" ] || { echo "make-start.sh: no state written" >&2; exit 1; }
# shipped copy: same header, body recompressed at zstd -19 --long (the host decompresses any zstd frame)
head -c 144 "$O/start.nps2" > "$T/h"; tail -c +145 "$O/start.nps2" | zstd -q -d -c | zstd -q -19 --long=27 -c > "$T/b"; cat "$T/h" "$T/b" > "$O/start.nps2"
sha256sum "$O/start.nps2"
```

**Listado — 5. games/SLPS25499/quick-versus/charselect.input — El script de mando que ejecuta** (Text · 35 líneas)

```text
# YYH (SLPS25499) 2P path: owner save, title > continue, Mode Select > Gachinko Fight (5200) > Taiman (5850) > DOWN to 2-nin de sanka (6050) > CIRCLE (6100), announcer skip (6350; the select opens before 6600, so no later press), then hands off: character select with 1P and 2P, nobody picked
# START through logos / opening (2300..3200), title: DOWN to つづきから (3500), CIRCLE (3600), then CIRCLE through notices
0 ffff
600 ffdf
606 ffff
900 ffdf
906 ffff
1200 ffdf
1206 ffff
2300 f7ff
2306 ffff
2600 f7ff
2606 ffff
2900 f7ff
2906 ffff
3200 f7ff
3206 ffff
3500 bfff
3506 ffff
3600 ffdf
3606 ffff
4300 ffdf
4306 ffff
5100 bfff
5106 ffff
5200 ffdf
5206 ffff
5850 ffdf
5856 ffff
6050 bfff
6056 ffff
6100 ffdf
6106 ffff
6350 ffdf
6356 ffff
```

**Listado — 6. tools/ttt/qm_pair.py — Empaquetar los estados de cada puesto en un solo archivo inicial** (Python 3 · 50 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""Build a PSP Quick Match startup bundle from same-field native console states.

Legacy usage (byte-identical NQMPAIR1): qm_pair.py HOST JOIN OUT.sgs
Multi-seat usage: qm_pair.py HOST JOIN1 JOIN2 [JOIN3 ... JOIN7] OUT.sgs

States must come from one connected ad-hoc session, captured at the same field
using the existing Tag Team procedure. File order is negotiated network slot
order. The tool packages bytes; a bundle alone does not verify multiplayer.

NQMPAIR1 stays: magic8 | zlenA:u32 | zlenB:u32 | rawA:u64 | rawB:u64 | zA | zB.
NQMSEAT1: magic8 | count:u32 | reserved:u32=0 |
          count * (zlen:u32, reserved:u32=0, raw:u64) | compressed sections.
All integers are little-endian; all mip/texture rules are unrelated to states.
"""
import struct
import subprocess
import sys
from pathlib import Path

def build_bundle(states):
    if not 2 <= len(states) <= 8:
        raise ValueError("A PSP startup bundle needs 2..8 console states")
    raw = [Path(p).read_bytes() for p in states]
    if any(not b or len(b) > 1 << 30 for b in raw):
        raise ValueError("Each console state must contain 1..1GiB of data")
    compressed = [subprocess.run(['zstd', '-19', '-q', '-c', str(p)],
                                check=True, capture_output=True).stdout for p in states]
    if any(Path(path).read_bytes() != body for path, body in zip(states, raw)):
        raise ValueError("A console state changed during compression; capture and seal states first")
    if len(states) == 2:
        a, b = raw; za, zb = compressed
        return b'NQMPAIR1' + struct.pack('<IIQQ', len(za), len(zb), len(a), len(b)) + za + zb
    directory = b''.join(struct.pack('<IIQ', len(z), 0, len(b)) for b, z in zip(raw, compressed))
    return b'NQMSEAT1' + struct.pack('<II', len(states), 0) + directory + b''.join(compressed)

def main(argv):
    if not 3 <= len(argv) <= 9:
        raise SystemExit("usage: qm_pair.py HOST JOIN [JOIN2 ... JOIN7] OUT.sgs")
    *states, destination = map(Path, argv)
    result = build_bundle(states)
    destination.write_bytes(result)
    print(f'{destination}: {len(states)} native console states, {len(result)} bytes, {result[:8].decode()}')

if __name__ == '__main__':
    main(sys.argv[1:])
```

**Listado — 7. host-n6/nimbushost_ps2_np.c lines 338–355 — La regla de victoria de un juego** (C · 18 líneas)

```c
/* Yu Yu Hakusho Forever (2.4, SLPS25499): a Taiman Shoubu fight is one round with several downs (health empties, a count, the fighter may get up with health
 * refilled); it ends when a fighter stays down. u32 at 0x0061ce08 = 0 from boot (also in the quick-versus start state) and through the fight, including the
 * downs a fighter gets up from; 1 from the fight's end through the result and the post-battle menu; 0 again in the next fight. The per-side records are 0xB0
 * apart: f32 health fraction (1.0 full) at 0x001a17c8 (side 0 = port 1, the host) and 0x001a1878 (side 1 = port 2); at the end the loser's is 0.0. The word next
 * to the flag (0x0061ce0c) names the winning CHARACTER, not the side, so it is not used: a mirror match would be undecidable. Found by RAM diffs
 * (tools/nimbus-lifter-ps2/nps2find.py) of a port-1-attacks fight, a port-2-attacks fight and the port-1 fight with the characters swapped, all from the quick-versus
 * state. With the provided save the timer is infinity, so there is no time-up; both or neither health at 0.0 names nobody. */
#define YYH_OVER_ADDR 0x0061ce08u
#define YYH_HEALTH_SIDE0_ADDR 0x001a17c8u
#define YYH_HEALTH_SIDE1_ADDR 0x001a1878u
static int yyh_outcome_poll(Ps2Machine* m) {
  uint32_t o; float h[2]; memcpy(&o, m->M + YYH_OVER_ADDR, 4); memcpy(&h[0], m->M + YYH_HEALTH_SIDE0_ADDR, 4); memcpy(&h[1], m->M + YYH_HEALTH_SIDE1_ADDR, 4);
  if (!oc_armed) { oc_prev[0] = o; oc_armed = 1; return 0; }
  const uint32_t prev = oc_prev[0]; oc_prev[0] = o;
  if (prev != 0 || o != 1) return 0;   /* only 0 -> 1 is a fight end */
  if ((h[0] == 0.0f) == (h[1] == 0.0f)) { fprintf(stderr, "[netplay] fight ended with health %.3f / %.3f: no winner to report\n", h[0], h[1]); return 0; }
  return h[1] == 0.0f ? 1 : 2;
}
```

**Listado — 8. host-n6/nimbushost-agb-native.c (TriBA) lines 699–790 — El adaptador de rollback de GBA** (C · 92 líneas)

```c
// ---- GBA rollback adapter (fast in-memory slots + zstd NAGP desync export/import)
typedef struct AgbOutcomeSnap {
  Outcome outcome;
  OutcomeBdbe obdbe;
  OutcomeSaba osaba;
} AgbOutcomeSnap;
typedef struct AgbOutcomeFrame {
  int32_t frame;
  unsigned winner;
  uint64_t rel_field;
  uint64_t hash;
} AgbOutcomeFrame;
typedef struct AgbRbCtx {
  NimbusAgbMachine** machines;
  NimbusAgbPair* pair;
  NimbusAgbMachine* viewed;
  Capture* cap;
  int link, ck_every, nslots, faulted;
  size_t slot_cap, full_cap;
  uint8_t** slots;
  size_t* slot_n;
  uint8_t* scratch;
  AgbOutcomeSnap* outcome_snaps;
  AgbOutcomeFrame* outcome_ring;
} AgbRbCtx;
static uint64_t agb_rb_save(void* u, int32_t frame, int slot) {
  AgbRbCtx* c = u;
  if (slot < 0 || slot >= c->nslots) return 0;
  c->slot_n[slot] = nimbus_agb_link_snap_save_fast(c->machines, (unsigned)c->link, c->pair, c->slots[slot], c->slot_cap);
  if (!c->slot_n[slot]) { fprintf(stderr, "[rb] fast save failed at frame %d slot %d\n", frame, slot); c->faulted = 1; return 0; }
  if (c->outcome_snaps) {
    c->outcome_snaps[slot].outcome = outcome;
    c->outcome_snaps[slot].obdbe = obdbe;
    c->outcome_snaps[slot].osaba = osaba;
  }
  return (c->ck_every > 0 && frame % c->ck_every == 0) ? nimbus_agb_link_fast_digest(c->machines, (unsigned)c->link) : 0;
}
static void agb_rb_load(void* u, int32_t frame, int slot) {
  AgbRbCtx* c = u; (void)frame;
  if (slot < 0 || slot >= c->nslots || !c->slot_n[slot]) { c->faulted = 1; return; }
  if (!nimbus_agb_link_snap_load_fast(c->machines, (unsigned)c->link, c->pair, c->slots[slot], c->slot_n[slot])) {
    fprintf(stderr, "[rb] fast load failed at frame %d slot %d\n", frame, slot); c->faulted = 1; return;
  }
  if (c->outcome_snaps) {
    const uint64_t keep_end = outcome.end_at;
    outcome = c->outcome_snaps[slot].outcome;
    outcome.end_at = keep_end;
    obdbe = c->outcome_snaps[slot].obdbe;
    osaba = c->outcome_snaps[slot].osaba;
  }
  if (c->cap) { c->cap->open = 0; c->cap->frame_lines = 0; c->cap->frame_bad = 0; c->cap->have_memory = 0; }
  audio_xfade_rem = 64;
}
/* SABA: the cycle of console m's next VBlank edge (line 160), from its LCD's own position. A linked pair is run to that edge and
 * no further, as a single console stops there (nimbus_agb_machine_run_frame): the frame's samples (RAM dumps, digests, state saves,
 * rollback snapshots) are taken at the edge instead of up to 70,224 cycles past it, after the game's VBlank handler has already run.
 * Keys already apply at the edge (line_edges), so play is unchanged; what changes is where a linked frame is sampled. 0 when the edge
 * is not ahead of the console (its devices advance lazily): the caller then keeps its fixed step. */
static uint64_t pair_vblank_edge(NimbusAgbMachine* m) {
  const NimbusGbaLcd* l = &nimbus_agb_machine_mmio(m)->lcd;
  const uint64_t line_start = l->next - (l->hblank ? NIMBUS_GBA_LINE_CLOCKS : NIMBUS_GBA_HBLANK_START);
  unsigned lines = (160u + 228u - l->line) % 228u; if (!lines) lines = 228;
  const uint64_t edge = line_start + (uint64_t)lines * NIMBUS_GBA_LINE_CLOCKS;
  return edge > nimbus_agb_machine_cycles(m) ? edge : 0;
}
static uint64_t pair_until(NimbusAgbMachine* m, uint64_t hi) { const uint64_t e = pair_vblank_edge(m); return e && e < hi + 70224 ? e : hi + 70224; }
static void agb_rb_advance(void* u, const uint8_t* in, int32_t frame, int resim) {
  AgbRbCtx* c = u;
  if (c->faulted) return;
  for (int k = 0; k < c->link; k++) {
    const uint16_t keys = (uint16_t)(((unsigned)in[2 * k] | ((unsigned)in[2 * k + 1] << 8)) & 0x3ffu);
    nimbus_agb_machine_keys(c->machines[k], keys, 0);
  }
  g_resim = resim;
  const uint64_t before = nimbus_agb_machine_frames(c->machines[0]); unsigned guard = 0;
  while (nimbus_agb_machine_frames(c->machines[0]) == before) {
    uint64_t hi = 0;
    for (int k = 0; k < c->link; k++) { const uint64_t x = nimbus_agb_machine_cycles(c->machines[k]); if (x > hi) hi = x; }
    if (!nimbus_agb_pair_run(c->pair, pair_until(c->machines[0], hi))) { c->faulted = 1; break; }
    if (++guard > 64) { fprintf(stderr, "[rb] console 0 made no frame progress\n"); c->faulted = 1; break; }
  }
  g_resim = 0;
  if (!c->faulted && c->outcome_ring && frame >= 0) {
    const uint64_t rel_f = (uint64_t)frame + 1ull;
    const unsigned w = outcome_poll(c->machines[0], rel_f);
    AgbOutcomeFrame* of = &c->outcome_ring[(uint32_t)frame & (RB_RING - 1)];
    of->frame = frame;
    of->winner = w;
    of->rel_field = rel_f;
    of->hash = w ? pair_hash(c->machines) : 0;
  }
}
```

**Listado — 9. host-n6/nimbushost-agb-native.c (TriBA) lines 834–840 — Retardo de entrada a partir del tiempo de ida y vuelta** (C · 7 líneas)

```c
static int agb_rb_pick_delay(double rtt_ms) {
  if (rtt_ms < 0) return 2;
  if (rtt_ms < 35.0) return 1;
  if (rtt_ms < 85.0) return 2;
  if (rtt_ms < 130.0) return 3;
  return 4;
}
```

---

<!-- Capítulo 9: Publicar sin romper los juegos anteriores -->

*Capítulo 9 · Publicación*

# Publicar sin romper los juegos anteriores

Añadir el decimoséptimo juego es fácil de hacer mal. Una regla escrita para el juego nuevo puede cerrar en silencio cuatro de los anteriores, una tabla puede olvidar al recién llegado o una corrección urgente puede llevar un binario compilado antes de la corrección. Este capítulo explica cómo añadimos un juego sin mover ninguno de los ya publicados. Eso significa registrar el juego en un solo commit, mantener su comportamiento detrás de su propio id y demostrar, jugándolos, que los juegos anteriores no cambian. Después viene una cadena de publicación que rechaza todo lo que no pueda vincular al código fuente congelado, y actualizaciones que conservan las partidas guardadas de cada jugador.

Registro · Aislamiento · Compuertas · Actualizaciones que conservan las partidas · Medido desde el código · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## La regla: un juego nuevo no mueve ninguno anterior

La referencia no es una grabación ni un conjunto de pruebas. Es la propia última versión publicada. Después de cualquier cambio en código que ejecutan los juegos publicados, esos juegos se inician desde el lanzador real, con sus paquetes HD enlazados, y deben comportarse exactamente igual que en la compilación publicada. Todo lo que hay en este capítulo existe para que esa comprobación sea pequeña y para que se supere.

*Figura 1 — Los seis pasos que llevan un núcleo que combate a una versión publicada sin romper los juegos ya publicados.*

> Etiquetas del diagrama: DE UN NÚCLEO QUE COMBATE A UNA VERSIÓN QUE NO ROMPE NADA · 01 · REGISTRAR · Cada tabla, un · commit, comprobador · 02 · AISLAR · Lo nuevo, solo tras · el id de su juego · 03 · JUGAR LOS VIEJOS · Juegos publicados · por el lanzador real · 04 · CONGELAR · Un árbol congelado, · entradas fijadas · 05 · COMPUERTAS · Fuente, registro y · cada paquete · 06 · ACTUALIZAR · Se instala encima; · conserva partidas · Solo el propietario decide qué es una compuerta o concede una excepción. Una línea de trabajo nunca afloja una comprobación para pasarla.

*Sección 02 · Cada tabla, una vez*

## Registro en un solo commit

Un juego no se añade con una sola lista. Su id aparece en el lanzador, los hosts, el renderizador, el bootstrap y el empaquetador de cada plataforma, las tablas de publicación y muchas pruebas. La forma de encontrar cada punto es siempre la misma: **`git grep` del juego anterior de la misma consola**; añade el juego nuevo a cada archivo que lo nombre, en un solo commit, y después ejecuta el comprobador.

### Medido: dónde se nombra Yu Yu Hakusho Forever en el árbol

| Área | Archivos | Qué vive ahí |
|---|---|---|
| **renderizador** | 38 | Conjuntos de arranque y filas rápidas, la lista de solo precarga, el registro de precompilación, el mapa de entradas, los registros de primera apertura y de arranque, las tablas de la compuerta de tirones |
| **plataforma** | 30 | Android: almacén del runtime, escena del lanzador, lista de aceptación, opciones de compilación, empaquetador. Windows: bootstrap, tabla de juegos, compatibilidad, empaquetador. Linux: bootstrap, almacén del runtime, registro de compatibilidad. Compartido: identidad del disco, tickets de publicación, lista de partidas guardadas permitidas |
| **lanzador** | 19 | Tabla de juegos, ranuras y puestos, ids de Quick Match, arte de las tarjetas, bóveda de partidas guardadas, más nueve pruebas del lanzador |
| **juegos** | 7 | La carpeta propia del juego (entorno, configuración del host, notas de ingreso, cinemáticas, Quick Match) y la lista de partidas guardadas provistas |
| **host** | 5 | Host de PS2, código de enlace gráfico, reglas de netplay, ingreso del disco, una prueba de mando |
| **runtime** | 3 | La capa de sistema de PS2, E/S y filas de la unidad vectorial para este juego |
| **paquete** | 1 | El empaquetador de Linux |

104 archivos en total, contados con `git grep -l SLPS25499`. El juego de PS2 anterior, Ultimate Ninja 5, tiene casi los mismos recuentos en las mismas áreas, y esa es la idea: la lista de puntos es la lista del juego anterior.

> **Ejemplo resuelto: el commit de registro**
>
> "Register Yu Yu Hakusho Forever across Nimbus launchers and packages" tocó 59 archivos (+366 / −136): lanzador 13 y sus pruebas 11, Android 14, Windows 8, componentes 3, Linux 2, compartido 1, host 2, renderizador 3, empaquetador 1, juegos 1. Una fila de Windows empezó como "unqualified" hasta tener su propia prueba. Commits posteriores añadieron el registro de primera apertura y los conjuntos de arranque, los hashes de núcleo aprobados, la fila de compatibilidad de Linux y la fila de la tabla de tirones. El commit de Bleach (44 archivos) indicaba en su mensaje qué había ejecutado ("hashes de las diez tarjetas anteriores sin cambios") y qué no existía todavía.

*Sección 03 · Pregúntale a una herramienta*

## Los comprobadores de registro

Cada consola tiene un comprobador que recorre cada punto de registro e imprime una fila por punto: **DONE** (encontrado, o un comando se superó), **WAIT** (necesita un módulo compilado u otro paso), **OPEN** o **SKIP**. Cualquier fila OPEN lo hace fallar.

**PS2: check_ps2_game.sh ID.** Filas para el lanzador, las partidas guardadas, los hosts, los alias de ticket, el empaquetado, Android, Linux y Windows, la compuerta del HUD, los hashes de núcleo, el renderizador y el lifter. Con `--functional` ejecuta siete comprobaciones reales: la sonda del lanzador bajo sanitizadores de direcciones y de comportamiento indefinido, la prueba de identidad del host, el alias de ticket en tres idiomas, las pruebas de auditoría, las filas del paquete de Windows y una comprobación de disco gemelo sobre un prefijo de disco real. El comprobador tiene su propia prueba. Se reproduce en la Sección 12.

**PSP: check_psp_game.sh ID.** Empieza por los diez puntos fijados en el código más arriesgados y sigue con la ruta de lanzamiento. Una fila sigue OPEN mientras siga presente una antigua cadena de rechazo, y las listas de aceptación se comprueban en positivo. Las filas de coherencia comprueban que un juego que la interfaz puede mostrar también tenga una ruta de lanzamiento. Ten en cuenta que la propia lista de ids del comprobador es también un punto de registro.

*Sección 04 · Contención*

## Mantén el comportamiento nuevo detrás del id del juego nuevo

Un juego nuevo siempre necesita algo que los anteriores no necesitaban: una llamada al sistema, un comportamiento del renderizador, un modelo de temporización. La regla es que los juegos anteriores nunca pasen por ahí. Cada patrón de abajo aparece en el código final:

| Patrón | En el código |
|---|---|
| **Una tabla ligada a un solo juego** | La máquina de PSP enlaza la tabla de llamadas al sistema de Bleach solo cuando el id del juego es Bleach; "todos los demás juegos de PSP enlazan exactamente igual que en 2.2.1/2.2.2" (se reproduce en la Sección 12) |
| **Filas del renderizador por juego** | La regla de stencil de PS2 y las banderas de comportamiento son tablas indexadas por id de juego; un juego sin fila no recibe ningún comportamiento nuevo (se reproduce en la Sección 12) |
| **Tablas del host por juego** | Filas de PS2 para el colector, la E/S, el DMA y el modo de coma flotante de VU0; "un juego sin fila ejecuta exactamente el colector 2.0" |
| **Sus propias filas rápidas, su propia huella** | Las filas de Yu Yu Hakusho viven en su propia cabecera, con hash bajo su propia clave, así que el registro de arranque de cada uno de los demás juegos sigue idéntico byte a byte |
| **Una lista explícita** | La lista de solo precarga: solo los juegos que figuran en ella toman la ruta de precarga del paquete completo; un juego se añade solo con la palabra del propietario (se reproduce en la Sección 12) |
| **Un registro que ningún juego publicado escribe** | La FIFO de memoria del DMA solo está activa mientras un registro de modo contiene un valor que ningún juego de PS2 publicado escribe nunca |
| **Filas para puestos y ranuras** | El número de puestos y las ranuras de archivo son filas de tabla en el lanzador, no ramas en el código |

Cuando un cambio de verdad tiene que ser compartido, se deja por escrito con el archivo, lo que cambió y por qué los juegos publicados siguen por la misma ruta; después se juegan los juegos publicados para demostrarlo.

*Sección 05 · Evidencia*

## Demostrar que los juegos publicados no cambian

**La prueba: jugarlos.** Los juegos publicados de la misma consola se inician desde el lanzador real, con los paquetes enlazados, en la pantalla real y en una consola portátil real, y se comparan con la versión publicada. Los arranques directos del host, los scripts y los logs son comprobaciones rápidas, nunca la prueba.

**La comprobación rápida: digests.** `anchors.sh` vuelve a ejecutar anclas de regresión para cuatro juegos de PSP y dos de PS2, y compara digests de RAM, series de digests, recuentos de traps y hashes de estados iniciales con referencias grabadas; imprime `equal` o `different` por elemento. Es una comprobación de desarrollo que se ejecuta tras cada edición compartida del lifter, el runtime o el host, no una prueba.

**Huellas que no pueden moverse.** Cuando Yu Yu Hakusho recibió sus propias filas, el commit dejó constancia de que todas las claves existentes seguían idénticas byte a byte y de que editar las filas solo cambia la clave de ese juego. La herramienta de huellas elimina los empalmes marcados para que eso se cumpla.

**La compuerta deja a los recién llegados sin excepciones.** Las excepciones que el propietario mantiene para los juegos anteriores nunca cubren un juego nuevo: la compuerta rechaza las filas sobre el juego nuevo aunque exista una excepción.

*Sección 06 · Un solo comando*

## La cadena de publicación

Una publicación es un solo comando que ejecuta una cadena fija y, en lugar de adivinar, se detiene con la pregunta para el propietario. Nunca registra una excepción por su cuenta, rechaza una compuerta de desarrollo para una versión final, y un ensayo nunca puede reanudarse como versión final. Cada paso de compilación borra primero sus salidas, exige el código de salida 0 y todas las salidas presentes, y las elimina ante cualquier fallo.

| Paso | Qué rechaza |
|---|---|
| **Comprobaciones de base y previas a la congelación** | Una versión construida sobre algo que no sea la última base publicada; un archivo fuente modificado que no compila; entradas temporales más nuevas que la última congelación |
| **Comprobación previa** | Máquinas, herramientas o espacio libre que faltan; un código de versión o una tabla que no encaja |
| **Núcleos finales** | PGO y BOLT sin las palabras del propietario que declaran congelada la arquitectura |
| **Congelación** | Un script de congelación distinto del fijado por el commit de producto; una entrada que falta en la lista fijada o que no coincide con su hash |
| **Compuerta del código fuente** | Cualquier resultado que no sea PASS o PASS con las excepciones del propietario |
| **Hosts y renderizadores** | Un host que lleva una ruta de la máquina de compilación; un renderizador que no es la compilación final, que todavía dice "staged dev build" o que tiene la huella de arranque equivocada |
| **Comprobación de la preparación** | Cualquier entrada preparada que no sea ni idéntica byte a byte a la última versión final ni una salida registrada de esta congelación |
| **Empaquetado** | Un lanzador, bootstrap o componente que no sea la compilación registrada; cualquier entrada que falte (no se empaqueta nada) |
| **Firma** | Un certificado que no sea el de publicación ("would not install as an update"), o un nombre o código de paquete equivocado |
| **Compuertas, pruebas, compuertas finales, expedientes** | Cualquier fila en rojo; un archivo firmado cuyo hash cambió después de firmarlo |

*Sección 07 · Fallar cerrado*

## Las compuertas y las excepciones del propietario

La compuerta lee el árbol congelado, el registro de compilación y cada paquete, y termina en exactamente un veredicto:

| Veredicto | Cuándo |
|---|---|
| **PASS** | Todas las filas se superaron |
| **PASS WITH OWNER EXCEPTIONS** | Solo filas que el propietario exceptuó, con sus propias palabras registradas |
| **WAIVED (owner)** | Se eximió una regla de paridad; nunca es un PASS |
| **INCOMPLETE** | Alguna fila sigue OPEN; una ejecución de desarrollo siempre añade una, así que nunca puede pasar |
| **FAIL** | Cualquier fila fallida |

**Qué comprueba la compuerta del código fuente.** El árbol congelado coincide con su manifiesto. Las correcciones acordadas están presentes según pines de código. Las tablas coinciden entre el lanzador, Android, los empaquetadores y el host. Los textos de términos y de privacidad son reales. Los shaders, las filas y la primera apertura están conectados. No hay perfilado ni intérprete. Los paquetes de texturas vienen de másteres originales. Las partidas guardadas provistas coinciden con sus hashes. Se usa el envío directo tipado, sin decodificadores de FIFO. Los dieciséis juegos aparecen en cada tabla.

**Qué comprueban las compuertas de paquetes.** La identidad de actualización (mismo paquete, código mayor, certificado de publicación). Cada host es igual al host compilado desde esta congelación. Cada archivo es una salida registrada cuyo hash de código fuente es igual al del árbol congelado, por hash y nunca por fecha de archivo. Ninguna cadena privada. Hay pruebas de combate y núcleos PGO+BOLT. Los estados iniciales se crearon desde el arranque con esta compilación.

> **Las excepciones pertenecen al propietario**
>
> Solo el propietario decide qué es una compuerta o concede una excepción, y esta se anota con sus propias palabras registradas, después de la única congelación de la versión candidata. El hash del archivo de decisiones entra en el registro de compilación; si el archivo no coincide, la compuerta no lee ninguna excepción. Las filas sobre un juego nuevo nunca pueden exceptuarse. Una línea de trabajo que quiere aflojar una comprobación se detiene y pregunta.

*Sección 08 · Los datos del jugador*

## Actualizaciones que conservan cada partida guardada

En Android, desinstalar borra los discos, los paquetes de texturas y las partidas guardadas del jugador. Por eso cada versión publicada debe **instalarse como actualización**: el mismo nombre de paquete, un código de versión estrictamente mayor y el mismo certificado de publicación. La compuerta de paquetes comprueba las tres cosas, y el paso de firma rechaza cualquier otro certificado. Una corrección urgente que solo cambia el lanzador o el renderizador pasa por un constructor de actualizaciones auditado que rechaza cualquier otro paquete, un código que no sea mayor o cualquier cambio más allá de lo declarado.

**Dónde viven las partidas guardadas.** - **Linux:** la carpeta de datos del usuario, por juego
- **Windows:** la carpeta local de datos de aplicaciones del usuario
- **Android:** los archivos propios de la app, por juego

Ninguna está dentro de la instalación, así que reemplazar el programa nunca las toca.

**Las partidas guardadas provistas nunca sobrescriben las tuyas.** El modo de un jugador desbloqueado recibe su propia copia de la partida guardada provista, creada una sola vez y solo si no existe ninguna; a partir de ahí conserva su propio progreso. El multijugador recibe cada vez una copia de sesión nueva, y la partida guardada del propio jugador nunca se escribe en netplay. Las partidas guardadas provistas son entradas con hash, y cada paquete debe llevar exactamente esos bytes.

**La configuración se fusiona, no se reemplaza.** Una actualización añade las claves que falten a un perfil existente de configuración en línea en lugar de reemplazarlo, así que las elecciones del jugador sobreviven.

**Estados de esta compilación.** Cada estado inicial empaquetado necesita un registro de creación que muestre que se creó desde el arranque con el host y el núcleo de esta versión. Un estado traído de una compilación anterior solo se permite con la palabra del propietario, y solo cuando el núcleo no ha cambiado.

*Sección 09 · Sin binarios obsoletos*

## Los binarios llevan sus correcciones

Una corrección en el código fuente no significa nada si el binario final se compiló antes que ella. Por eso la cadena vincula cada binario al código fuente congelado **por hash, nunca por fecha**: cada host empaquetado debe ser igual al host compilado desde esta congelación (tras el strip exacto del empaquetador), cada archivo debe ser una salida registrada cuyo hash de código fuente coincida con el árbol congelado, y una lista corta de entradas fijadas debe coincidir exactamente.

> **Por qué es por hash**
>
> Una versión candidata usó un host de GameCube compilado el 7 de noviembre, bibliotecas antiguas de Windows y núcleos de consola portátil anteriores a BOLT, preparados desde carpetas de candidatas más antiguas. Una versión se construyó sobre la candidata de la versión anterior en lugar de sobre sus correcciones urgentes, con hosts reemplazados a mano junto a gemelos obsoletos. Una corrección urgente reutilizó hosts de equipo de escritorio compilados antes de la corrección, lo que movió la identidad de netplay de un juego y rompió el juego en línea. Los tres casos fallan ahora en las compuertas.

*Sección 10 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Una regla compartida cerró cuatro juegos publicados** *(PSP · Gundam, 2.2)* Una barrera de precarga del paquete completo escrita para el juego nuevo cerraba los cuatro juegos de PSP anteriores en su primer fotograma cuando tenían sus paquetes enlazados, y nadie los inició. Ahora la barrera solo se aplica a los juegos de solo precarga.

- **2. Una lista en tres empaquetadores** *(PSP · Gundam, 2.2)* El juego nuevo faltaba en la lista de componentes de sonido de los tres empaquetadores y se detenía al empezar una cinemática. Solo se arregló con una corrección urgente. De ahí el registro a partir de `git grep`, en cada punto.

- **3. Un núcleo que combatía pero no podía arrancar** *(PSP · Bleach, 2.3)* Cinco minutos de combate headless (sin ventana), y nada se lanzaba desde el lanzador, porque el registro nunca empezó. Registra en un solo commit, y pronto.

- **4. "Not registered in table X"** *(2.2)* Ese mensaje detuvo la cadena final una y otra vez. De ahí el comprobador.

- **5. Una congelación ejecutada dos veces** *(2.2)* Un reinicio volvió a ejecutar la congelación y borró 116 excepciones aplicadas, porque una congelación nueva empieza sin ninguna. Una congelación por candidata; las excepciones, después.

- **6. Hashes de paquetes que apuntaban a archivos marcadores** *(PSP · Gundam, 2.2)* Los cinco hashes de texturas de la tabla de publicación apuntaban a marcadores de posición. Ahora los paquetes se sellan y se comprueban por hash.

- **7. La compuerta probó el archivo viejo** *(1.9)* El empaquetado falló y la compuerta dio por bueno el paquete anterior. Ahora los pasos de compilación borran primero las salidas, y la compuerta lee el contenido desde el propio paquete.

- **8. Una versión final sometida a compuerta como ejecución de desarrollo** *(2.1)* Ahora una ejecución de desarrollo siempre deja una fila OPEN, y la cadena rechaza el modo de desarrollo para una versión final.

- **9. Un nombre de usuario dentro de un binario de host** *(ensayo 2.2)* Un host de GBA compilado con información de depuración llevaba el nombre de usuario de la máquina de compilación. Ahora se ejecuta una comprobación de rutas justo después de compilar los hosts (se reproduce en la Sección 12).

- **10. Un disco lleno que seguía diciendo OK** *(2.1)* Una máquina de compilación bajó a 0.2 GB y los renderizadores quedaron truncados mientras la preparación imprimía OK. Mínimos de espacio en la comprobación previa y en cada paso.

- **11. Una cabecera que faltaba arruinó una versión final** *(2.4)* Una cabecera ausente de la lista fijada de congelación detuvo una candidata en los lanzadores de Linux. Demuestra primero que la lista está completa en una copia congelada temporal.

- **12. Un fallo ocultó todas las filas posteriores** *(2.2)* Un paquete al que le faltaba un miembro hizo caer toda la compuerta, así que no se ejecutó ninguna fila posterior. Ahora un miembro que falta es una fila FAIL.

*Sección 11 · Trae tu propia versión*

## Lo que puedes copiar ya mismo

**Registra a partir del juego anterior.** `git grep -l PREVIOUS_ID`, añade el id nuevo a cada archivo, un solo commit, y después un comprobador que recorra cada punto.

**Comportamiento detrás de un id.** Tablas indexadas por id de juego, para que un juego sin fila siga exactamente la ruta antigua.

**Borra primero las salidas.** Cada paso de compilación elimina sus salidas antes de ejecutarse y ante un fallo, así que nada obsoleto puede pasar nunca por nuevo.

**Por hash, nunca por fecha.** Vincula cada binario final al código fuente congelado por hash, y rechaza todo lo que no puedas vincular.

*Sección 12 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Cada listado es un archivo completo de Nimbus tal como lo usan las versiones publicadas, salvo los dos extractos marcados con sus números de línea. Los comentarios que nombraban líneas de trabajo internas, personas, documentos o un nombre de usuario se acortaron; no se cambió ninguna línea de código. Ninguno de estos archivos contiene una clave, un certificado ni una dirección. Las rutas son relativas a la carpeta de herramientas o al árbol de código fuente.

**Listado — 1. tools/ttt/check_ps2_game.sh — El comprobador de registro de PS2** (Bash · 167 líneas)

```bash
#!/bin/bash
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
# check_ps2_game.sh [PS2_ID] [--tree PRODUCT_ROOT] [--functional]: every plumbing site of a PS2 game (1.8 PLUMB, modelled on check_psp_game.sh;
# Per-game constants and launcher limits come from tools/releases/2.3/ps2_games.json; the rows follow the sites Infinite World and Super DBZ went through, plus the rows the twelfth-game checklist
# of the Tenkaichi 3 design programme lists).
# DONE [marker] = a plain grep, DONE [ran] = a command ran and passed (--functional), WAIT = needs a built module / another lane's file (CORE, GS, NET) or a fact that does not exist yet: reported, never counted OPEN here
# (gate22.py source turns every WAIT into an OPEN gate item). OPEN = a site that still lacks the game. Last line: counts. Exit 1 when open>0.
M=$(cd "$(dirname "$0")/../.." && pwd) || exit 2
R=$M/..
P=SLUS21842; FUNC=0; done_n=0; open_n=0; wait_n=0; ran_n=0; skip_n=0
while [ "$#" -gt 0 ]; do
  case "$1" in
    SL[UEP]S[0-9][0-9][0-9][0-9][0-9]) P=$1;;
    --tree) [ "$#" -ge 2 ] && [ -n "$2" ] || { echo 'check_ps2_game: --tree needs a product root' >&2; exit 2; }; R=$2; shift;;
    --functional) FUNC=1;;
    *) echo "check_ps2_game: unknown argument: $1" >&2; exit 2;;
  esac
  shift
done
cd "$R" || exit 2
TAB=${NIMBUS_PS2_GAMES_TABLE:-$M/tools/releases/2.3/ps2_games.json}   # 2.4: a release gate names its own table (gate24 passes tools/releases/2.4/ps2_games.json); default = the 2.3 table, unchanged for the 2.3 / 2.3.5 trees
[ -f "$TAB" ] || { echo "check_ps2_game: no $TAB"; exit 2; }
settings=$(python3 -I - "$TAB" "$P" <<'PY'
import json, os, sys
t = json.load(open(sys.argv[1])); g = t['games'].get(sys.argv[2])
if g is None: print('echo "check_ps2_game: no row for ' + sys.argv[2] + ' in the game table"; exit 2'); sys.exit(0)
c = g['checker']
def q(v): return "'" + str(v).replace("'", "'\\''") + "'"
iso_file = c['iso_file'].replace('$HOME/', os.path.expanduser('~/'), 1) if c['iso_file'].startswith('$HOME/') else c['iso_file']
for k, v in (('ALIAS', c['alias']), ('ELF', c['elf_sha256']), ('ISO', c.get('iso_sha256') or ''), ('PACKHINT', c['pack_hint']), ('CARD', c['card']), ('ENVF', c['env_flag']), ('ISOFILE', iso_file),
             ('IDX', c['index']), ('SLOTD', c['slot_disc']), ('SLOTP', c['slot_pack']), ('SLOTM', c.get('slot_movie', '')), ('BOOTELF', c['boot_elf']), ('SAVEF', c['save_folder']), ('NSLOT', c.get('launcher_nslot', t['launcher_nslot'])), ('NGAMES', c.get('launcher_ngames', t['launcher_ngames']))):
    print('%s=%s' % (k, q(v)))
PY
) || exit 2
eval "$settings"
chk() { local label=$1 file=$2 pat=$3
  if [ -n "$pat" ] && [ -e "$file" ] && grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "$label" "$file"; open_n=$((open_n+1)); fi; }
wt() { local label=$1 file=$2 pat=$3
  if [ -n "$pat" ] && [ -e "$file" ] && grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
fn() { local label=$1; shift
  if [ "$FUNC" != 1 ]; then printf 'SKIP   %-62s (use --functional)\n' "$label"; skip_n=$((skip_n+1)); return; fi
  if "$@" > /tmp/check_ps2_fn.$$ 2>&1; then printf 'DONE   %-62s [ran] %s\n' "$label" "$(tail -1 /tmp/check_ps2_fn.$$ | cut -c1-70)"; done_n=$((done_n+1)); ran_n=$((ran_n+1))
  else printf 'OPEN   %-62s [ran, FAILED] %s\n' "$label" "$(tail -1 /tmp/check_ps2_fn.$$ | cut -c1-70)"; open_n=$((open_n+1)); fi; rm -f /tmp/check_ps2_fn.$$; }
RS=platform/android/app/src/com/nimbus/crossplay/RuntimeStore.java
echo "== $P (PS2) plumbing sites (constants from $TAB)"
chk "L1  launcher games.tsv row"                         launcher/games.tsv "^$P	"
chk "L2a launcher NSLOT $NSLOT"                           launcher/trilogy_mode.inc "^#define NSLOT $NSLOT([[:blank:]]|$)"
chk "L2b launcher slot_def disc row"                     launcher/trilogy_mode.inc "\{\"$P\", SK_DISC,"
chk "L2c launcher slot_def texture row"                  launcher/trilogy_mode.inc "\{\"$P\", SK_TEX,"
if [ -n "$SLOTM" ]; then
  chk "L2d launcher slot_def movie row"                  launcher/trilogy_mode.inc "\{\"$P\", SK_MOV,"
fi
maxg=$(sed -nE 's@^#define MAXG ([1-9][0-9]*)[[:blank:]]*((/\*|//).*)?$@\1@p' launcher/nimbus_launcher.c 2>/dev/null)
if [[ $maxg =~ ^[0-9]+$ ]] && [ "$maxg" -ge "$NGAMES" ]; then
  printf 'DONE   %-62s %s [marker]\n' "L3  launcher MAXG headroom (>= $NGAMES)" launcher/nimbus_launcher.c; done_n=$((done_n+1))
else
  printf 'OPEN   %-62s %s\n' "L3  launcher MAXG headroom (>= $NGAMES)" launcher/nimbus_launcher.c; open_n=$((open_n+1))
fi
if [ -n "$ENVF" ]; then chk "L4  launcher env gate $ENVF"                        launcher/nimbus_launcher.c "$ENVF"
else   # 2.2: a game with env_flag "" has NO dev gate (owner 2026-11-14): its id must not be in psp_row_enabled
  if ! grep -qE -- "strcmp\(id, \"$P\"\) \? \"NIMBUS_" launcher/nimbus_launcher.c; then printf 'DONE   %-62s %s [marker]\n' "L4  launcher: no dev gate for $P (owner order)" launcher/nimbus_launcher.c; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "L4  launcher: $P is hidden behind a dev gate (owner: none)" launcher/nimbus_launcher.c; open_n=$((open_n+1)); fi; fi
chk "L5  PS2 disc header gate (PVD+SYSTEM.CNF+ELF sha)"  launcher/ps2_dbz.inc "$ELF"
chk "L6  gate wired into head_slot / psp_file_probe"      launcher/project_dbz.inc "ps2_id_from_prefix"
chk "L7  Find: slot_for_pack name hint"                  launcher/find_dbz.inc "$PACKHINT"
chk "L8  u_game_tab row"                                 launcher/map_dbz.inc "\"$P\", \"$CARD"
chk "L9  u_plat_tab PS2 colour"                          launcher/map_dbz.inc "\{\"PS2\""
chk "L10 game_platform() -> by the one game table"        launcher/ui17_pages.inc "game_plat_of\(id\)"
chk "L11 Quick Match literal id list (trilogy_mode.inc)" launcher/trilogy_mode.inc "strcmp\(g->id, \"$P\"\)"
# 2.2 (FIX lane, BUGFIX-LOG 2026-11-16 00:15 "THE FILE-SLOT PILLOW PAGE IS RETIRED"): the capsule columns (capsule_colsN) and ball arrays (ball_xN) of that page are
# gone, so a game adds none; L12 / L13 now check they stay gone, and the game's own card row in u_game_tab (L8) carries its emblem and Dragon Ball flag,
# which gate22.py dball_rows / emblem_rows judge for the whole table
nochk() { local label=$1 file=$2 pat=$3
  if [ -e "$file" ] && ! grep -qE -- "$pat" "$file"; then printf 'DONE   %-62s %s [marker: absent]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'OPEN   %-62s %s\n' "$label" "$file"; open_n=$((open_n+1)); fi; }
nochk "L12 retired pillow page: no capsule column to add"  launcher/trilogy_mode.inc "capsule_cols[0-9]+\(void\)"
nochk "L13 retired pillow page: no ball position array"    launcher/trilogy_mode.inc "ball_x[0-9]+\[NSLOT\]"
chk "L14 card emblem / last-card test names the table"   launcher/tests/card_emblem_test.c "$P"
chk "S1  save vault help text names the game"            launcher/save_vault.inc "$P"
chk "S2  vault allowlist: card folder $SAVEF"            launcher/vault/save_allowlist.inc "$SAVEF"
chk "S3  common allowlist: card folder $SAVEF"           platform/common/save_allowlist.json "$SAVEF"
chk "S4  save tools: make_world.py"                      "$M/tools/saves/make_world.py" "$P"
chk "S5  save tools: test_allowlist.py"                  "$M/tools/saves/test_allowlist.py" "$P"
chk "S6  save tools: twin_device.sh"                     "$M/tools/saves/twin_device.sh" "$P"
wt  "H1  host identity table (ps2_disc_intake; CORE)"       host-n6/ps2_disc_intake.c "\"$P\""
wt  "H2  host: netplay rule row (oc_rule / win addresses)" host-n6/nimbushost_ps2_np.c "\"$P\""
chk "T1  ticket alias release_ticket.h"                  platform/components/release_ticket.h "\"$P\",\"$ALIAS\""
chk "T2  ticket alias ticket_alias.py"                   "$M/tools/releases/ticket_alias.py" "'$P':'$ALIAS'"
chk "T3  ticket alias ReleaseTicket.java"                platform/android/app/src/com/nimbus/crossplay/ReleaseTicket.java "\"$P\",\"$ALIAS\""
chk "T4  sign_component.py accepts the id"               "$M/tools/releases/sign_component.py" "'$P'"
chk "T5  package_component.py accepts the id"            "$M/tools/releases/package_component.py" "'$P'"
chk "T6  add_psp_core.py accepts the id"                 "$M/tools/releases/add_psp_core.py" "'$P'"
chk "C1  pack_trilogy.py PS2 block (--ps2-host/-core/-graphics)" package/pack_trilogy.py "'$P': '"
chk "C1b pack_trilogy.py NAME_OK lists the id"           package/pack_trilogy.py "NAME_OK.*\|$P[|)]"
chk "C2  audit FORBIDDEN_SHA256 retail ELF"              "$M/tools/releases/audit_psp_package.py" "$ELF"
wt  "C3  audit FORBIDDEN_SHA256 retail ISO (needs the ISO hash)" "$M/tools/releases/audit_psp_package.py" "$ISO"
chk "C4  game_derived.inc.sh PS2 filters"                "$M/tools/ttt/game_derived.inc.sh" "games/$P/core"
chk "C5  game table (ps2_games.json + ps2_table.py)"      "$TAB" "\"$P\""
chk "C6  Windows package.py PS2_GAMES"                   platform/windows/package.py "PS2_GAMES = \(.*'$P'"
chk "C7  Android package.py PS2_GAMES"                   platform/android/package.py "PS2_GAMES=\(.*'$P'"
chk "C8  Android component_pack.py accepts the id"       platform/android/component_pack.py "'$P'"
chk "A1  Android RuntimeStore ids/slots/gate"            $RS "ps2Id"
chk "A1b Android RuntimeStore IDS lists the id"          $RS "IDS=\{[^}]*\"$P\""
chk "A1c Android RuntimeStore slots $SLOTD / $SLOTP"      "$RS" "DISC_SLOT=\{([^,}]*,){$IDX}$SLOTD[,}].*TEXTURE_SLOT=\{([^,}]*,){$IDX}$SLOTP[,}]"
if [ -n "$SLOTM" ]; then
  chk "A1f Android RuntimeStore movie slot $SLOTM"        "$RS" "MOVIE_SLOT=\{([^,}]*,){$IDX}$SLOTM[,}]"
fi
chk "A1d Android RuntimeStore PS2_OURS ELF hash"         $RS "$ELF"
chk "A1e Android RuntimeStore isPs2 / save folder"       $RS "\"$P\".equals\(game\)"
chk "A2  Android launcher_scene.c scene row"             platform/android/launcher_scene.c "$P"
chk "A3  Android android_main.cpp accept list + ps2 host" platform/android/android_main.cpp "game==\"$P\""
chk "A4  Android build.sh PS2 core/host/renderer flags"  platform/android/build.sh "NIMBUS_ANDROID_CORE_$P"
chk "A6  Android release-cores.json placeholder"         platform/android/release-cores.json "\"$P\""
wt  "A7  Android touch / input map tests (GS)"             platform/android/tests/input_map_test.cpp "$P"
chk "B1  Linux bootstrap is_ps2_game"                    platform/linux/bootstrap.cpp "is_ps2_game.*$P"
chk "B1b Linux bootstrap launch_ps2"                     platform/linux/bootstrap.cpp "launch_ps2"
chk "B2  Linux runtime_store.cpp accepts the id"         platform/linux/runtime_store.cpp "$P"
chk "B3  Windows bootstrap is_ps2_game"                  platform/windows/bootstrap.cpp "is_ps2_game.*$P"
chk "B4  Windows games.tsv row"                          platform/windows/games.tsv "^$P	"
chk "B5  generate_compat.py GAMES"                       platform/windows/generate_compat.py "'$P'"
chk "B6  crossplay manifest present"                     "$M/tools/nimbus-crossplay/$P-rp5.json" "\"game\": \"$P\""
chk "B7  Windows qualification-candidates.json row"      platform/windows/qualification-candidates.json "\"game\": \"$P\""
wt  "D1  HUD gate row (boxes are measured on a real fight frame: GS / TEX)" "$M/tools/hud/hud_gate.tsv" "[[:space:]]$P[[:space:]]"
chk "D2  HUD gate hosts (hud_gate_hosts.sh)"             "$M/tools/hud/hud_gate_hosts.sh" "$P\)"
wjson() { local label=$1 file=$2   # 2.2 PLUMB: W1 reads THIS game's row (the 2.1 grep matched any game's hashes: with a second game recorded it would have said DONE for a game without cores)
  if [ -f "$file" ] && python3 -I - "$file" "$P" <<'PY'
import json, re, sys
f = (json.load(open(sys.argv[1]))['games'].get(sys.argv[2]) or {}).get('final_core_sha256') or {}
sys.exit(0 if all(re.fullmatch(r'[0-9a-f]{64}', str(f.get(k, ''))) for k in ('linux', 'arm64', 'windows')) else 1)
PY
  then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
wjson "W1  release core hashes recorded (ps2_games.json final_core_sha256, all three)" "$TAB"
wjson2() { local label=$1 file=$2   # W2 reads the JSON (the 2.2 grep could never match the multi-line indent-1 file, so W2 WAITed even for approved cores)
  if [ -f "$file" ] && python3 -I - "$file" "$P" <<'PY'
import json, sys
e = (json.load(open(sys.argv[1]))['cores'].get(sys.argv[2]) or {})
sys.exit(0 if e.get('owner_approved') is True else 1)
PY
  then printf 'DONE   %-62s %s [marker]\n' "$label" "$file"; done_n=$((done_n+1))
  else printf 'WAIT   %-62s %s (needs a built module / another lane / a fact that does not exist yet)\n' "$label" "$file"; wait_n=$((wait_n+1)); fi; }
wjson2 "W2  Android arm64 core approved in release-cores" platform/android/release-cores.json
wt  "W3  netplay wired in the PS2 bootstrap (--np-*)"    platform/linux/bootstrap.cpp "np-host"
wt  "G1  renderer registry row (precompile_registry.hpp)" renderer/base/include/nimbus/precompile_registry.hpp "\"$P\""
wt  "G2  stencil rule row (gs_precompile.hpp)"           renderer/base/graphics/gscore/include/gscore/gs_precompile.hpp "\"$P\", StencilRule"
wt  "G3  boot set record"                                renderer/base/precompile/$P/boot-set.json "\"game\""
wt  "G4  gscore_boot.cpp game list"                      renderer/base/graphics/gscore/tools/gscore_boot.cpp "$P"
wt  "G5  stutter gate scripts"                           renderer/base/tests/stutter_gate/gate_scripts.tsv "$P"
wt  "G6  touch gate game row"                            renderer/base/tests/touch_gate/touch_gate.cpp "$P"
wt  "G7  input map row (input_map.hpp)"                  renderer/base/native/sagas/input_map.hpp "$P"
wt  "V1  VU1 sweep row (vu1sweep.py)"                    "$M/tools/nimbus-lifter-ps2/vu1sweep.py" "$P"
wt  "V2  lifter / build_lifted.sh knows the game"        "$M/tools/nimbus-lifter-ps2/build_lifted.sh" "$P"
wt  "V3  fight gate table"                               "$M/tools/nimbus-lifter-ps2/fight_gate.py" "$P"
wt  "G8  game folder games/$P (INTAKE, host.conf)"       games/$P/game.env "."
if [ "$P" = SLPS25499 ]; then export NIMBUS_TEST_REQUIRE_YYH=1; fi
fn  "F1  launcher PS2 probe test (ASan/UBSan)"           bash launcher/tests/build_psp_probe_test.sh ps2_probe_test.c
fn  "F2  host identity table test"                       bash -c 'gcc -I host-n6 "$1" host-n6/ps2_disc_intake.c host-n6/nimbushost_ps2_sha256.c -o /tmp/pit.$$ && /tmp/pit.$$; r=$?; rm -f /tmp/pit.$$; exit $r' _ "$M/tools/ttt/ps2_disc_intake_test.c"
fn  "F3  ticket alias (python + C + Java)"               env NIMBUS_PRODUCT_ROOT="$PWD" bash "$M/tools/ttt/test_ticket_alias.sh"
fn  "F4  audit tests"                                    python3 -I "$M/tools/releases/test_audit_psp_package.py"
fn  "F5  game_derived unit table"                        env RC_UNIT_ONLY=1 bash "$M/tools/ttt/test_rc_merge_gamederived.sh"
fn  "F6  Windows package rows"                           python3 -I platform/windows/tests/test_package_games_rows.py
if [ -f "$ISOFILE" ]; then fn "F7  Python disc twin vs launcher on real prefix"    bash -c 'set -o pipefail; python3 -I platform/components/psp_disc.py --ps2 "$1" | grep "id=$2 ok=1"' _ "$ISOFILE" "$P"
else printf 'SKIP   %-62s (no disc image at %s)\n' "F7  Python disc twin vs launcher on real prefix" "$ISOFILE"; skip_n=$((skip_n+1)); fi
echo "SUMMARY $P: done=$done_n (ran=$ran_n) open=$open_n wait=$wait_n skip=$skip_n"
[ $open_n -eq 0 ]
```

**Listado — 2. renderer/base/include/nimbus/pack_preload_only.hpp — Una lista explícita por juego** (C++ · 33 líneas)

```cpp
// Copyright (c) 2026 The Nimbus Project. All rights reserved.
// PARITY 3.8 per game (owner 2026-11-16: for 2.2 twelve games keep loading their legacy packs the way 2.1 does; Ultimate Ninja 5 and Gundam vs. Gundam NEXT
// PLUS "must fully meet 3.8": whole pack preloaded before play, compressed packs; asked how the gate's code check can show that while the console's shared
// code keeps the old route for the others: "Make that check per game").
//
// kPreloadOnlyGames: the games whose session takes ONLY a finished compressed pack, preloaded whole before play. For such a game every function of the old
// route (read / decode / fix up / build mips / upload at a texture's first draw) refuses at its first statement:
//     if (nimbus::packs::preload_only()) return ...;
// and a linked pack that is not a finished compressed pack is refused whole (the originals are drawn). The gate's code check (tools/releases/2.2/packrule22.py)
// reads this list from this file and, for a game in it, treats a function that begins with that refusal as never doing a pack stage for the game.
// Adding a game here makes its old route dead at run time, not only in the check. A game is added only with the owner's word.
#pragma once
#include <atomic>
#include <string_view>

namespace nimbus::packs {
inline constexpr std::string_view kPreloadOnlyGames[] = {
    "SLES55605",   // Naruto Shippuden: Ultimate Ninja 5 (PS2)
    "NPJH50107",   // Gundam vs. Gundam NEXT PLUS (PSP). Owner 2026-11-16 18:40, asked "may I add GvG to the preload-only list? It means
                   // GvG loads only its finished compressed pack, whole, before play, exactly like UN5": "yes". Its route: psp_graphics.cpp prepare_packs at the load barrier.
    "NPHG00087",   // Bleach: Heat the Soul 7 (PSP). Owner 2026-11-20: "2.3 Is adding bleach at full parity"; "Bleach is just brought to full parity".
                   // Rule 3.8 is a parity line, and the approved 2.3 plan (step 4) has the game join this list. The same route as Gundam vs. Gundam.
    "SLPS25499",   // Yu Yu Hakusho Forever (PS2): owner ordered 3.8 preload-only at UN5 parity.
};
inline std::atomic<bool> g_preload_only{false};
// the session's game (the console front end's prepare(game id), once, before any pack is opened)
inline void set_game(std::string_view id) {
  bool on = false;
  for (const auto g : kPreloadOnlyGames) on = on || g == id;
  g_preload_only.store(on, std::memory_order_relaxed);
}
inline bool preload_only() { return g_preload_only.load(std::memory_order_relaxed); }
}  // namespace nimbus::packs
```

**Listado — 3. gscore/include/gscore/gs_precompile.hpp lines 97–123 — Filas del renderizador por juego** (C++ · 27 líneas)

```cpp
struct GameChoice { std::string_view id; StencilRule stencil; };
inline constexpr GameChoice kGameChoices[] = {
    {"SLUS21842", StencilRule::LiveBuffer},   // Dragon Ball Z: Infinite World
    {"SLUS21442", StencilRule::Keep},   // Super Dragon Ball Z
    // 2.1 (GS R1, 2026-11-11): the START rule, chosen as Infinite World's row was: the game draws with DATE through both contexts on one
    // colour buffer (models and HUD), the case LiveBuffer exists for.
    // Not yet measured: confirm or change it from a fight capture replayed under keep / live-buffer.
    {"SLUS21678", StencilRule::LiveBuffer},   // Dragon Ball Z: Budokai Tenkaichi 3
    // 2.2 (2026-11-14): START row only, so the dev host can open a window (no row, no session). Not measured: the rule is chosen per
    // game from fight captures replayed under keep / live / live-buffer, and the owner locks it in after the numbers (owner 2026-11-11).
    {"SLES55605", StencilRule::LiveBuffer},   // Naruto Shippuden: Ultimate Ninja 5 (Europe)
    // 2.4: START row only, so the dev host can open a window under its own id (the first runs borrowed
    // Infinite World's LiveBuffer row through NIMBUS_GAME_ID and rendered cleanly to the title). Not measured: the rule is chosen
    // per game from fight captures replayed under keep / live / live-buffer, and the owner locks it in after the numbers.
    {"SLPS25499", StencilRule::LiveBuffer},   // Yu Yu Hakusho Forever (Japan)
};
constexpr const GameChoice* game_choice(std::string_view id) { for (const GameChoice& g : kGameChoices) if (g.id == id) return &g; return nullptr; }
struct Gs21Choice { std::string_view id; uint32_t gs21; };
// STUTTER-FP-BEGIN gscore-gs21 (2.4: a game's flags decide its boot set (kGs21NativeRows drops the stencil), so they are part of
// the PS2 boot fingerprint: changing one stales the records; tests/stutter_gate/fingerprint.py, tests/precompile_gate/test_verify_precompile.py)
inline constexpr Gs21Choice kGameGs21[] = {
    {"SLUS21678", uint32_t(kGs21Merge | kGs21AnyScale | kGs21Shuffle | kGs21IndexRead | kGs21WriteSplit | kGs21ReadInside | kGs21KeyColours | kGs21AlphaOnly | kGs21FixCopy | kGs21SubmitThread | kGs21Outline | kGs21Rows | kGs21Fog | kGs21Blur)},   // Dragon Ball Z: Budokai Tenkaichi 3 (kGs21NoDeadDepth measured slower: 2026-11-12 matched runs 37.9 vs 40.3 at 4x)
    {"SLES55605", uint32_t(kGs21Merge | kGs21AnyScale | kGs21KeyColours | kGs21DepthAlias | kGs21RtwContent | kGs21OwnRows | kGs21NativeRows | kGs22NativeGlow)},   // 2.2 Ultimate Ninja 5: the behaviours its own frames called for (w002: merge circuit, display at another scale) + TEX key rule B
    {"SLPS25499", uint32_t(kGs21Merge | kGs21AnyScale | kGs21IndexRead | kGs21NativeRows | kGs24YyhRows)},   // 2.4 YYH: merge/scale A/B, PSMT8H over CT32, UN5 native triangle/submit/early-Z/no-stencil path, own fast rows. Texture key rule A, no kGs21KeyColours.
};
// STUTTER-FP-END gscore-gs21
constexpr uint32_t game_gs21(std::string_view id) { for (const Gs21Choice& g : kGameGs21) if (g.id == id) return g.gs21; return kGs21None; }
```

**Listado — 4. host-n6/nimbushost_psp_machine.c lines 695–701 — Tablas ligadas a un solo juego** (C · 7 líneas)

```c
  m->tables[n] = nimbus_psp_kernel_hle(); m->table_names[n++] = NIMBUS_PSP_KERNEL_TABLE_NAME;
  m->tables[n] = nimbus_psp_sys_hle(); m->table_names[n++] = "sys(L7a)";
  m->tables[n] = nimbus_psp_sys_ext17_hle(); m->table_names[n++] = "sys-ext(1.7)";   /* NIDs Tag Team does not import */
  m->tables[n] = nimbus_psp_sys_ext20_hle(); m->table_names[n++] = "sys-ext(2.0)";   /* 2.0: NIDs only Ridge Racer 2 imports */
  const int is_bleach = m->cfg.program->game_id && !strcmp(m->cfg.program->game_id, "NPHG00087");   /* 2.3 (owner 2026-11-21): the 2.3 tables bind for Bleach only; every other PSP game binds exactly as in 2.2.1/2.2.2 */
  if (is_bleach) { m->tables[n] = nimbus_psp_sys_ext23_hle(); m->table_names[n++] = "sys-ext(2.3)"; }   /* 2.3: NIDs only NPHG00087 imports */
  m->tables[n] = nimbus_psp_io_hle(); m->table_names[n++] = "io(L6)";
```

**Listado — 5. tools/releases/2.4/host_paths_check24.py — Sin rutas de la máquina de compilación en un host** (Python 3 · 53 líneas)

```python
#!/usr/bin/env python3
# Copyright (c) 2026 The Nimbus Project. All rights reserved.
"""host_paths_check24.py (2.2, after rehearsal r4): no host the chain builds may carry a build machine's folder name into a package.
Rehearsal r4 failed at the very end, in the Linux package audit (tools/releases/1.8/audit17.py: "HIT <username>" in AZJE70.host / BDBE70.host):
the GBA host, built from source since 2.2 with -g, carried its compile directory. This check gives the same verdict right after the hosts are
built (build_hosts24.sh), on the bytes the packager will ship.

  host_paths_check24.py [--tree TREE] [--raw FILE ...] [--strip-unneeded FILE ...] [--strip-debug FILE ...]

--raw: the file as built (the GBA host: its recipe maps the source root to /build, so it is clean before any strip);
--strip-unneeded / --strip-debug: the file through that `strip`, as package/pack_trilogy.py adds it to the .run.
The forbidden names are read from the tree's audit17.py (its `private` tuple), never typed here, so the two cannot drift.
Prints one "ok" / "FAIL" line per file and HOST-PATHS-OK or HOST-PATHS-FAILED; exit 0 / 1.
"""
import ast, subprocess, sys, tempfile
from pathlib import Path

def private_names(tree):
    src = (Path(tree) / 'tools/releases/1.8/audit17.py').read_text()
    for node in ast.walk(ast.parse(src)):
        if isinstance(node, ast.Assign) and any(isinstance(t, ast.Name) and t.id == 'private' for t in node.targets):
            v = ast.literal_eval(node.value)
            if v and all(isinstance(x, bytes) for x in v): return tuple(v)
    sys.exit('host_paths_check24: no `private` tuple in tools/releases/1.8/audit17.py')

def shipped_bytes(path, how):
    if how == 'raw': return Path(path).read_bytes()
    with tempfile.TemporaryDirectory() as t:   # a temp file: strip cannot write to a pipe
        subprocess.run(['strip', '--' + how, '-o', t + '/h', str(path)], check=True, capture_output=True)
        return Path(t + '/h').read_bytes()

def main(argv):
    tree = Path(__file__).resolve().parents[4]; how = None; jobs = []
    it = iter(argv)
    for a in it:
        if a == '--tree': tree = Path(next(it, '') or sys.exit('--tree TREE'))
        elif a in ('--raw', '--strip-unneeded', '--strip-debug'): how = a[2:]
        elif a.startswith('--') or how is None: sys.exit(__doc__)
        else: jobs.append((how, a))
    if not jobs: sys.exit(__doc__)
    names = private_names(tree); bad = 0
    for how, f in jobs:
        try: d = shipped_bytes(f, how)
        except (OSError, subprocess.CalledProcessError) as e:
            print(f'FAIL {f} ({how}): cannot be read or stripped ({e})'); bad += 1; continue
        hits = [n.decode(errors='replace') for n in names if n in d]
        print(f'{"FAIL" if hits else "ok  "} {f} ({how}): ' + ('carries no build-machine folder name' if not hits else 'carries ' + ', '.join(hits)))
        bad += bool(hits)
    print('HOST-PATHS-OK' if not bad else f'HOST-PATHS-FAILED: {bad} file(s)')
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
```

---

<!-- Capítulo 10: De una app a tres -->

*Capítulo 10 · Productos*

# De una app a tres: cómo separar juegos en apps independientes

A veces un juego merece su propia app: su propio nombre e icono, su propia Biblioteca, su propio calendario de publicación. Este capítulo muestra cómo separar juegos de un lanzador multijuego sin bifurcar el código. Un solo árbol de código fuente compila todas las apps. Cada app es una fila en una tabla, y un generador convierte esa fila en todo lo que distingue a la app. Un solo conjunto de herramientas las compila, las somete a compuertas y las publica todas. El ejemplo resuelto son tres apps de GBA independientes construidas con el mismo runtime, el mismo renderizador y el mismo lanzador que la app de 16 juegos.

Un solo árbol · Una fila por app · Instalaciones lado a lado · Un solo conjunto de herramientas · Medido a partir del código · Incluye código de referencia reutilizable

*Sección 01 · Principios de ingeniería*

## No bifurques: un árbol, una fila por app

La forma obvia de hacer una segunda app es copiar la primera y cambiarla. En una semana las copias divergen, una corrección llega a una y no a las demás, y cada error hay que corregirlo tres veces. En su lugar, mantén un solo árbol de código fuente y convierte en **datos** todo lo que difiere entre apps: una fila por app en una tabla. Un generador lee la fila seleccionada en tiempo de compilación y produce el nombre de la app, su id de paquete, sus carpetas, sus colores, su emblema y su lista de juegos. El código del runtime, del renderizador, del host y del lanzador es el mismo para todas las apps.

*Figura 1 — Todo lo que distingue a una app es una fila; todo lo que la hace funcionar es compartido.*

> Etiquetas del diagrama: UN ÁRBOL DE CÓDIGO · UNA FILA POR APP · UN GENERADOR · TABLA DE APPS · saba · kirba · triba · nombre, id de paquete, carpetas, · paleta, emblema, juegos · GENERADOR · constantes Java, cabecera C, · lista de partidas; rechaza · una fila mala o ausente · CÓDIGO COMPARTIDO · Núcleos elevados, runtime CPU, · dispositivos, renderizador, · host, netplay, lanzador · TRES APPS · Cada una con su instalación, · Biblioteca, partidas y · publicación, lado a lado · La compilación elige una fila (NIMBUS_GBA_APP); se rechaza sin fila, con fila desconocida o con fila provisional para publicar.

*Sección 02 · La división*

## Lo que comparten todas las apps y lo que es propio de cada una

**Compartido, sin cambios en las tres apps.** El runtime de CPU y los dispositivos de GBA, el módulo del núcleo nativo, el runtime de audio, el renderizador compartido, los hosts, el lobby, el lanzador, las tres capas de plataforma y el empaquetador. Una corrección en cualquiera de ellos se hace una sola vez y llega a todas las apps en su siguiente versión publicada.

**Propio de cada app, todo ello datos.** Su fila de la tabla, sus iconos para cada plataforma, sus registros de publicación y los datos por juego (la receta del núcleo de cada juego, los ajustes del host, los estados de Quick Match). La lista de partidas guardadas permitidas es un solo archivo compartido, pero cada app se compila solo con sus propias filas.

### Identidad, por producto

|  | TNRP | SABA | KirBA | TriBA |
|---|---|---|---|---|
| **Id de aplicación de Android** | `com.nimbus.crossplay` | `org.nimbusrecomp.saba` | `org.nimbusrecomp.kirba` | `org.nimbusrecomp.azle01` |
| **Título de la app** | Nimbus | SABA by TNRP | KirBA by TNRP | TriBA by TNRP |
| **Carpeta de configuración en Linux** | `nimbus` | `nimbus-saba` | `nimbus-kirba` | `nimbus-zelda` |
| **Id de escritorio en Linux** | nimbus | saba | kirba | triba |
| **Carpeta en Windows** | `Nimbus` | `NimbusSaba` | `NimbusKirba` | `NimbusZelda` |
| **Juegos** | 16 | 3 | 2 | 2 cartuchos (uno contiene dos juegos) |

El árbol independiente es hermano del árbol de 16 juegos, no una copia que se mantiene sincronizada: allí el host de GBA ha ganado netplay con rollback, estados iniciales grabados y hasta cuatro consolas enlazadas. No pasa nada, porque los dos productos comparten un diseño y un conjunto de herramientas, no un binario.

*Sección 03 · Datos, no ramas*

## La fila de la app y su generador

Cada fila contiene el nombre, el título y la versión de la app, su código de versión y su paquete de Android, su espacio de nombres de configuración y su carpeta de proyecto, su id de Linux y su carpeta de Windows, sus iconos, su emblema y su paleta de 23 colores, las carpetas en las que busca los archivos del jugador, una lista de palabras de marca que nunca debe mostrar, y sus juegos con sus puestos y modos. En la sección 12 se imprime una fila de SABA.

**Lo que escribe el generador.** Una clase Java de constantes para Android, una cabecera C de macros y una lista de juegos en X-macro para el código nativo, y la parte de la app en la lista de partidas guardadas permitidas. Las tres salen de la misma fila en tiempo de configuración, así que no pueden contradecirse.

**Lo que rechaza.** Ninguna app seleccionada, una app desconocida, más de 15 juegos, un id de juego que no sea de seis letras mayúsculas o dígitos, puestos que no formen un rango contiguo de 2 a 4, un indicador de precarga que no coincida con la lista de precarga del renderizador, y hashes de ROM o de tarjeta que falten. Una fila provisional solo puede generar una compilación DEV.

*Sección 04 · Coexistencia*

## Instalar lado a lado

Un jugador puede tener todas las apps instaladas a la vez, así que dos apps nunca pueden compartir una instalación, una carpeta de ajustes ni una partida guardada. La regla es sencilla: **cada lugar donde una app escribe toma su nombre de la fila de la app**.

**Android.** El código fuente Java mantiene un solo paquete para todas las apps. Al empaquetar, el manifiesto se renombra con el id de aplicación de la fila, se colocan la etiqueta y el icono, y el empaquetador rechaza cualquier otro id. Así, cada app es su propia instalación, con sus propios datos y su propia vía de actualización.

**Linux y Windows.** Los ids de configuración, proyecto, caché y escritorio en Linux, y la carpeta de instalación y el mutex de instancia única en Windows, salen todos de la fila. Una compuerta lee el lanzador y el bootstrap compilados y falla si todavía contienen los nombres de carpeta de la app de 16 juegos o la ruta de la carpeta personal de una máquina de compilación.

**Partidas guardadas.** La partida guardada de cada juego vive en la carpeta de datos de su propia app, con archivos adicionales para la segunda a la cuarta consola enlazada. Las partidas guardadas de netplay, las de Quick Match y los estados nunca se guardan en la propia partida del jugador.

**Nunca renombres una app publicada.** Una app conservó a propósito los nombres de carpeta y el id de Android de su primera versión publicada. Renombrarlos habría dejado huérfanos los juegos importados, los paquetes y las partidas guardadas del jugador, y habría roto la actualización sobre la instalación existente. Una vez publicada, la identidad es para siempre.

*Sección 05 · Presentación*

## Nombres, iconos y marcas registradas

Una app independiente muestra al jugador su propio nombre en todas partes: título de la ventana, menús, diálogos de archivo, tarjetas. Cada fila nombra sus juegos con los títulos propios de la app (las tarjetas de la app de Sonic dicen "Speedster Advance 1–3") y lleva un patrón de palabras de marca que la compilación nunca debe mostrar. Una compuerta de marca analiza los archivos compilados contra ese patrón. Existe porque la primera versión candidata de una app fue rechazada por restos de texto de marca en el título de la ventana, los menús y el diálogo de archivo.

El aspecto también son datos: un emblema (brújula, movimiento o prisma), una paleta de 23 colores cuya completitud se comprueba, y un orden de tarjetas y unas ranuras del lanzador que siguen el orden de juegos de la fila.

*Sección 06 · En línea*

## Un netplay distinto para cada producto

Las apps independientes usan rollback por defecto; la app de 16 juegos usa lockstep (capítulo 8). La elección se negocia, nunca se da por supuesta:

**Negociado en el saludo inicial.** Un par que admite rollback anuncia un indicador de protocolo. Una sesión de dos jugadores usa rollback cuando ambos lados lo activan; una sala de tres o cuatro jugadores recurre a lockstep si a algún par le falta. Lockstep solo se puede forzar con una opción de línea de comandos o con un ajuste solo de desarrollo que una compilación de publicación ignora.

**Estados iniciales grabados, o no hay sesión.** Un anfitrión se niega a empezar sin un estado inicial grabado para cada puesto, y quien se une carga el estado del anfitrión o se niega. Todos los dispositivos empiezan la partida exactamente desde los mismos bytes, algo de lo que depende el rollback.

*Sección 07 · Infraestructura en línea*

## Mantener todas las apps en línea con una sola infraestructura

Una app separada no debe necesitar servidores propios. Todas las apps hablan con el mismo lobby, la misma lista de relays y el mismo servicio de tickets de sala de rollback que la app de 16 juegos. A ninguno de estos servicios se le dice qué app llama: el protocolo del lobby no tiene ningún campo de app. Un juego se nombra en la red con dos campos fijos, el id de su disco o cartucho (8 bytes) y el nombre de la carpeta de su núcleo (32 bytes), que se imprimen en la sección 12. Todo lo demás sale de ahí.

### Lo compartido y lo propio de cada app

| Pieza | Compartido por todas las apps | Propio de cada app |
|---|---|---|
| **Lobby** | Un protocolo, un formato de paquete, un servicio: salas públicas, Quick Match, resultados, torneos | Nada; la app nunca se nombra |
| **Relays** | Un catálogo de servidores generado, integrado en todas las apps en el mismo orden | Nada |
| **Salas de rollback** | Un servicio de tickets de sala con su propio protocolo | Nada |
| **Identidad del jugador** | El formato: una clave de firma local, sin cuentas, una etiqueta por orden de llegada y un código de amigo | La propia clave, en la carpeta de datos de la app |
| **Ajustes y partidas guardadas** | Los formatos y las reglas de la lista de permitidos en la nube | Los ajustes, el almacén de partidas guardadas por id de juego y la parte de la lista de permitidos para sus propios juegos |

**Quién juega con quién.** El lobby agrupa a los jugadores por id de juego, nombre de núcleo y versión de protocolo, además de los puestos y el modo en salas de más de dos. Dos apps con el mismo juego y el mismo núcleo se encuentran en una misma bolsa de jugadores; cualquier otra diferencia divide la bolsa. La región solo elige el relay más cercano; nunca separa a los jugadores.

**Dos comprobaciones más antes de una partida.** Los hosts intercambian sus identidades directamente y rechazan una discrepancia, y el saludo de una sala exige el mismo id de juego y la misma huella de núcleo en todos los lados. El lobby solo presenta a los jugadores; nunca transporta tráfico del juego.

**Añadir un juego o una app.** Sin cambios en el servidor y sin registro: un id de juego nuevo forma su propia bolsa la primera vez que alguien entra en la cola con él. El servidor guarda límites de puestos solo para unos pocos juegos; cualquier otro juego recibe el valor por defecto. Un grupo admite 8 cuando el cliente de cada miembro lo soporta; si no, 4.

**Amigos entre juegos.** Los amigos, la presencia y los grupos abarcan todos los juegos. La presencia lleva el id del juego, así que un amigo ve a qué estás jugando. Una invitación de grupo para un juego que el dispositivo no tiene lo indica: "PARTY GAME … IS NOT ON THIS DEVICE".

### Hacer crecer el protocolo sin romper a nadie

Cada petición lleva un byte de versión, y ese byte va firmado, así que una petición hecha para una versión no puede reproducirse como otra. Un cliente de la versión 1 nunca ve una sala de más de dos puestos y nunca se agrupa con entradas de cola de la versión 2, así que los juegos de dos jugadores siguieron funcionando sin cambios cuando llegaron las salas de hasta cuatro. Los tipos de petición nuevos son aditivos: un lobby antiguo les responde con "unknown request kind" y el cliente muestra "Friends need a newer lobby" en lugar de fallar. El catálogo de relays solo admite añadidos al final, porque un carácter de cada código de sala lo indexa: reordenarlo enviaría los códigos antiguos al relay equivocado.

*Sección 08 · Publicación*

## Un conjunto de herramientas, muchas apps

Cada herramienta de publicación recorre en bucle las apps que hay que compilar (`NIMBUS_GBA_APPS`). Las herramientas escritas para las dos primeras apps publicaron la tercera sin nada más que una lista distinta.

| Paso | Qué hace, qué rechaza |
|---|---|
| **Raíz de trabajo** | Configura una raíz de compilación nueva por app para Linux, Windows y Android; nunca reconfigura una existente ni la de un corte congelado |
| **Comprobación de la raíz de compilación** | Rechaza cualquier carpeta de compilación configurada desde otro árbol de código fuente, y una cadena de herramientas cuyas bibliotecas de runtime lleven rutas de carpetas personales |
| **Renderizadores** | Se vuelven a compilar para todas las plataformas tras la comprobación de la raíz; después, el bootstrap de Windows que incrusta el hash del renderizador |
| **Corte DEV** | Todos los paquetes de todas las apps seleccionadas; rechaza un árbol con cambios sin confirmar y nunca sobrescribe un paquete |
| **Corte candidato** | Necesita una autorización explícita, árboles limpios, todas las carpetas de paquetes, cadenas de herramientas limpias y filas no provisionales; ejecuta las compuertas; escribe un recibo que nombra las revisiones del producto y de las herramientas |
| **Compuertas** | Espacio de nombres en todas las plataformas, marca, miembros, paquetes, rendimiento local |
| **Comprobación de miembros** | Vuelve a leer cada miembro de los paquetes terminados y compara cada uno con su hash recalculado |
| **Publicar** | Sube a un borrador de versión, comprueba el hash que el propio sitio de alojamiento da a cada recurso y luego publica; rechaza una etiqueta ya publicada; añadir paquetes después nunca reemplaza un recurso distinto |

*Sección 09 · Ejemplo resuelto*

## Ejemplo resuelto: dos apps en una semana

| Cuándo | Qué pasó |
|---|---|
| **29 nov** | Las instantáneas rápidas de rollback y el transporte de rollback llegan al árbol independiente |
| **30 nov** | Alpha 1.0 de la primera app independiente: la ronda 1 se rechaza por texto de marca y la ronda 2 se publica con sus compilaciones, sumas de comprobación y notas de la versión; los paquetes HD se añaden el mismo día |
| **1 dic, mañana** | La tabla de apps: los catálogos del shell y de paquetes se eligen a partir de un perfil de app, dos filas provisionales nuevas, paquetes emparejados por manifiesto, soporte de emblema e icono |
| **1 dic, 12:09** | El primer juego de Sonic Advance se juega desde su nueva Biblioteca |
| **6 dic** | Las dos filas nuevas pasan a Alpha 1.0 no provisional, código de versión 100 |
| **7 dic** | Cuatro versiones candidatas en un día; la cuarta queda publicada por la tarde y las dos apps salen con el mismo conjunto de herramientas |
| **8 dic** | La siguiente versión de la primera app empieza en su propia rama, y su fila se une a la tabla |

La segunda y la tercera app tardaron una semana desde la primera fila hasta la publicación, porque para ellas solo hubo que escribir datos.

*Sección 10 · Manual de supervivencia*

## Trampas que costaron horas reales

- **1. Una carpeta de compilación de otro árbol** *(Raíces de compilación)* Una carpeta configurada desde otra copia de trabajo compila en silencio esa copia. La comprobación de la raíz de compilación ahora la rechaza.

- **2. Rutas personales dentro de binarios de Windows** *(Cadena de herramientas)* Una cadena de herramientas de Windows precompilada grabó la ruta de la carpeta personal de su máquina de compilación en cada lanzador y bootstrap. Ahora la cadena de herramientas se vuelve a compilar limpia y se comprueba.

- **3. Texto de marca en una candidata** *(Primera app, ronda 1)* Restos de palabras de marca en el título de la ventana, los menús y el diálogo de archivo hicieron que se rechazara una versión candidata. De ahí el patrón de marca por fila y su compuerta.

- **4. Renombrar dejaría huérfanas las partidas guardadas** *(Identidad)* Cambiar las carpetas o el id de Android de una app publicada haría perder los juegos importados y las partidas guardadas del jugador y rompería las actualizaciones. La identidad publicada nunca cambia.

- **5. Cambiar de rama bajo una compilación en curso** *(Árboles de trabajo)* Se compiló un renderizador desde la rama equivocada porque alguien cambió de rama en un árbol de trabajo que una compilación en segundo plano estaba leyendo.

- **6. Volver a compilar dentro de un corte congelado** *(Cortes)* Nunca vuelvas a compilar en los árboles de un corte, y nunca reintentes un corte sobre una carpeta de salida que no esté vacía.

- **7. Una tabla de partidas guardadas indexada por la región equivocada** *(Sonic Advance)* Las filas de partidas guardadas usaban el id europeo en lugar del estadounidense elegido. Los ids de juego salen de la admisión del juego, nunca de los nombres de archivo.

- **8. Un empate que nadie detectó** *(Sonic Advance 3)* Una Quick Match de dos jugadores que terminaba en TIME OVER no informaba de ningún resultado hasta dos candidatas después, cuando la regla de resultado aprendió a vigilar el propio estado final de la fase.

- **9. Núcleos antiguos con un host nuevo** *(Siguiente versión, DEV 1)* Núcleos sin cambios con un host que marcaba el ritmo antes de presentar se cerraban en el primer fotograma. Presenta tarde y protégelo.

- **10. Cada app es un jugador distinto** *(Identidad)* La clave de identidad vive en la carpeta de datos de cada app, así que un jugador tiene una etiqueta y una lista de amigos por app. Dilo en la app; el protocolo podría llevar una identidad compartida, pero ningún lanzador la usa todavía.

- **11. Una bolsa dividida por una compilación** *(Emparejamiento)* El id de juego, el nombre del núcleo y la versión de protocolo forman juntos la bolsa. Una compilación DEV con otro nombre de núcleo entra sola en la cola sin avisar y nunca se encuentra con una compilación de publicación.

- **12. Una corrección, todas las apps** *(Servicios compartidos)* Un defecto del lobby o del relay llega a todas las apps a la vez. Prueba un cambio de servicio contra el cliente publicado más antiguo de cada app, no solo contra el más nuevo.

*Sección 11 · Trae tus propios productos*

## Lo que puedes copiar ya mismo

**Una fila por producto.** Nombre, id de paquete, carpetas, paleta y juegos en una tabla; todo lo demás, compartido.

**Un generador en tiempo de configuración.** Genera las constantes de cada lenguaje a partir de la misma fila, y rechaza una compilación sin fila o con una fila mala.

**Renombra al empaquetar, no en el código fuente.** Mantén un solo paquete de código fuente y da a cada app su propio id cuando se enlaza el paquete.

**Ningún campo de app en la red.** Nombra juegos, no apps, en el protocolo en línea; cualquier app nueva está en línea desde el primer día sin cambios en el servidor.

**Compuertas que leen los binarios.** Busca en los archivos compilados carpetas de otra app, rutas personales y palabras de marca, no solo en el código fuente.

*Sección 12 · Código completo y reutilizable del kit de herramientas Nimbus*

## Código de referencia reutilizable (línea por línea)

Del árbol independiente: el hook de compilación completo, más cuatro extractos marcados con sus números de línea. No se cambió ninguna línea de código. Las rutas son relativas al árbol de código fuente.

**Listado — 1. platform/common/gba_app.cmake — Seleccionar la app en tiempo de configuración** (CMake · 24 líneas)

```cmake
# Native projection shared by the Android scene/bootstrap and Windows launcher.
set(NIMBUS_GBA_APP "$ENV{NIMBUS_GBA_APP}" CACHE STRING "Standalone GBA profile (a key of platform/common/gba_apps.json)")
if(NOT NIMBUS_GBA_APP MATCHES "^[a-z0-9]+$")
  message(FATAL_ERROR "Set NIMBUS_GBA_APP to an app of platform/common/gba_apps.json (saba, kirba, triba)")
endif()   # gba_app.py below refuses a key that is not in the table
set(NIMBUS_GBA_PROFILE "${CMAKE_CURRENT_LIST_DIR}/gba_app.py")
set(NIMBUS_TOOL_MIRROR "$ENV{NIMBUS_TOOL_MIRROR}" CACHE PATH "Path to the reviewed tool mirror")
if(NOT NIMBUS_TOOL_MIRROR)
  get_filename_component(NIMBUS_TOOL_MIRROR "${CMAKE_CURRENT_LIST_DIR}/../../third_party" ABSOLUTE)
endif()
set(NIMBUS_STB_INCLUDE "${NIMBUS_TOOL_MIRROR}/third_party/renderer/tracy-6789e7d6f9a65ec98926b602097a33a9676d2606/profiler/src")
set(NIMBUS_GBA_PROFILE_DIR "${CMAKE_CURRENT_BINARY_DIR}/gba-profile")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${NIMBUS_GBA_PROFILE}" "${CMAKE_CURRENT_LIST_DIR}/gba_apps.json"
  "${CMAKE_CURRENT_LIST_DIR}/save_allowlist.json")
execute_process(
  COMMAND "${Python3_EXECUTABLE}" -B "${NIMBUS_GBA_PROFILE}" --app "${NIMBUS_GBA_APP}"
    --header "${NIMBUS_GBA_PROFILE_DIR}/gba_app.h"
  COMMAND_ERROR_IS_FATAL ANY)
file(STRINGS "${NIMBUS_GBA_PROFILE_DIR}/gba_app.h" NIMBUS_GBA_PROVISIONAL
  REGEX "^#define NIMBUS_GBA_PROVISIONAL ")
if(NIMBUS_GBA_PROVISIONAL)
  set(NIMBUS_GBA_CARD_MODE --dev)
endif()
```

**Listado — 2. platform/common/gba_apps.json lines 1–36 — La fila de una app** (JSON · 36 líneas)

```json
{
  "saba": {
    "name": "SABA",
    "title": "SABA by TNRP",
    "version": "SABA Alpha 1.0",
    "android_version_code": 100,
    "android_package": "org.nimbusrecomp.saba",
    "config": "nimbus-saba",
    "project": "NimbusProjectSaba",
    "linux_id": "saba",
    "linux_icon_png": "platform/linux/saba.png",
    "windows_dir": "NimbusSaba",
    "windows_icon": "platform/windows/saba.ico",
    "android_icon": "platform/android/app/saba-icon.png",
    "card_manifest_sha256": "4001bb7e2747cdc8f1000a43d681fdc4edbeb648404d0b4ad384fc4d5bbf373f",
    "crest": "motion",
    "hero_scrim": [9, 17, 33],
    "palette": {
      "BG0": [9, 17, 33], "BG1": [14, 31, 51], "SURF": [18, 34, 56],
      "SURF2": [25, 48, 76], "LINE": [56, 96, 124], "TEXT": [240, 247, 255],
      "TEXT2": [175, 204, 228], "TEXT3": [125, 159, 187], "KI": [86, 225, 248],
      "KI2": [149, 242, 251], "CYAN": [86, 225, 248], "GREEN": [110, 230, 167],
      "RED": [247, 112, 114], "PURPLE": [174, 155, 242], "GOLD": [255, 198, 96],
      "BG_LOW": [14, 29, 60], "GLOW": [255, 177, 73], "STAR": [212, 244, 255],
      "DEEP0": [5, 12, 25], "DEEP1": [5, 10, 20], "DEEP2": [11, 21, 41],
      "DEEP3": [3, 8, 16], "ICONBG": [25, 54, 80]
    },
    "gba_top": [18, 49, 77], "gba_frame": [86, 225, 248], "gba_glow": [86, 225, 248],
    "scan_folders": ["saba", "asoe", "a2ne", "b3se"],
    "forbidden_brand_pattern": "sonic|(?<![a-z])sega(?![a-z])|nintendo|game[\\s_-]*boy|chao",
    "games": [
      {"id": "ASOE78", "preload_only": true, "title": "Speedster Advance 1", "short": "Speedster 1", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 1, "multiplayer": "VERSUS", "map_colour": [86, 225, 248], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 3, "pack_names": ["asoe78", "speedster-advance-1", "speedster advance 1", "speedster1"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "afc29e3325baf68a1822e88b25fcb59c8bdc29b8cdc48fa21c56defbd60ca020", "card": "ASOE78.jpg", "card_sha256": "fab45052493ceff9e0b87ff0ecfcd42fa7a83387447af7de5a496d9d63b3979d"},
      {"id": "A2NE78", "preload_only": true, "title": "Speedster Advance 2", "short": "Speedster 2", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 2, "multiplayer": "VERSUS", "map_colour": [255, 198, 96], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 2, "pack_names": ["a2ne78", "speedster-advance-2", "speedster advance 2", "speedster2"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "f2b7a3329401a02706d87560f61da3e6da2ca42f2b9ae98a86d78e0529cb7260", "card": "A2NE78.jpg", "card_sha256": "6c8b4f0435c26f605662aa88783ebf2b9b64664a74c2b9cee64f5a982619452b"},
      {"id": "B3SE78", "preload_only": true, "title": "Speedster Advance 3", "short": "Speedster 3", "region": "USA", "subtitle": "32-BIT HANDHELD  USA", "android_subtitle": "1-4 PLAYERS VERSUS", "stars": 3, "multiplayer": "VERSUS", "map_colour": [174, 155, 242], "local_seats": [2, 3, 4], "online_seats": [2, 3, 4], "solo_party": false, "own_local_saves": false, "pack_priority": 1, "pack_names": ["b3se78", "speedster-advance-3", "speedster advance 3", "speedster3"], "linux_core_display": null, "windows_core_display": null, "rom_sha256": "f937fa93b97b14b9fb9fce98844c534f936222d21d1fdb5f1af42292bad32c85", "card": "B3SE78.jpg", "card_sha256": "96027c3f70a3605ef6bb023af1103e61843b093b0b754bbc96bc1e44b2f8fe9f"}
    ]
  },
```

**Listado — 3. platform/common/gba_app.py lines 23–81 — Cargar y comprobar una fila** (Python 3 · 59 líneas)

```python
def load_app(key=None, *, dev=False):
    key = key if key is not None else os.environ.get("NIMBUS_GBA_APP")
    rows = json.loads(TABLE.read_text(encoding="utf-8"))
    if not key:
        raise ValueError(f"Select a GBA app with --app or NIMBUS_GBA_APP: {', '.join(rows)}")
    if key not in rows:
        raise ValueError(f"Unknown GBA app {key!r}; choose {', '.join(rows)}")
    app = dict(rows[key], key=key)
    selected_game = os.environ.get("NIMBUS_GBA_DEV_GAME")
    if (selected_game or app.get("provisional")) and not dev:
        raise ValueError(f"{key}: provisional profile cannot produce or pass a release; use an explicit DEV build")
    if selected_game:
        if not app.get("provisional"):
            raise ValueError(f"{key}: a DEV game subset requires a provisional app")
        app["games"] = [g for g in app["games"] if g["id"] == selected_game]
    games = app["games"]
    ids = [g["id"] for g in games]
    if not 0 < len(ids) <= 15 or len(set(ids)) != len(ids):
        raise ValueError(f"{key}: invalid or repeated game IDs")
    for g in games:
        if app.get("provisional"):
            g.setdefault("subtitle", "32-BIT HANDHELD  " + g["region"])
            g.setdefault("android_subtitle", "SINGLE PLAYER")
            g.setdefault("multiplayer", "VERSUS")
            g.setdefault("solo_party", False)
            g.setdefault("own_local_saves", False)
            g.setdefault("pack_priority", 0)
            g.setdefault("pack_names", [])
            g.setdefault("linux_core_display", None)
            g.setdefault("windows_core_display", None)
        if not re.fullmatch(r"[A-Z0-9]{6}", g["id"]):
            raise ValueError(f"{key}: invalid cartridge ID {g['id']!r}")
        for field in ("online_seats", "local_seats"):
            seats = g[field]
            if seats != list(range(2, max(seats, default=1) + 1)) or len(seats) > 3:
                raise ValueError(f"{g['id']}: {field} must be a contiguous range from 2 through at most 4")
        if type(g.setdefault("preload_only", False)) is not bool:
            raise ValueError(f"{g['id']}: preload_only must be true or false")
        if g["preload_only"] != (g["id"] in preload_only_games()):
            raise ValueError(f"{g['id']}: preload_only in gba_apps.json differs from kPreloadOnlyGames in pack_preload_only.hpp")
        if g["own_local_saves"] and not g["local_seats"]:
            raise ValueError(f"{g['id']}: local save policy without local play")
        if "card" in g and not re.fullmatch(r'[^/"\\\r\n]+\.jpg', g["card"]):
            raise ValueError(f"{g['id']}: invalid card filename")
        for field in ("card_sha256", "rom_sha256"):
            if field == "card_sha256" and app.get("provisional") and "card" not in g:
                continue
            if not re.fullmatch(r"[0-9a-f]{64}", g.get(field, "")):
                raise ValueError(f"{g['id']}: missing or invalid {field}")
    if set(app["palette"]) != set(PALETTE_KEYS):
        raise ValueError(f"{key}: incomplete launcher palette")
    colours = list(app["palette"].values()) + [app[k] for k in ("hero_scrim", "gba_top", "gba_frame", "gba_glow")]
    if any(len(c) != 3 or any(type(v) is not int or not 0 <= v <= 255 for v in c) for c in colours):
        raise ValueError(f"{key}: invalid RGB triplet")
    if not re.fullmatch(r"[a-z0-9-]+", app["linux_id"]) or not re.fullmatch(r"[a-z0-9-]+", app["config"]):
        raise ValueError(f"{key}: invalid Linux namespace")
    app.setdefault("linux_bundle", f"{app['name']}-Template-DEV-Linux.run")
    app.setdefault("android_bundle", f"{app['name']}-Template-DEV.apk")
    return app
```

**Listado — 4. lobby/lobby_proto.h lines 33–42 — Cómo se nombra un juego en la red** (C · 10 líneas)

```c
#define LP_MAC_WINDOW_MIN 2
#define LP_PID 8
#define LP_PUB 32
#define LP_SIG 64
#define LP_NAME 16                    /* display name, NUL padded */
#define LP_GAME 8                     /* disc id, NUL padded */
#define LP_CORE 32                    /* core folder name, NUL padded */
#define LP_CODE 24                    /* join code text "XXXXX-XXXXX-XXXXX-XXXXX" + NUL */
#define LP_NOTE 32
#define LP_TNAME 24
```

**Listado — 5. lobby/lobby_proto.h lines 106–119 — Salas de hasta cuatro junto a la versión 1** (C · 14 líneas)

```c
#define LP2_SEATS_MAX 4
enum { LR_1V1 = 0, LR_2V2 = 1, LR_FFA = 2 };                          /* room / queue mode */
enum { LK_UNKNOWN = 0, LK_WINNERS = 1, LK_TEAM = 2, LK_DRAW = 3 };     /* v2 outcome kind; winner_mask = bit per seat (0 = host) */
#define LP2_ADVERTISE 102            /* v1 100 | seats u8 | mode u8 */
#define LP2_QUEUE 45                 /* v1 43 | want_seats u8 (2 or 4) | mode u8 */
#define LP2_LIST_ENTRY (LP_LIST_ENTRY + 2)   /* 76: v1 entry (byte 71 = full) | seats u8 | filled u8 */
#define LP2_JOIN_REPLY 50            /* v1 48 | my seat u8 | seats u8 */
#define LP2_QUEUE_REPLY 38           /* v1 34 | want u8 | have u8 | my seat u8 | n u8 */
#define LP2_RESULT 22                /* match u32 | kind u8 | winner_mask u8 | field u64 | hash u64 */
#define LP2_CONFIRM 6                /* match u32 | kind u8 | winner_mask u8 */
#define LP2_MATCH_SEAT (LP_PID + LP_NAME + 1 + 1 + 1 + 1)              /* pid | name | reported | kind | mask | confirm(1 = yes) : 28 */
#define LP2_MATCH_REPLY (1 + 1 + 1 + 1 + LP_CODE + 1 + 1 + 4 + 4 + LP2_SEATS_MAX * LP2_MATCH_SEAT)   /* 149 */
#define LP2_HELLO_REPLY 19           /* v1 15 | rooms u16 (adverts with > 2 seats) | queued_v2 u16 */
static inline int lp_ver_ok(int v) { return v == LP_VERSION || v == LP_VERSION_V2; }
```
