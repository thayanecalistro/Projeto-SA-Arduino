// C++ code
//

#include <Servo.h>

const int PINO_BUZZER      = 2;
const int PINO_BOTAO_SAIDA = 3; 
const int PINO_SERVO       = 4;
const int PINO_LED_VERM    = 5;
const int PINO_LED_VERD    = 6;
const int PINO_LDR         = A0;

// Ordem dos pinos do visor: {pino 7 = C, pino 8 = E, pino 9 = D, pino 10 = G, pino 11 = F, pino 12 = B, pino 13 = A}
const int pinosDisplay[7] = {7, 8, 9, 10, 11, 12, 13};

// Mapa para display ANODO COMUM (0 = acende, 1 = apaga) na ordem {C, E, D, G, F, B, A}
const byte mapaDigitos[8][7] = {
  {0, 0, 0, 1, 0, 0, 0}, // 0
  {0, 1, 1, 1, 1, 0, 1}, // 1
  {1, 0, 0, 0, 1, 0, 0}, // 2
  {0, 1, 0, 0, 1, 0, 0}, // 3
  {0, 1, 1, 0, 0, 0, 1}, // 4
  {0, 1, 0, 0, 0, 1, 0}, // 5
  {0, 0, 0, 0, 0, 1, 0}, // 6
  {0, 1, 1, 1, 1, 0, 0}  // 7
};

const int LIMITE_VAGAS    = 7;
const int ANGULO_FECHADA  = 0;
const int ANGULO_ABERTA   = 90;
const int LIMIAR_BLOQUEIO = 400;

Servo cancela;

int carrosDentro = 0;
bool carroBloqueandoAnterior = false;
bool botaoSaidaAnterior = HIGH;

void atualizarDisplay(int numero){
  for(int i = 0; i < 7; i++){
    digitalWrite(pinosDisplay[i], mapaDigitos[numero][i]);
  }
}

void abrirEFecharCancela() {
  cancela.write(ANGULO_ABERTA);
  digitalWrite(PINO_LED_VERM, LOW);
  digitalWrite(PINO_LED_VERD, HIGH);

  delay(2500);

  // Apaga o LED verde, desce a cancela e faz o LED vermelho piscar
  digitalWrite(PINO_LED_VERD, LOW);
  int passo = (ANGULO_ABERTA >= ANGULO_FECHADA) ? -1 : 1;
  bool ledVermEstado = HIGH;

  for (int ang = ANGULO_ABERTA; ang != ANGULO_FECHADA; ang += passo) {
    cancela.write(ang);
    digitalWrite(PINO_LED_VERM, ledVermEstado);
    ledVermEstado = !ledVermEstado;
    delay(25);
  }

  cancela.write(ANGULO_FECHADA);
  digitalWrite(PINO_LED_VERM, HIGH);
}
void setup() {
  pinMode(PINO_BUZZER, OUTPUT);
  pinMode(PINO_BOTAO_SAIDA, INPUT_PULLUP);
  pinMode(PINO_LED_VERM, OUTPUT);
  pinMode(PINO_LED_VERD, OUTPUT);


  Serial.begin(9600);


  for (int i = 0; i < 7; i++) {
    pinMode(pinosDisplay[i], OUTPUT);
  }


  cancela.attach(PINO_SERVO);
  cancela.write(ANGULO_FECHADA);
  delay(200);


  carrosDentro = 0;
  for (int i = 0; i < 7; i++) {
    digitalWrite(pinosDisplay[i], mapaDigitos[carrosDentro][i]);
  }


  digitalWrite(PINO_LED_VERM, HIGH);
  digitalWrite(PINO_LED_VERD, LOW);


  // Espera a leitura do LDR estabilizar e guarda o estado inicial antes do loop
  delay(200);
  carroBloqueandoAnterior = (analogRead(PINO_LDR) < LIMIAR_BLOQUEIO);
}

void loop() {
  int leituraLDR = analogRead(PINO_LDR);
  Serial.println(leituraLDR);


  bool carroBloqueandoAtual = (leituraLDR < LIMIAR_BLOQUEIO);


  if (carroBloqueandoAtual && !carroBloqueandoAnterior) {
    if (carrosDentro < LIMITE_VAGAS) {
      carrosDentro++;


      for (int i = 0; i < 7; i++) {
        digitalWrite(pinosDisplay[i], mapaDigitos[carrosDentro][i]);
      }


      tone(PINO_BUZZER, 1200, 150);
      delay(170);
      tone(PINO_BUZZER, 1600, 150);


      abrirEFecharCancela();
    } else {
      cancela.write(ANGULO_FECHADA);
      digitalWrite(PINO_LED_VERM, HIGH);
      digitalWrite(PINO_LED_VERD, LOW);


      for (int i = 0; i < 3; i++) {
        tone(PINO_BUZZER, 450, 180);
        delay(240);
      }
    }
  }
    carroBloqueandoAnterior = carroBloqueandoAtual;


  bool botaoSaidaAtual = digitalRead(PINO_BOTAO_SAIDA);
  if (botaoSaidaAnterior == HIGH && botaoSaidaAtual == LOW) {
    if (carrosDentro > 0) {
      carrosDentro--;


      for (int i = 0; i < 7; i++) {
        digitalWrite(pinosDisplay[i], mapaDigitos[carrosDentro][i]);
      }


      tone(PINO_BUZZER, 1000, 120);
      delay(140);
      tone(PINO_BUZZER, 750, 150);


      abrirEFecharCancela();
    }
    delay(200);
  }
  botaoSaidaAnterior = botaoSaidaAtual;
}
  