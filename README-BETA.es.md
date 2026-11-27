# Prism Beta — interfaz de David

Una adaptación de la interfaz de escritorio sobre el código original de **Prism Launcher**.
Mantiene su gestión de instancias y cuentas y añade una presentación con tarjetas, navegación lateral,
temas de la comunidad, edición de skins y una integración experimental con el motor Rust de Horizon.

Es un fork en desarrollo; no es una actualización oficial ni una versión aprobada por el equipo de Prism.
La aplicación real usa **C++ y Qt Widgets**. La propuesta inicial en React/Tailwind no es el programa instalado.

## Documentación

- [Crear, instalar y personalizar temas](docs/TEMAS.md).
- [Motor Rust Horizon: configuración y límites](docs/HORIZON.md).
- [Compilación y estructura del código](docs/DESARROLLO.md).
- [Créditos de los temas](CREDITOS-TEMAS.md).
- [Licencias del proyecto original](COPYING.md).

## Funciones de la beta

| Apartado | Qué hace |
| --- | --- |
| Instancias | Muestra las instalaciones reales; crear/importar, buscar, seleccionar y lanzar |
| Pestañas superiores | Instancias muestra todas; Mods, Clients, Modded y Textures filtran grupos con esos nombres |
| Acciones | Conserva las acciones originales para editar, abrir carpetas, copiar, exportar y eliminar |
| Cuentas | Usa la autenticación Microsoft y la gestión de cuentas de Prism |
| Temas | Paletas de la comunidad y tres temas nuevos de David, con créditos y licencias |
| Skins | Biblioteca, subida a la cuenta y editor dentro del gestor de skins |
| Hardware | CPU, GPU, RAM y almacenamiento del equipo |
| Rust | Arranque experimental de una instancia compatible con Horizon |

Las tarjetas de ejemplo de la propuesta visual no son partidas incluidas. Las pestañas vacías no descargan
mods automáticamente: asigna las instancias a los grupos correspondientes mediante **Cambiar grupo**.
El indicador de RAM muestra el consumo **del sistema**, no la memoria asignada al juego ni la de un servidor.

## Instalación local

La instalación de desarrollo de David está en `G:\Proyectos\Prisma launcher\app`.
Abre `prismlauncher.exe`; sus temas, instancias y configuración se mantienen en esa instalación.
Antes de sustituir una versión, cierra el launcher y conserva una copia de sus datos.

Para una instalación distribuida, se necesitan el ejecutable, las bibliotecas Qt y las dependencias,
además de los recursos de Prism. Copiar solo el `.exe` a otro PC no basta.
Este repositorio no promete un instalador publicado ni incluye las cuentas o partidas de David.

## Uso

### Instancias y cuentas

1. Crea una instancia o importa tu modpack desde **Add Instance / Añadir instancia**.
2. Añade tu cuenta desde **Cuentas → Gestionar cuentas** mediante el flujo original de Microsoft.
3. Selecciona la instancia y pulsa **Lanzar**.

Una cuenta offline no equivale a iniciar sesión con Microsoft. Los tokens y `accounts.json` son datos privados;
no se publican en GitHub. Si distribuyes un fork independiente, revisa la configuración OAuth y las condiciones
del proyecto antes de publicar: esta adaptación no concede el uso de credenciales de terceros.

### Crear, editar y subir skins

Abre **Cuentas → Gestionar skins**. En **Seleccionar y subir** puedes importar una PNG y elegir el modelo
clásico o slim. **Crear / editar skin** abre el editor dentro del mismo gestor.

El editor tiene lápiz, borrador, relleno, cuentagotas, color, deshacer, vista 3D y variantes de temporada.
Guarda el resultado como PNG; se añade a la biblioteca y queda seleccionado, conservando el modelo clásico
o slim que elegiste. Pulsa **Subir skin** para enviarlo a tu cuenta. Guardar una PNG por sí solo no cambia
tu skin en Minecraft.
El editor externo XArt es opcional y solo se abre si está instalado.

### Temas

Selecciona un tema en **Temas**. Aurora, Nebulosa y Atardecer son los temas nuevos de David.
Puedes editarlos y compartirlos bajo su licencia MIT. Sigue [la guía de personalización](docs/TEMAS.md).
Los temas ajenos conservan sus licencias originales; la adaptación no cambia su autoría.

### Horizon

En **Ajustes → Rust / Java**, selecciona la instancia que usará Rust. Las demás conservan Java.
El motor exige la versión de Minecraft que declara su API; actualmente se trabaja con 26.3.
Los mundos nativos se guardan aparte. Consulta [la guía de Horizon](docs/HORIZON.md) antes de importar mods o mundos.

## Estado y límites

Esta beta cambia varias pantallas nativas y mantiene código del launcher original. No se ha certificado
la totalidad de versiones de Minecraft, mods, GPUs, temas ni sistemas operativos.
El trabajo y las pruebas de esta adaptación se realizan en Windows x64.
No se garantiza equivalencia exacta con el vídeo conceptual ni paridad total del motor Rust con Java.

La supervisión del servidor Solaris/AMP no está integrada en esta beta.
Las funciones de publicación, actualizaciones y distribución deben revisarse antes de una release pública.

## Autoría y contribuciones

- **Prism Launcher y colaboradores de MultiMC**: base del launcher; ver los avisos de cada archivo.
- **David**: adaptación de la interfaz e integración de esta beta.
- **Autores de los temas comunitarios**: ver [CREDITOS-TEMAS.md](CREDITOS-TEMAS.md).
- **Horizon y sus colaboradores**: motor Rust, licencia MIT; su código y avisos se mantienen separados.
- **XArt / Gangstos**: editor externo opcional; conservar su licencia al distribuirlo.

Puedes proponer cambios, corregir errores y personalizar el proyecto respetando sus licencias.
Para informar de un fallo incluye la versión de la beta, Windows/GPU, pasos para reproducirlo, resultado esperado
y una captura. Revisa los registros y elimina tokens, nombres de cuenta y datos personales antes de adjuntarlos.
