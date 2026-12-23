// GOLTRONIC - Placa SECUNDÁRIA (Arduino Uno, lado direito)
// Mostra o número que o mestre manda e avisa quando o sensor dela vê a bola.
#include <SoftwareSerial.h>
SoftwareSerial conversa(11, 12);   // RX, TX

const bool CATODO_COMUM = true;            // true = cátodo comum, false = ânodo comum
const byte PINO_SENSOR = 10;               // saída D0 do TCRT5000
const int NIVEL_DETECTA = LOW;             // LOW ou HIGH, conforme o teste do sensor
const unsigned long ESPERA_GOL = 3000;     // ms de espera depois de um gol

// Pino de cada segmento, na ordem A B C D E F G
const byte PINOS[7] = {2, 3, 4, 5, 6, 7, 8};

const char* NUMEROS[8] = {"ABCDEF", "BC", "ABDEG", "ABCDG",
                          "BCFG", "ACDFG", "ACDEFG", "ABC"};
bool golRegistrado = false;        // true = esperando o tempo passar
unsigned long ultimoGol = 0;

void mostrar(int n) {
  for (int i = 0; i < 7; i++) {
    bool aceso = strchr(NUMEROS[n], 'A' + i) != NULL;
    if (CATODO_COMUM) digitalWrite(PINOS[i], aceso ? HIGH : LOW);
    else              digitalWrite(PINOS[i], aceso ? LOW : HIGH);
  }
}

void setup() {
  for (int pino = 2; pino <= 8; pino++) pinMode(pino, OUTPUT);
  pinMode(PINO_SENSOR, INPUT);
  Serial.begin(9600);
  conversa.begin(9600);
  mostrar(0);
}

void loop() {
  if (conversa.available()) {
    char c = conversa.read();
    if (c >= '0' && c <= '7') mostrar(c - '0');
  }

  bool perto = (digitalRead(PINO_SENSOR) == NIVEL_DETECTA);
  bool livre = !perto;

  if (!golRegistrado) {
    if (perto) {
      golRegistrado = true;
      ultimoGol = millis();        // começa a contar a espera
      conversa.write('G');         // avisa o Mega: ponto da ESQUERDA
      Serial.println("Sensor da direita viu a bola");
    }
  } else {
    if (millis() - ultimoGol >= ESPERA_GOL && livre) golRegistrado = false;
  }
  delay(20);
}
