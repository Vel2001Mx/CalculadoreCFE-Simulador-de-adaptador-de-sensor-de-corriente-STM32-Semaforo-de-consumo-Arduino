# ¿A dónde va tu electricidad?

Herramienta web gratuita (y prototipo opcional con Arduino) desarrollada para **Cálculo Integral (UADY)** que te permite estimar cuánto consume cada aparato de tu casa, cómo se construye tu recibo de la CFE por escalones y qué porcentaje cubre el apoyo del gobierno frente a la tarifa DAC.

## Cómo funciona

La aplicación (`index.html`) funciona completamente en tu navegador (HTML + CSS + JavaScript, sin servidor) y aplica cuatro ideas de cálculo integral:

1. **Consumo de cada aparato:** Calcula la energía diaria como potencia constante por tiempo (`W × cantidad × horas / 1000`) y la multiplica por 30 días para obtener los kWh del mes.
2. **Integración numérica (Enchufe inteligente simulado):** Simula un enchufe ESP32 + sensor ACS712 (127 V, FP = 0.95) que toma muestras cada $\Delta t$ minutos (1 a 60 min) durante 24 h. Aproxima la energía con la **regla del trapecio**, grafica potencia $P(t)$ y energía acumulada $E(t)$, y compara contra una referencia de 1 minuto para advertir si hay error por *aliasing* (> 5 %).
3. **Cobro por tramos (Integral por partes):** Reparte los kWh del mes en básico (hasta 75 kWh), intermedio (hasta el tope de la tarifa elegida) y excedente, sumando el área de cada escalón (con mínimo facturable de 25 kWh si hay consumo) más 16 % de IVA.
4. **Apoyo gubernamental:** Calcula la diferencia entre lo que pagarías en tarifa DAC (cargo fijo + $/kWh sin subsidio) y tu tarifa doméstica. Si rebasas el límite DAC de tu tarifa, el apoyo pasa a cero y cobra con tarifa DAC.

---

## Instrucciones de uso (`index.html`)

### 1. Abrir la página
- Descarga `index.html` y ábrelo con doble clic en **Chrome, Edge, Firefox o Safari**.
- *Nota:* Si vas a conectar el **Arduino físico**, debes abrirlo en **Google Chrome o Microsoft Edge de computadora** directamente desde el archivo (`file://`), un servidor local (`http://localhost`) o un sitio `https://` (la API Web Serial no funciona en celulares ni dentro de vistas previas embebidas).

### 2. Elegir tu tarifa
- En **Tarifa doméstica de tu recibo**, selecciona la que aparece en tu recibo de la CFE (`1`, `1A`, `1B`, `1C`, `1D`, `1E` o `1F`). Por defecto está seleccionada `1F` (límite DAC de 2,500 kWh/mes).

### 3. Agregar tus aparatos
- Escribe en el campo **Aparato** o tócalo para ver la lista de **22 equipos comunes**. Al elegir uno se llenan sus watts y horas típicas al día (puedes editarlos).
- Si tu equipo no está en la lista, escribe su nombre y captura sus **Watts**, **Horas al día** y **Cantidad**.
- Pulsa **Agregar**. Tu lista y tarifa se guardan automáticamente en el navegador (`localStorage`).

### 4. (Opcional) Simular medición con el Enchufe inteligente
- En el panel **Enchufe inteligente: medición directa (simulador)** elige uno de los 7 aparatos, el intervalo de lectura (`1` a `60` min) y la velocidad.
- Pulsa **Iniciar medición (24 h simuladas)** o **Completar el día** para ver las gráficas de $P(t)$ y $E(t)$ y el cálculo por regla del trapecio.
- Pulsa **Guardar en la base de datos** (se almacena localmente en 3 tablas: `dispositivos`, `sesiones` y `lecturas`, máx. 6 sesiones) y luego **Usar en la calculadora** para enviarlo con sus horas equivalentes ($E_{\text{Wh}} / P_{\text{pico}}$).

### 5. Revisar resultados y consejos
- **Totales superiores:** kWh al día, kWh al mes y total mensual estimado con IVA.
- **Barra de consumo:** Muestra si estás en tramo básico (verde), intermedio (amarillo) o excedente (rojo), además de qué tan cerca estás del límite DAC.
- **Apoyo del gobierno y desglose:** Tabla con cada tramo, subtotal, IVA y porcentaje de subsidio frente a DAC.
- **Qué aparato consume más:** Ranking ordenado de mayor a menor gasto.
- **Consejos de ahorro:** Si pasas de la mitad de la barra (50 %), se muestran consejos generales o recomendaciones personalizadas con Claude (si la página corre en un entorno con acceso a la API).

### 6. (Opcional) Conectar el semáforo físico con Arduino
1. Carga `semaforo.ino` en tu **Arduino Uno o Nano** (LED verde en `D8`, amarillo en `D9`, rojo en `D10` con resistencias de 220 Ω a `GND`, y buzzer pasivo en `D11` a `GND`).
2. Cierra el Monitor Serial del Arduino IDE (solo un programa puede usar el puerto a la vez).
3. En la página, pulsa **Conectar semáforo** y selecciona el puerto USB de tu placa (9600 baudios).
4. Los LEDs replicarán la barra en vivo: **verde** (`< 35 %`), **amarillo** (`35 % – 50 %`) y **rojo** (`> 50 %`, con 3 pitidos una sola vez al cruzar la mitad).

---

## Archivos del proyecto

| Archivo | Descripción |
| :--- | :--- |
| `index.html` | Aplicación principal (calculadora, enchufe inteligente simulado, recibo, consejos y Web Serial). |
| `carpeta arduino` | Código para Arduino Uno/Nano que recibe el nivel (0–100) y controla los LED y el buzzer. |
| `index solo arduino.html` | Simulador web del semáforo sin necesidad de hardware físico. |
| `rastreador-electricidad-uady.html` | Herramienta local para probar y calibrar un Arduino real conectado por USB. |
