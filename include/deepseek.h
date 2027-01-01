// Menyambung Wi-Fi dan bertanya ke DeepSeek. Dipakai semua bagian, tidak perlu diubah.
#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "secrets.h"

extern const uint8_t awal[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t akhir[] asm("_binary_x509_crt_bundle_end");

inline void sambungWiFi() {
  Serial.println("Menyambung Wi-Fi...");
  WiFi.begin(WIFI_NAMA, WIFI_SANDI);
  for (int i = 0; i < 150 && WiFi.status() != WL_CONNECTED; i++) delay(100);
  Serial.println(WiFi.status() == WL_CONNECTED ? "Siap! Ketik satu kalimat, lalu tekan Enter."
                                               : "Wi-Fi belum tersambung. Cek secrets.h.");
}

// `surat` mengenalkan alatnya, `isi` berisi keadaan kamar dan kalimatnya.
// Hasilnya jawaban DeepSeek, atau kosong kalau gagal.
inline String tanyaDeepSeek(const char *surat, const String &isi) {
  if (WiFi.status() != WL_CONNECTED) { Serial.println("Tidak ada internet."); return ""; }

  WiFiClientSecure client;
  client.setCACertBundle(awal, akhir - awal);  // memastikan itu benar-benar DeepSeek
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(15000);
  http.begin(client, "https://api.deepseek.com/chat/completions");
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + DEEPSEEK_API_KEY);

  JsonDocument tanya;
  tanya["model"] = "deepseek-flash";
  tanya["thinking"]["type"] = "disabled";
  tanya["response_format"]["type"] = "json_object";
  tanya["max_tokens"] = 150;
  tanya["messages"][0]["role"] = "system";
  tanya["messages"][0]["content"] = surat;
  tanya["messages"][1]["role"] = "user";
  tanya["messages"][1]["content"] = isi;
  String badan;
  serializeJson(tanya, badan);

  unsigned long mulai = millis();
  int kode = http.POST(badan);
  String jawaban;
  if (kode == 200) {
    JsonDocument jawab;
    deserializeJson(jawab, http.getString());
    jawaban = jawab["choices"][0]["message"]["content"] | "";
  }
  http.end();
  Serial.printf("[%d, %lu ms] %s\n", kode, millis() - mulai, jawaban.c_str());
  if (kode == 401) Serial.println("Kunci API ditolak.");
  else if (kode == 402) Serial.println("Saldo habis.");
  else if (kode != 200) Serial.println("DeepSeek tidak bisa ditanya.");
  return jawaban;
}

// Kalimat yang diketik di Serial Monitor, atau kosong.
inline String bacaKetikan() {
  if (!Serial.available()) return "";
  String kalimat = Serial.readStringUntil('\n');
  kalimat.trim();
  return kalimat.substring(0, 200);
}
