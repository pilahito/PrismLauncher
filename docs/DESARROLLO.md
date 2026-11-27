# Desarrollo y compilación de la beta

## Qué contiene el repositorio

| Ruta | Responsabilidad |
| --- | --- |
| `launcher/ui/MainWindow.cpp` | Ventana, navegación, tarjetas, pestañas, acciones y hardware |
| `launcher/ui/VideoBeta.h` | Marco, botones y elementos visuales propios |
| `launcher/ui/BetaShell.h` | Temas, colores y páginas auxiliares |
| `launcher/ui/BetaSkins.h` | Lienzo, herramientas y previsualización del editor de skins |
| `launcher/ui/dialogs/skins/SkinManageDialog.cpp` | Biblioteca, editor integrado y subida de skins |
| `launcher/ui/themes/` | Carga y aplicación de temas Qt |
| `launcher/ui/pages/global/JavaPage.*` | Ajustes de Rust/Horizon y Java |
| `launcher/minecraft/launch/HorizonLaunch.h` | Adaptador de arranque nativo de Horizon |
| `launcher/minecraft/MinecraftInstance.cpp` | Selección del flujo Java o Rust para la instancia |
| `launcher/minecraft/auth/` | Autenticación original de Prism |
| `community-themes/` | Temas y licencias de sus autores |
| `integrations/horizon/` | Parche local reproducible para el importador Rust |
| `tests/` | Pruebas del proyecto original y sus ampliaciones |

La capa visual se integra con las acciones originales. No debe sustituir la autenticación, inventar
instancias ni mostrar como implementado un control que no realiza ninguna acción.

## Entorno probado

Windows x64, Visual Studio 2022 Build Tools, CMake con Ninja Multi-Config, Qt 6.10.1 para MSVC,
dependencias del manifiesto `vcpkg.json` y JDK 17 para las pequeñas bibliotecas Java de Prism.
Horizon se prepara con JDK 25 y su preparador modificado se compiló con Rust 1.99.1.
Estos son los componentes usados en esta máquina, no una promesa de compatibilidad con todas las versiones.

## Compilar Prism

Clona el repositorio y sus submódulos. Usa una terminal de desarrollo de Visual Studio x64 y define
`VCPKG_ROOT` y `QT_ROOT` con las rutas de tus instalaciones. El preset usa el manifiesto de dependencias:

```powershell
git submodule update --init --recursive
cmake --preset windows_msvc "-DCMAKE_PREFIX_PATH=$env:QT_ROOT"
cmake --build build --config Release --target PrismLauncherBeta -j 2
```

En la instalación de David se reutiliza `build-beta3` en lugar de `build` y la salida es
`build-beta3/Release/prismlauncher.exe`. Si CMake conserva una ruta de Java que ya no existe,
vuelve a configurar `CMAKE_Java_COMPILER`, `CMAKE_Java_ARCHIVE` y `CMAKE_Java_RUNTIME` con rutas válidas.
En Windows usa `/` en las rutas pasadas a CMake para evitar escapes como `\P`.

Para una instalación nueva, configura `CMAKE_INSTALL_PREFIX` con una carpeta vacía y ejecuta:

```powershell
cmake --install build --config Release
```

Revisa las bibliotecas Qt y dependencias que requiere el paquete antes de distribuirlo.
Instala también los temas con `instalar-temas.ps1`. Actualizar el programa no debe reemplazar
`accounts.json`, `prismlauncher.cfg`, instancias, skins ni temas editados por el usuario.
La sesión Microsoft de desarrollo no forma parte del paquete.

## Compilar el preparador Horizon adaptado

El juego se puede usar desde un paquete oficial de Horizon cuya firma se haya verificado.
El preparador incluido en esta instalación se compila desde código, con un arreglo para las
bibliotecas nativas de Prism: descarta los artefactos de otras arquitecturas aunque Prism haya movido
el clasificador al nombre del artefacto Maven.

```powershell
git clone https://github.com/horizon-rust/horizon.git horizon
git -C horizon checkout c09ecc9b0cb965f22a6fd389daaa5db76bdddb25
git -C horizon apply ../integrations/horizon/prism-native-architecture.patch
cargo test --manifest-path horizon/Cargo.toml -p horizon-prepare --lib -j 2
cargo build --manifest-path horizon/Cargo.toml --locked --profile fast -p horizon-prepare -j 2
```

Estos comandos se ejecutan desde la raíz de este repositorio. Para compilar también el cliente,
añade `-p horizon-client` al último comando; esa compilación es mucho más costosa.
Conserva el paquete completo de la misma versión: ejecutables, `research-lock.json`, exportadores y licencias.
El directorio que se configura como raíz de Horizon debe contener esos recursos.
No subas las carpetas `.local`, `target` ni los recursos privados preparados de Minecraft.

## Comprobaciones antes de publicar

1. Compilar la versión Release y revisar los avisos/errores.
2. Abrir una instalación de prueba independiente y comprobar crear/importar una instancia y sus acciones.
3. Cambiar varias veces entre temas, incluyendo menús, diálogos y controles desactivados.
4. Importar una skin 64×64 y otra clásica 64×32; editar, guardar y volver a seleccionarla.
5. Probar Java y Horizon por separado con una cuenta propia, sin publicar tokens ni mundos.
6. Comprobar que los botones de cancelar/cerrar y el estado de instancia se recuperan tras un error.

No todos estos recorridos se han certificado de extremo a extremo. El 27 de noviembre de 2026 se confirmó
el cliente Horizon ejecutándose desde la beta después de resolver el paso de inicio de sesión Microsoft.
El preparador modificado pasó **66 pruebas**, y la preparación real de recursos 26.3 y `--check`
terminaron correctamente. La compilación del cliente Rust completo desde código no se terminó;
para el cliente se usa el paquete oficial firmado de Horizon.

La compilación final de Prism está instalada y coincide por SHA-256 con el ejecutable generado.
Se verificó visualmente el cambio completo de paleta y la retirada de Skins de la navegación lateral.
El editor integrado compila. Las pruebas de importación cubren el registro inmediato, las copias con nombres
distintos, el modelo slim y el rechazo de PNG con dimensiones incorrectas. La subida que cambia una skin
en la cuenta se deja a la decisión del usuario y no se ejecuta como prueba automática.

## Publicación en GitHub

Publica código, documentación, temas, sus licencias y capturas sin datos privados.
No publiques `accounts.json`, configuraciones de la cuenta, registros completos, credenciales OAuth,
mundos, jars de Mojang ni recursos preparados. Conserva los avisos de autoría del código original.
Una release pública necesita una revisión propia del instalador, autenticación y actualizador;
no debe presentarse como actualización oficial de Prism sin aceptación del equipo original.
