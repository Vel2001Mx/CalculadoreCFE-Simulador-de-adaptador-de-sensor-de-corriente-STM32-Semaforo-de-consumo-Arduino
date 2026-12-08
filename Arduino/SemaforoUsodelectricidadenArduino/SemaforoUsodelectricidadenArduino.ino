// Semaforo de consumo - UADY, Calculo Integral
// La pagina web envia un numero de 0 a 100 (posicion del marcador de la barra)
// terminado en salto de linea, por ejemplo "63\n".
//   nivel < 35        -> LED verde
//   35 <= nivel <= 50 -> LED amarillo
//   nivel > 50        -> LED rojo y 3 pitidos (una sola vez al pasar de 50)

const int LED_VERDE = 8;
const int LED_AMARILLO = 9;
const int LED_ROJO = 10;
const int BUZZER = 11;

int nivel = 0;
bool avisado = false;

void setup() {
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.setTimeout(50);
  Serial.println("LISTO");
}

void loop() {
  if (Serial.available()) {
    String linea = Serial.readStringUntil('\n');
    linea.trim();
    if (linea.length() > 0) {
      nivel = constrain(linea.toInt(), 0, 100);
      Serial.print("OK nivel=");
      Serial.print(nivel);
      Serial.print(" led=");
      Serial.println(nivel < 35 ? "VERDE" : (nivel <= 50 ? "AMARILLO" : "ROJO"));
    }
  }

  digitalWrite(LED_VERDE, nivel < 35);
  digitalWrite(LED_AMARILLO, nivel >= 35 && nivel <= 50);
  digitalWrite(LED_ROJO, nivel > 50);

  if (nivel > 50 && !avisado) {
    for (int i = 0; i < 3; i++) {
      tone(BUZZER, 1000, 150);
      delay(250);
    }
    avisado = true;
    Serial.println("BUZZER");
  }
  if (nivel <= 50) avisado = false;
}