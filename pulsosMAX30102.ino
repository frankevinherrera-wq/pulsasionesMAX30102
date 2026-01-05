#include <Wire.h>
#include "MAX30105.h"          
#include "heartRate.h"          

MAX30105 particleSensor;        
float hrvRMSSD = 0;   
long delta = 0;       

#define STORAGE_SIZE 10 
long successDiffs[STORAGE_SIZE]; 
int diffIndex = 0;

void setup() {
  Serial.begin(115200);
  
  // Inicializar sensor
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("No se encontró el sensor. Revisa cables y voltaje.");
    while (1);
  }

  particleSensor.setup(); 
  particleSensor.setPulseAmplitudeRed(0x0A); 
  particleSensor.setPulseAmplitudeIR(0x1F);  
}

void loop() {
  long irValue = particleSensor.getIR();

  if (checkForBeat(irValue) == true) {
    long delta = millis() - lastBeat;
    lastBeat = millis();

    if (delta > 300 && delta < 1500) { 
      long diff = abs(delta - successDiffs[(diffIndex - 1 + STORAGE_SIZE) % STORAGE_SIZE]);
      successDiffs[diffIndex] = diff;
      diffIndex++;
      
      if (diffIndex >= STORAGE_SIZE) diffIndex = 0;

      float sumSq = 0;
      for (int i = 0; i < STORAGE_SIZE; i++) {
        sumSq += pow(successDiffs[i], 2);
      }
      hrvRMSSD = sqrt(sumSq / STORAGE_SIZE);

      Serial.print("BPM:"); Serial.print(60000 / delta);
      Serial.print(" | HRV:"); Serial.println(hrvRMSSD);
    }
  }

  if (irValue < 50000) {
    Serial.println("Coloque el dedo...");
    delay(500);
  }
}