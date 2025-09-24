// Pines del encoder
const int pinA = 33;   // Señal A (verde)
const int pinB = 32;   // Señal B (blanco)
const int pinZ = 35;   // Señal Z (amarillo) -> elegir un pin libre en el ESP32, este pin se activa al completar una vuelta
                       // en otros encoddders rotativos similares puede no estar este cable

volatile long contador = 0;
volatile bool zDetectado = false;

void IRAM_ATTR encoderISR() {
  bool estadoA = digitalRead(pinA);
  bool estadoB = digitalRead(pinB);

  // Dirección: A antes que B = horario, B antes que A = antihorario
  if (estadoA == estadoB) {
    contador++;  // Horario
  } else {
    contador--;  // Antihorario
  }
}

void IRAM_ATTR zISR() {
  // Cuando llega el pulso Z, reinicia el contador
  contador = 0;
  zDetectado = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(pinA, INPUT);
  pinMode(pinB, INPUT);
  pinMode(pinZ, INPUT);

  // Interrupción en flanco de subida de A
  attachInterrupt(digitalPinToInterrupt(pinA), encoderISR, RISING);

  // Interrupción en flanco de subida de Z (un pulso por vuelta)
  attachInterrupt(digitalPinToInterrupt(pinZ), zISR, RISING);

  Serial.println("Demo con índice Z y contador reiniciado");
}

void loop() {
  static long ultimoContador = 0;

  if (contador != ultimoContador) {
    Serial.print("Pulsos: ");
    Serial.print(contador);
    Serial.print(" | Vueltas (parciales): ");
    Serial.println((float)contador / 600.0);  // Ajustar según PPR real
    ultimoContador = contador;
  }

  if (zDetectado) {
    Serial.println(">>> Pulso de índice Z detectado, contador reiniciado <<<");
    zDetectado = false;
  }

  delay(20);
}
