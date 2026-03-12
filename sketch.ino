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
