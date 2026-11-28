#include <Arduino.h>

// Definiciones específicas según la arquitectura detectada
#if defined(ARDUINO_ARCH_AVR)
  // Configuración para Arduino Mega 2560
  #define NOMBRE_PLACA "Arduino Mega 2560 R3"
  #define PIN_LED LED_BUILTIN // Pin 13
  #define TIEMPO_BLINK 1000   // Parpadeo lento (1 segundo)

#elif defined(ARDUINO_ARCH_ESP32)
  // Configuración para ESP32 WROOM-32
  #define NOMBRE_PLACA "ESP32 DevKit V2 (WROOM-32)"
  #define PIN_LED 2           // La mayoría de DevKits usan el GPIO 2 para el LED azul
  #define TIEMPO_BLINK 250    // Parpadeo rápido (0.25 segundos)

#else
  #error "Placa no soportada en este proyecto"
#endif

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);

  // Pequeña pausa para dar tiempo a abrir el Monitor Serie
  delay(1500);
  Serial.println("=================================");
  Serial.print("Sistema iniciado en: ");
  Serial.println(NOMBRE_PLACA);
  Serial.println("=================================");
}

void loop() {
  digitalWrite(PIN_LED, HIGH);
  delay(TIEMPO_BLINK);
  digitalWrite(PIN_LED, LOW);
  delay(TIEMPO_BLINK);

  Serial.print("Latido desde -> ");
  Serial.println(NOMBRE_PLACA);
}
