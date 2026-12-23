#include <SoftwareSerial.h>
SoftwareSerial conversa(11, 12);   // RX, TX

const bool CATODO_COMUM = true;
const int LIMITE_GOL = 15;                 // cm
const unsigned long ESPERA_GOL = 3000;     // ms de espera depois de um gol

// Pino de cada segmento, na ordem A B C D E F G
const byte PINOS[7] = {2, 3, 4, 5, 6, 7, 8};

const char* NUMEROS[8] = {"ABCDEF", "BC", "ABDEG", "ABCDG",
                          "BCFG", "ACDFG", "ACDEFG", "ABC"};
int p1 = 0;   // placar da esquerda (Arduino 1)
int p2 = 0;   // placar da direita (Arduino 2)
bool golRegistrado = false;        // true = esperando o tempo passar
unsigned long ultimoGol = 0;

void mostrar(int n) {
  for (int i = 0; i < 7; i++) {
    bool aceso = strchr(NUMEROS[n], 'A' + i) != NULL;
    if (CATODO_COMUM) digitalWrite(PINOS[i], aceso ? HIGH : LOW);
    else              digitalWrite(PINOS[i], aceso ? LOW : HIGH);
  }
}

void atualizar() {
  mostrar(p1);
  conversa.write('0' + p2);        // manda o placar da direita
  Serial.print(p1);
  Serial.print(" x ");
  Serial.println(p2);
}

void ponto(int jogador) {
  if (jogador == 1) p1++;
  if (jogador == 2) p2++;
  atualizar();

  if (p1 == 7 || p2 == 7) {        // alguém venceu
    delay(3000);
    p1 = 0;
    p2 = 0;
    atualizar();
    while (conversa.available()) conversa.read();  // ignora gols da pausa
  }
}

void setup() {
  for (int pino = 2; pino <= 9; pino++) pinMode(pino, OUTPUT);
  pinMode(10, INPUT);
  Serial.begin(9600);
  conversa.begin(9600);
  atualizar();
}

void loop() {
  // sensor da DIREITA avisou: ponto da ESQUERDA
  if (conversa.available() && conversa.read() == 'G') ponto(1);

  digitalWrite(9, LOW);
  delayMicroseconds(2);
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalWrite(9, LOW);
  long t = pulseIn(10, HIGH, 30000);
  float cm = t * 0.0343 / 2;

  bool perto = (t > 0 && cm < LIMITE_GOL);
  bool livre = (t == 0 || cm > LIMITE_GOL + 5);

  if (!golRegistrado) {
    if (perto) {
      golRegistrado = true;
      ponto(2);                    // sensor da ESQUERDA: ponto da DIREITA
      ultimoGol = millis();        // começa a contar os 3 segundos
    }
  } else {
    // libera só depois dos 3 s E com o caminho livre
    if (millis() - ultimoGol >= ESPERA_GOL && livre) golRegistrado = false;
  }
  delay(60);
}

#include <SoftwareSerial.h>
SoftwareSerial conversa(11, 12);   // RX, TX

const bool CATODO_COMUM = true;
const int LIMITE_GOL = 15;                 // cm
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
  for (int pino = 2; pino <= 9; pino++) pinMode(pino, OUTPUT);
  pinMode(10, INPUT);
  Serial.begin(9600);
  conversa.begin(9600);
  mostrar(0);
}

void loop() {
  if (conversa.available()) {
    char c = conversa.read();
    if (c >= '0' && c <= '7') mostrar(c - '0');
  }

  digitalWrite(9, LOW);
  delayMicroseconds(2);
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalWrite(9, LOW);
  long t = pulseIn(10, HIGH, 30000);
  float cm = t * 0.0343 / 2;

  bool perto = (t > 0 && cm < LIMITE_GOL);
  bool livre = (t == 0 || cm > LIMITE_GOL + 5);

  if (!golRegistrado) {
    if (perto) {
      golRegistrado = true;
      ultimoGol = millis();        // começa a contar os 3 segundos
      conversa.write('G');         // avisa o Mega: ponto da ESQUERDA
      Serial.println("Sensor da direita viu a bola");
    }
  } else {
    if (millis() - ultimoGol >= ESPERA_GOL && livre) golRegistrado = false;
  }
  delay(60);
}