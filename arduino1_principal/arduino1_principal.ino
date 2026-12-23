Mestre mega
 · INO
// GOLTRONIC - Placa MESTRE (Arduino Mega, lado esquerdo)
// Guarda o placar dos dois jogadores, decide a vitória e mostra o lado esquerdo.
#include <SoftwareSerial.h>
SoftwareSerial conversa(11, 12);   // RX, TX
 
const bool CATODO_COMUM = true;            // true = cátodo comum, false = ânodo comum
const byte PINO_SENSOR = 10;               // saída D0 do TCRT5000
const int NIVEL_DETECTA = LOW;             // LOW ou HIGH, conforme o teste do sensor
const unsigned long ESPERA_GOL = 3000;     // ms de espera depois de um gol
const int PONTOS_VITORIA = 3;              // quem chegar aqui vence (máximo 7)
 
// Pino de cada segmento, na ordem A B C D E F G
const byte PINOS[7] = {2, 3, 4, 5, 6, 7, 8};
 
const char* NUMEROS[8] = {"ABCDEF", "BC", "ABDEG", "ABCDG",
                          "BCFG", "ACDFG", "ACDEFG", "ABC"};
int p1 = 0;   // placar da esquerda (Mega)
int p2 = 0;   // placar da direita (Uno)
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
 
  if (p1 == PONTOS_VITORIA || p2 == PONTOS_VITORIA) {   // alguém venceu
    delay(3000);
    p1 = 0;
    p2 = 0;
    atualizar();
    while (conversa.available()) conversa.read();  // ignora gols da pausa
  }
}
 
void setup() {
  for (int pino = 2; pino <= 8; pino++) pinMode(pino, OUTPUT);
  pinMode(PINO_SENSOR, INPUT);
  Serial.begin(9600);
  conversa.begin(9600);
  atualizar();
}
 
void loop() {
  // sensor da DIREITA avisou: ponto da ESQUERDA
  if (conversa.available() && conversa.read() == 'G') ponto(1);
 
  bool perto = (digitalRead(PINO_SENSOR) == NIVEL_DETECTA);
  bool livre = !perto;
 
  if (!golRegistrado) {
    if (perto) {
      golRegistrado = true;
      ponto(2);                    // sensor da ESQUERDA: ponto da DIREITA
      ultimoGol = millis();        // começa a contar a espera
    }
  } else {
    // libera só depois da espera E com o caminho livre
    if (millis() - ultimoGol >= ESPERA_GOL && livre) golRegistrado = false;
  }
  delay(20);
}
 