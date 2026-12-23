<div align="center">
 
# ⚽ Goltronic
 
### Pinball para dois jogadores, com palhetas de verdade e placar eletrônico.
 
*Duas placas Arduino, dois sensores infravermelhos e uma bola que não perdoa.*
 
![Arduino](https://img.shields.io/badge/Arduino-Mega%20%2B%20Uno-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-embarcado-00599C?logo=cplusplus&logoColor=white)
![Status](https://img.shields.io/badge/status-protótipo%20funcional-brightgreen)
![CESAR School](https://img.shields.io/badge/CESAR%20School-ADS%20·%201º%20período-E4002B)
 
<img src="imagens/mesa.png" alt="Mesa do Goltronic durante uma partida de teste" width="560">
 
</div>
 
---
 
## 🎯 A ideia
 
O Goltronic mistura **pinball** e **futebol de mesa**. Cada jogador defende uma ponta do campo com duas palhetas mecânicas, acionadas por gatilhos externos. A bola quica entre obstáculos (alguns deles com teclas de um notebook aposentado no topo) e, quando entra no gol, **um sensor infravermelho marca o ponto para o adversário**, na hora, no placar eletrônico.
 
Quem chegar a **3 pontos** primeiro vence. O placar final fica aceso por 3 segundos e a partida recomeça sozinha.
 
## 🧠 Como funciona
 
```
        ┌───────────────────────┐          ┌───────────────────────┐
        │  MEGA (esquerda)      │  serial  │  UNO (direita)        │
        │  • guarda o placar    │◄────────►│  • mostra o número    │
        │  • decide a vitória   │  2 fios  │  • avisa o gol        │
        │  • sensor + display   │  + GND   │  • sensor + display   │
        └───────────────────────┘          └───────────────────────┘
```
 
| Lado | Quando a bola entra... | O que acontece |
|---|---|---|
| Esquerdo | no gol da esquerda | O Mega soma um ponto para a **direita** e manda o novo número ao Uno |
| Direito | no gol da direita | O Uno envia um aviso curto e o Mega soma um ponto para a **esquerda** |
 
**Placa mestre, placa ajudante.** Só o Mega guarda o placar. O Uno não tem contador próprio: ele exibe o que recebe, o que evita placares desencontrados.
 
**Trava anti-ponto-duplo.** Bola parada na frente do sensor vale **um** gol. Depois de pontuar, o sensor fica "surdo" por 3 segundos (o tempo de pegar a bola) e só reabre se o caminho estiver livre.
 
## 🧰 Materiais
 
| Quantidade | Item |
|---|---|
| 1 | Arduino Mega 2560 |
| 1 | Arduino Uno |
| 2 | Módulos sensores infravermelhos TCRT5000 (4 pinos) |
| 2 | Mostradores de 7 segmentos, cátodo comum |
| 1+ | Resistores em série com o mostrador (usamos 1 em cada lado) |
| — | Protoboard, jumpers, 2 cabos USB |
| — | Mesa impressa em 3D, palhetas, gatilhos, bola clara |
 
## 🔌 Montagem
 
**Em cada placa** (as duas seguem o mesmo padrão):
 
| Pino do Arduino | Liga em |
|---|---|
| 2 a 8 | Segmentos A a G do mostrador |
| 10 | D0 do TCRT5000 |
| 5V / GND | VCC / GND do sensor |
| GND | COM do mostrador (cátodo comum) |
 
**Entre as placas:**
 
```
MEGA  pino 12 ──────► pino 11  UNO
MEGA  pino 11 ◄────── pino 12  UNO
MEGA  GND     ──────  GND      UNO
```
 
> ⚠️ Os fios 11 e 12 **cruzam**. Una só os GNDs. **Nunca ligue o 5V de uma placa no 5V da outra.**
 
## 🚀 Como rodar
 
1. Abra `mestre_mega/mestre_mega.ino` no Arduino IDE, selecione **Arduino Mega or Mega 2560** e a porta COM da placa, e envie.
2. Abra `secundario_uno/secundario_uno.ino`, selecione **Arduino Uno** e a outra porta COM, e envie.
3. Aperte o **reset da Mega**. Os dois mostradores devem exibir `0`.
 
### Antes do primeiro jogo
 
- **Nível do sensor.** Envie `Serial.println(digitalRead(10));` em uma placa e passe a bola na frente. Se o valor cai para `0`, use `NIVEL_DETECTA = LOW`; se sobe para `1`, use `HIGH`. Ajuste nos dois códigos.
- **Sensibilidade.** Gire o parafuso azul de cada módulo até o LED do módulo acender só com a bola.
- **Mostrador.** Se o 8 acender mas os números saírem tortos, rode um teste que acende um pino por vez, anote o segmento aceso em cada pino e corrija o vetor `PINOS`.
 
## ⚙️ Personalize
 
| Quero mudar... | Constante | Onde |
|---|---|---|
| Pontos para vencer (até 7) | `PONTOS_VITORIA` | Mega |
| Tempo de espera entre gols | `ESPERA_GOL` | Mega e Uno |
| Tipo de mostrador | `CATODO_COMUM` | Mega e Uno |
| Nível de detecção do sensor | `NIVEL_DETECTA` | Mega e Uno |
 
## 🧪 Histórico do projeto
 
1. **Simulação no Tinkercad** com sensor ultrassônico HC-SR04.
2. **Bancada** com o ultrassônico. Surgiram leituras instáveis e pontos duplicados, o que gerou a trava de gol.
3. **TCRT5000** em cada gol, com leitura digital de presença e espera de 3 segundos entre gols.
 
<details>
<summary>Ver o circuito simulado (versão inicial)</summary>
 
<img src="imagens/circuito_tinkercad.png" alt="Circuito simulado no Tinkercad com HC-SR04" width="480">
 
</details>
 
## ⚠️ Limitações conhecidas
 
- O TCRT5000 tem **alcance de poucos centímetros**: o sensor precisa ficar junto ao trajeto da bola.
- Bolas escuras refletem pouco infravermelho, e luz solar forte pode atrapalhar. Teste longe da janela.
- Posicione o sensor no **final da canaleta do gol**: ali a bola chega amortecida e, nos testes qualitativos, a detecção foi praticamente total. A medição quantitativa fica para um estudo de caso futuro.
 
## 🗺️ Próximos passos
 
- [ ] Estudo de caso: medir a taxa de detecção com a bola em várias velocidades
- [ ] Testar uma barreira de feixe (emissor e receptor frente a frente) no lugar do refletivo
- [ ] Efeitos de som e luz na comemoração do gol
- [ ] Placar com dois dígitos e modo "melhor de 3"
 
## 👥 Equipe
 
Projeto de sete estudantes do 1º período de Análise e Desenvolvimento de Sistemas da **CESAR School**, nas disciplinas de Introdução à Computação e Sistemas Digitais.
 
| Nome | Contato |
|---|---|
| [Nome] | [e-mail] |
| [Nome] | [e-mail] |
| [Nome] | [e-mail] |
| [Nome] | [e-mail] |
| [Nome] | [e-mail] |
| [Nome] | [e-mail] |
| [Nome] | [e-mail] |
 
## 📄 Licença
 
[Defina a licença antes de publicar. Se o projeto virar produto, considere manter o repositório privado.]
