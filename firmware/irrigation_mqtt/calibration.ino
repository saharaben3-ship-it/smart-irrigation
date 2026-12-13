// calibration.ino
// Code pour calibrer le capteur de sol (valeur brute ADC)
// Placer la sonde dans l'air (sec) puis dans l'eau (humide)

#define SOIL_PIN 6

void setup() {
  Serial.begin(115200);
  Serial.println("Calibration du capteur de sol...");
  Serial.println("Plongez la sonde dans l'air (sec) ou dans l'eau (humide).");
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  Serial.print("Valeur brute (raw) = ");
  Serial.println(raw);
  
  // Conseil : notez la valeur la plus haute (AIR) et la plus basse (EAU)
  delay(1000); 
}
