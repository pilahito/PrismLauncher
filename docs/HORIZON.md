# Horizon en Prism Beta

Integración de David con el motor Rust de [Horizon](https://github.com/horizon-rust/horizon).
Horizon y sus colaboradores conservan la autoría y su licencia MIT. Prism conserva su licencia GPL-3.0.
No se incluyen recursos de Mojang en el código ni se convierten mods Java en mods Rust.

## Uso

En Ajustes → Rust / Java → Rust · Horizon, selecciona una instancia de la versión que admite el motor
(actualmente 26.3), el ejecutable `horizon-client`, la carpeta de Horizon y un JDK 25.
`horizon-prepare` debe estar junto al ejecutable. Guarda los ajustes y usa Lanzar en esa instancia.
Las demás instancias siguen usando Java. «Desactivado — usar Java» restaura el comportamiento original.
En Windows, la ventana del juego aparece como **Minecraft · Rust**, con un bloque de Minecraft como icono.
El motor sigue siendo Horizon; esta presentación no implica que sea una edición oficial de Minecraft.

El primer arranque importa los archivos instalados por Prism. Los campos de instalación alternativa y
server.jar se dejan vacíos; solo se usan para importar desde el launcher oficial en vez de Prism.
Los mundos de Rust viven en `<instancia>/horizon/saves`, separados de los mundos Java.
Los registros de preparación y ejecución aparecen en la consola de Prism.

## Contrato

Se usa la [Launch API 0.1](https://github.com/horizon-rust/horizon/blob/main/docs/api/launch.md):

- La autenticación y renovación de la cuenta siguen siendo las originales de Prism.
- Se exige una cuenta Microsoft con licencia Java y sesión normal en línea.
- Se consulta `--launch-api` en ambos ejecutables y se verifica la versión de Minecraft y las opciones.
- `horizon-prepare --check` valida los recursos; si faltan, se ejecuta `--prepare --complete --prism-dir`.
- La sesión se entrega mediante `--session-stdin`, nunca mediante argumentos ni archivos persistentes.
- Cancelación, PID, estado de juego y errores se conectan con las tareas de lanzamiento de Prism.

La API es experimental. No se garantiza compatibilidad con mods Forge/Fabric, versiones distintas,
profiler Java, comandos personalizados de Java ni todas las funciones de Minecraft original.
El selector elige una instancia a la vez. No importa mundos existentes automáticamente.

## Procedencia

Código consultado y descargado: `horizon-rust/horizon`, revisión
`c09ecc9b0cb965f22a6fd389daaa5db76bdddb25`.
El código permanece en `../terceros/Horizon` respecto a la carpeta del proyecto fuente.
Los binarios oficiales se verifican con SHA-256 y la firma Ed25519 de `SHA256SUMS` antes de extraerlos.
Conservar `LICENSE` y los avisos de las dependencias al distribuir Horizon.

Para compilar desde ese código en un entorno de Visual Studio con Rust:

```powershell
cargo build --locked --profile fast -p horizon-client -p horizon-prepare -j 2
```

Usar caché y destino en G:, y seleccionar los ejecutables de `target/fast` en ajustes.
