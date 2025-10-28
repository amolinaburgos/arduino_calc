// === Entradas ===
const int dipN1[4] = {10, 11, 12, 13};  // N1 bits 0–3 (LSB → MSB)
const int dipN2[4] = {4, 5, 6, 7};       // N2 bits 0–3 (LSB → MSB)
const int selector = 8;                  // Switch: HIGH = suma, LOW = producto

// === Salidas ===
const int ledResultado[5] = {A5, A4, A3, A2, A1};  // Resultado (LSB → MSB)
const int ledParidad = 3;                          // LED verde: paridad par
const int ledOverflow = 2;                         // LED naranja: overflow

void setup() {
  Serial.begin(9600);
  Serial.println("=== Calculadora Binaria 4 bits ===");

  // Configuración de pines
  for (int i = 0; i < 4; i++) {
    pinMode(dipN1[i], INPUT);  // Resistencias externas pull-down
    pinMode(dipN2[i], INPUT);
  }
  pinMode(selector, INPUT_PULLUP);  // Pull-up interno → HIGH por defecto

  for (int i = 0; i < 5; i++) pinMode(ledResultado[i], OUTPUT);
  pinMode(ledParidad, OUTPUT);
  pinMode(ledOverflow, OUTPUT);
}

void loop() {
  int n1 = 0, n2 = 0;

  // Leer los dos números binarios
  for (int i = 0; i < 4; i++) {
    int b1 = digitalRead(dipN1[i]);
    int b2 = digitalRead(dipN2[i]);
    if (b1 == HIGH) n1 |= (1 << i);
    if (b2 == HIGH) n2 |= (1 << i);
  }

  // Seleccionar operación
  bool operacion = digitalRead(selector);  // HIGH = suma, LOW = producto
  int resultado = operacion ? (n1 + n2) : (n1 * n2);

  // Detectar overflow (más de 5 bits) // cambiar a 4 - 15
  bool overflow = resultado > 31;
  if (overflow) resultado &= 0b11111;  // recorta a 5 bits //

  // Mostrar resultado en LEDs
  for (int i = 0; i < 5; i++)
    digitalWrite(ledResultado[i], (resultado >> i) & 1);

  // Calcular paridad par
  int count = 0;
  for (int i = 0; i < 5; i++) if ((resultado >> i) & 1) count++;
  bool paridadPar = (count % 2 == 0);

  digitalWrite(ledOverflow, overflow);
  digitalWrite(ledParidad, paridadPar);

  // === Mostrar por Monitor Serie ===
  Serial.print("N1=");
  Serial.print(n1);
  Serial.print(" (");
  imprimirBinario(n1, 4);
  Serial.print(")  N2=");
  Serial.print(n2);
  Serial.print(" (");
  imprimirBinario(n2, 4);
  Serial.print(")");

  if (operacion) Serial.print("  -> SUMA  ");
  else Serial.print("  -> PRODUCTO  ");

  Serial.print("Resultado=");
  Serial.print(resultado);
  Serial.print(" (");
  imprimirBinario(resultado, 5);
  Serial.print(")");

  Serial.print("  Overflow=");
  Serial.print(overflow ? "SI" : "no");
  Serial.print("  Paridad=");
  Serial.println(paridadPar ? "PAR" : "IMPAR");

  delay(700);
}

// --- Función auxiliar para imprimir binarios ---
void imprimirBinario(int valor, int bits) {
  for (int i = bits - 1; i >= 0; i--) {
    Serial.print((valor >> i) & 1);
  }
}
