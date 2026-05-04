#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>

namespace {
Preferences prefs;

String normalizeMac(String mac) {
  mac.trim();
  mac.toUpperCase();
  return mac;
}
} // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Ambil MAC address ESP32 yang sedang dipakai.
  const String deviceMac = normalizeMac(WiFi.macAddress());

  // Baca data MAC yang sebelumnya disimpan sebagai "registered_mac".
  prefs.begin("mac-registry", true);
  const bool hasRegisteredMac = prefs.isKey("registered_mac");
  const String registeredMac = hasRegisteredMac
                                   ? normalizeMac(prefs.getString("registered_mac", ""))
                                   : "";
  prefs.end();

  Serial.println("=== CEK REGISTRASI MAC ESP32 ===");
  Serial.print("MAC ESP ini      : ");
  Serial.println(deviceMac);

  if (!hasRegisteredMac || registeredMac.isEmpty()) {
    Serial.println("Status           : BELUM TERDAFTAR (tidak ada data di NVS)");
    return;
  }

  Serial.print("MAC terdaftar    : ");
  Serial.println(registeredMac);

  if (deviceMac == registeredMac) {
    Serial.println("Status           : SUDAH TERDAFTAR (MAC cocok)");
  } else {
    Serial.println("Status           : TIDAK TERDAFTAR (MAC berbeda)");
  }
}

void loop() {
  delay(2000);
}
