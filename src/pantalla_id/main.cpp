#include <Arduino.h>
#include <MCUFRIEND_kbv.h>

// Identificacion de la pantalla TFT (shield MCUFRIEND) del Arduino Mega 2560.
// Lee el ID del controlador y lo saca por el serie.
// Monitor serie: 115200 baudios (el que trae configurado platformio.ini).

MCUFRIEND_kbv tft;

const char *nombreControlador(uint16_t id) {
  switch (id) {
    case 0x9325: return "ILI9325";
    case 0x9328: return "ILI9328";
    case 0x9341: return "ILI9341";
    case 0x9481: return "ILI9481";
    case 0x9486: return "ILI9486";
    case 0x9488: return "ILI9488";
    case 0x7789: return "ST7789V";
    case 0x7735: return "ST7735";
    default:     return "desconocido";
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("=== Identificacion de pantalla (MCUFRIEND_kbv) ===");

  uint16_t id = tft.readID();

  Serial.print("readID()      -> 0x");
  Serial.println(id, HEX);

  if (id == 0x0000 || id == 0xFFFF) {
    Serial.println("Lectura invalida. Diagnostico con readReg(0x00):");
    Serial.print("readReg(0x00) -> 0x");
    Serial.println(tft.readReg(0x00), HEX);
    Serial.println("Revisa que el shield este bien encastrado en el Mega.");
    return;
  }

  if (id == 0xD3D0) {
    Serial.println("0xD3D0: pantalla de solo escritura, no deja leer el ID.");
    Serial.println("Suele ser un ILI9341: se prueba con 0x9341.");
    id = 0x9341;
  }

  Serial.print("Controlador   -> ");
  Serial.print(nombreControlador(id));
  Serial.print(" (0x");
  Serial.print(id, HEX);
  Serial.println(")");

  tft.begin(id);
  Serial.print("Resolucion    -> ");
  Serial.print(tft.width());
  Serial.print(" x ");
  Serial.println(tft.height());
  Serial.println("Listo: copia el ID que aparece arriba.");
}

void loop() {
}
