# Crear, instalar y personalizar temas

Puedes personalizar esta beta y compartir tus cambios. Los temas nuevos de David tienen licencia MIT:
permiten usar, modificar y redistribuir, conservando el aviso de autoría y licencia.
Los temas de terceros mantienen **su propia licencia**; consulta su carpeta y [los créditos](../CREDITOS-TEMAS.md).

## Temas nuevos

| Tema | Aspecto | Autor | Licencia |
| --- | --- | --- | --- |
| David · Aurora | Verde oscuro con acentos menta | David | MIT |
| David · Nebulosa | Violeta oscuro con acentos lavanda | David | MIT |
| David · Atardecer | Marrón oscuro con acentos ámbar | David | MIT |

![Aurora en Prism Beta](images/aurora-final.png)

Más capturas: [Nebulosa](images/nebulosa-final.png) y [Atardecer](images/atardecer-final.png).

Están en `community-themes/themes/`. El instalador conserva las carpetas existentes, incluidas tus modificaciones:

```powershell
.\instalar-temas.ps1 -CarpetaTemas 'G:\Proyectos\Prisma launcher\app\themes'
```

## Instalar un tema

1. Abre **Carpetas → Temas para Widgets** en el launcher.
2. Copia allí la carpeta completa del tema. `theme.json` debe estar directamente dentro de esa carpeta,
   por ejemplo `themes/MiTema/theme.json`, sin otro directorio anidado.
3. Reinicia el launcher para que descubra el tema nuevo.
4. Selecciónalo en **Temas** o en los ajustes de apariencia. La selección se aplica al momento.

Los temas de iconos se instalan por separado, desde **Carpetas → Tema de Icono**.

## Crear uno a partir de los nuevos

1. Duplica `David-Aurora` y llama a la copia `MiTema`.
2. Cambia `name` dentro de `theme.json` para reconocerlo en el selector.
3. Edita los colores con un editor de texto y guarda como UTF-8. JSON necesita comillas dobles y no admite comentarios.
4. Conserva `LICENSE` y añade en `README.md` tu nombre y qué cambiaste.
5. Instala la copia y comprueba todas las pantallas, menús, selecciones y mensajes de error.

No necesitas recompilar Prism para cambiar una paleta.

### Paleta mínima de ejemplo

```json
{
  "name": "Mi tema",
  "widgets": "Fusion",
  "colors": {
    "Window": "#101b1a",
    "WindowText": "#f3f4f6",
    "Base": "#182a27",
    "AlternateBase": "#213a34",
    "Text": "#f3f4f6",
    "Button": "#213a34",
    "ButtonText": "#f3f4f6",
    "Highlight": "#24664b",
    "HighlightedText": "#ffffff",
    "Link": "#5ee6ad",
    "ToolTipBase": "#182a27",
    "ToolTipText": "#f3f4f6"
  }
}
```

| Campo | Qué cambia |
| --- | --- |
| `Window`, `WindowText` | Fondo general y texto de ventanas |
| `Base`, `Text` | Fondos y texto de listas y campos |
| `AlternateBase` | Filas alternas y superficies secundarias |
| `Button`, `ButtonText` | Botones normales |
| `Highlight`, `HighlightedText` | Selección y texto seleccionado |
| `Link` | Enlaces y algunos acentos |
| `ToolTipBase`, `ToolTipText` | Ayudas al pasar el ratón |
| `logColors` | Colores por nivel de la consola; ver los temas completos |

Comprueba el contraste de cada pareja de fondo y texto. Como objetivo, usa al menos 4,5:1 para texto normal,
según la [referencia de contraste de W3C](https://www.w3.org/WAI/WCAG22/Understanding/contrast-minimum.html).
Algunos controles personalizados conservan acentos cian de la beta: cambiar la paleta no modifica todos los
colores que estén escritos directamente en el código.

## Cambiar bordes y otros detalles

Los estilos avanzados usan **Qt Style Sheets (QSS)**; consulta la [referencia oficial de Qt](https://doc.qt.io/qt-6/stylesheet-reference.html).
Añade `"qssFilePath": "themeStyle.css"` al JSON y crea ese archivo dentro del tema:

```css
QLineEdit {
    border: 1px solid palette(mid);
    border-radius: 6px;
    padding: 5px;
}
QLineEdit:focus {
    border: 1px solid palette(highlight);
}
```

Usar `palette(...)` ayuda a respetar los colores del tema. Evita reglas globales como `QWidget { ... }`
si solo quieres cambiar un control, porque también afectan a los diálogos y sus hijos.
Prueba tamaños de ventana pequeños, elementos desactivados y texto largo.

## Compartir en GitHub

Incluye la carpeta con `theme.json`, los estilos/recursos si los hay, `README.md`, `LICENSE` y una captura.
Indica el autor original si has adaptado otro tema y tu contribución, por ejemplo:
«Tema original de X; adaptación para Prism Beta por Y».
No incluyas cuentas, registros, mundos ni archivos del juego en el paquete.

## Si no aparece o no cambia

- Revisa la ubicación y la sintaxis de `theme.json` y reinicia el launcher.
- Confirma que no haya dos temas con el mismo nombre visible.
- Si editas un tema ya seleccionado, cambia a otro y vuelve a seleccionarlo; reinicia si sigue en caché.
- Si un control ignora el color, comprueba si tiene QSS propio o un color fijo en `BetaShell.h`,
  `VideoBeta.h` o `MainWindow.cpp`. Eso requiere un cambio de código y recompilación.
- Si el instalador no reemplaza un tema existente, es intencionado: copia tu versión con otro nombre.
