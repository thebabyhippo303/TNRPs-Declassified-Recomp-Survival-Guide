<p align="center">
  <img src="../../assets/cover.jpg" width="300" alt="TNRP's Declassified Recomp Survival Guide, portada">
</p>

<h1 align="center">TNRP's Declassified Recomp Survival Guide</h1>

<p align="center">
  <b>Un libro de texto gratuito sobre recompilación estática, escrito a partir del código y los registros de The Nimbus Recompilation Project.</b><br>
  Primera edición · diciembre de 2026 · 10 capítulos · 222 páginas
</p>

<p align="center">
  <a href="https://nimbusrecomp.org/textbook/es/"><b>Leer en línea</b></a> ·
  <a href="TNRP-Declassified-Recomp-Survival-Guide-es.pdf"><b>PDF</b></a> ·
  <a href="TNRP-Declassified-Recomp-Survival-Guide-es.md"><b>Markdown</b></a> ·
  <a href="https://nimbusrecomp.org/">nimbusrecomp.org</a>
</p>

<p align="center">
  <a href="../../README.md">Edición en inglés</a>
</p>

---

## Qué es este libro

Este libro reúne lo que The Nimbus Recompilation Project (TNRP) aprendió al convertir juegos de consola en programas nativos. Los juegos vienen de cuatro consolas (GameCube, Game Boy Advance, PSP y PlayStation 2), y todos funcionan sobre un único motor compartido: un renderizador, un host por consola y un lanzador, en Linux, Windows y Android. El código propio de cada juego se eleva de antemano a código nativo y envía comandos tipados directamente a ese renderizador. Nada se emula.

Cada capítulo se escribió a partir del código y los registros del proyecto. Cuando un capítulo da un número, se midió en uno de los propios juegos del proyecto, y el capítulo dice qué se midió y en qué. Cuando imprime código, el código está sin cambios y se indican su archivo y sus números de línea.

## Tres formas de leerlo

| Edición | Ideal para |
|---|---|
| **[Lector web](https://nimbusrecomp.org/textbook/es/)** | Leer en un navegador: un libro que pasa páginas, con doble página en equipos de escritorio, una página a la vez con deslizamiento en teléfonos, una vista de lectura de una sola página, listados de código plegables, contenido y búsqueda en todo el texto |
| **[PDF](TNRP-Declassified-Recomp-Survival-Guide-es.pdf)** | Leer sin conexión e imprimir: 222 páginas con la portada, el contenido, números de página y marcadores para cada parte y cada capítulo |
| **[Markdown](TNRP-Declassified-Recomp-Survival-Guide-es.md)** | Asistentes de IA, búsqueda y herramientas de texto: el libro entero en un solo archivo, con encabezados, tablas y cada listado de código como bloque delimitado |

## Contenido

### Parte I · Fundamentos
Por qué recompilar, y la única regla que decide si un port es rápido: nada emulado.

1. **Por qué la recompilación estática: lo que puede ser un juego nativo.** Lo que gana un juego nativo sobre un motor compartido: 24 juegos en tres plataformas, juego cruzado en línea, modos multijugador que los juegos nunca tuvieron, mods, paquetes de texturas construidos a partir del propio juego y una velocidad que supera a la del emulador que al principio iba por delante.
2. **Deja atrás la caja: por qué un emulador recompilado va lento.** Elevar la CPU es necesario y está muy lejos de ser suficiente. Adónde se va el tiempo de fotograma cuando el hardware de la consola viene a cuestas, y cómo la vía directa y nativa lo recupera.

### Parte II · Poner un juego en marcha
De un disco o una ROM a un núcleo nativo que combate, y luego a un núcleo rápido sin tirones por shaders.

3. **Del disco al primer combate jugable.** La ruta del Nimbus Lifter en las cuatro consolas: la admisión, el ejecutable, las importaciones y los huecos, la elevación y la compilación, y el primer combate real.
4. **Cómo acelerar un núcleo elevado.** Mide primero, corrige la arquitectura, añade rutas rápidas, escribe nativas a mano donde el perfil lo indique y termina con PGO y BOLT, sin perder ni un solo bit de exactitud.
5. **Cero tirones por shaders.** Cada pipeline de GPU que un juego pueda necesitar se construye antes del fotograma 1: conjuntos de arranque independientes del contenido, filas de shader rápidas, una pasada de primera apertura y una cosecha en cuatro dispositivos.

### Parte III · Imagen y sonido
Paquetes de texturas HD construidos a partir del propio juego, y el audio y las cinemáticas que lo acompañan.

6. **Cómo crear paquetes de texturas HD.** Enumera cada textura de forma estática, captura el alfa antes de reescalar, construye másteres 4x y luego cinco paquetes en formatos de GPU.
7. **Sonido y cinemáticas.** Un sonido idéntico en un PC y en un teléfono: el audio de cada consola reproducido con exactitud en aritmética entera sobre tiempo virtual, el audio como parte del determinismo y de cada estado guardado, el decodificador correcto elegido por una herramienta y fotogramas HD sustituidos en las propias cinemáticas del juego.

### Parte IV · Publicación
Juego en línea entre plataformas, versiones que nunca rompen los juegos anteriores y un solo motor publicado como varias apps.

8. **Cómo llevar en línea un juego recompilado.** Un código nativo determinista es todo lo que necesita el juego en línea: lockstep de entradas para los juegos de consola, rollback al estilo GGPO para las apps independientes de GBA, x86-64 y arm64 idénticos bit a bit, estados iniciales de Quick Match, cables link y conexión inalámbrica ad hoc llevados al juego en línea, y la caza de las desincronizaciones que se escapan.
9. **Publicar sin romper los juegos anteriores.** Añadir un juego sin mover ninguno de los ya publicados: regístralo en un solo commit, mantén su comportamiento tras su propio id, demuestra que los juegos anteriores no cambian jugándolos y ejecuta una cadena de publicación que rechaza todo lo que no pueda vincular al código fuente congelado.
10. **De una app a tres.** Apps independientes desde un solo árbol de código fuente: una fila por app, un generador, instalaciones lado a lado y todas las apps en línea sobre la misma infraestructura.

## Cómo está construido cada capítulo

Todos los capítulos tienen el mismo esqueleto, así que encuentras el mismo tipo de material en el mismo lugar:

- un mapa del capítulo y un diagrama;
- las secciones que enseñan el método;
- **Trampas que costaron horas reales**: los errores que le costaron tiempo al proyecto, con el lugar donde ocurrió cada uno;
- **Lo que puedes copiar ya mismo**: las ideas para llevar a tu propio proyecto;
- código de referencia, impreso línea por línea con su ruta de archivo y sus números de línea.

## Aviso

TNRP's Declassified Recomp Survival Guide. Primera edición, diciembre de 2026. © 2026 The Nimbus Recompilation Project.

Los títulos de juegos mencionados en este libro son marcas comerciales de sus respectivos propietarios. Ni este libro ni el proyecto están afiliados a ellos ni cuentan con su respaldo. No se incluyen ni se distribuyen datos de juegos.

## Licencia

Consulta [LICENSE](../../LICENSE).
