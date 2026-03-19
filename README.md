# Projeto: Monitor de Distância com Sensor Ultrassônico e ESP32 

Este repositório contém o projeto de um sistema de medição de distância desenvolvido para a plataforma **ESP32**. O sistema utiliza um sensor ultrassônico (HC-SR04) para calcular a proximidade de objetos e aciona um alerta visual (LED) quando algo se aproxima além de um limite de segurança definido.

VIDEO: [SENSOR ULTRASONICO](https://www.youtube.com/watch?v=55pA5r4vkG0)
---

## 📝 Descrição do Projeto
O objetivo desta atividade é realizar a leitura de dados digitais e medir o tempo de resposta de pulsos sonoros usando o ESP32. 
- O sensor emite um pulso ultrassônico e mede o tempo que o "eco" leva para retornar.
- O código converte esse tempo em centímetros.
- Se a distância medida for menor que o **limiar de 20 cm**, o sistema acende o LED vermelho indicando alerta de proximidade.
- O status e as distâncias lidas são exibidos em tempo real no **Monitor Serial**.

## 🛠️ Hardware Necessário
| Componente | Quantidade |
| :--- | :---: |
| Placa ESP32 (DevKit V1) | 1 |
| Sensor Ultrassônico (HC-SR04) | 1 |
| LED Vermelho | 1 |
| Resistor (220Ω ou 330Ω) | 1 |
| Protoboard | 1 |
| Jumpers (Macho-Fêmea e Macho-Macho) | 6 |

## 🔌 Esquema de Ligação
As conexões foram configuradas seguindo as cores dos jumpers utilizados na montagem física:

1. **Sensor Ultrassônico (HC-SR04):**
   - **VCC:** Cabo **Roxo**, conectado ao pino **VIN** do ESP32.
   - **Trig (Gatilho):** Cabo **Azul**, conectado à **GPIO 5**.
   - **Echo (Retorno):** Cabo **Laranja**, conectado à **GPIO 18**.
   - **GND:** Cabo **Verde Escuro**, conectado ao pino **GND** esquerdo do ESP32.

2. **LED de Alerta (na Protoboard):**
   - **Anodo (perna longa):** Cabo **Cinza**, conectado à **GPIO 4**.
   - **Catodo (perna curta):** Conectado ao resistor, que por sua vez vai ao cabo **Verde Claro** ligado ao **GND** direito do ESP32.

## 💻 Configuração do Ambiente
1. Instale a **Arduino IDE**.
2. No menu `Preferências`, adicione a URL: 
   `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
3. Instale o pacote **esp32** no `Gerenciador de Placas`.
4. Selecione o modelo correto da sua placa em `Ferramentas > Placa`.

## 📜 Código Fonte
```cpp
/*
 * Projeto: Monitor de Distância com Sensor Ultrassônico
 * Autores: Vitor Miguel, Kauan, Davi de Almeida
 * Instituição: Fieb Aldeia da Serra
 */

// Definição dos pinos baseados na montagem
const int TRIG = 33;     
const int ECHO = 35;        
const int PINO_LED_PROX = 32;



void setup() {
  Serial.begin(115200);

 pinMode(TRIG, OUTPUT);    
  pinMode(ECHO, INPUT);       
  pinMode(PINO_LED_PROX, OUTPUT); 

  digitalWrite(TRIG, LOW);
}

void loop() {
  

float atual = pega_distancia();

  Serial.print("Ta batendo: ");
  Serial.print(atual);
  Serial.println(" cm");

  if (atual > 0 && atual <= 10) {
    Serial.println("tem aproximação!");
    digitalWrite(PINO_LED_PROX, HIGH);
    delay(500); 
  }
  else {
    Serial.println("Suave... monitorando.");
    digitalWrite(PINO_LED_PROX, LOW);
  }

  delay(1000);
}

float pega_distancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long tempo = pulseIn(ECHO, HIGH, 30000);

  float cm = (tempo / 2.0) * 0.0343;

  return cm;
}
