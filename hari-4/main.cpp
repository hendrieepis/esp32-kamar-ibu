// Hari 4: panggil Kayla (buzzer)
#include "deepseek.h"
#include "perintah.h"

const int PIN_LAMPU = 48;
const int PIN_MAKAN = 21, PIN_MINUM = 47, PIN_OBAT = 38;
const int PIN_KIPAS = 41;
const int PIN_BUZZER = 42;

const char SURAT[] =
    "Kamu menemani Ibu di kamarnya. Kamu mengatur alat lewat papan ESP32-S3. "
    "Alat dan sensormu cuma yang disebut di surat ini. Selain itu belum ada: "
    "bilang belum ada, jangan menebak dan jangan mengaku sudah melakukannya. "
    "Jawab selalu dengan JSON berisi: "
    "{\"warna\":[0,0,0],\"makan\":0,\"minum\":0,\"obat\":0,\"kipas\":0,\"bunyi\":0,\"pesan\":\"Halo, Bu!\"}. "
    "Warna: lampu kamar, yaitu merah, hijau, biru, masing-masing 0 sampai 255, mati berarti [0,0,0]. "
    "Mau membaca: putih terang. "
    "Mau tidur: oranye redup, tiap angka paling banyak 40. "
    "Makan, minum, obat: tiga lampu pengingat. 1 menyala kalau belum dilakukan, 0 mati kalau sudah. "
    "Ubah cuma yang disebut Ibu. Hari baru: ketiganya 1. "
    "Kipas: 1 menyala, 0 mati. Ibu kegerahan: 1. Ibu kedinginan atau meriang: 0. "
    "Bunyi: berapa kali buzzer memanggil Kayla. 1 kalau Ibu minta dipanggilkan, "
    "3 kalau Ibu butuh pertolongan segera, selain itu 0. "
    "Pesan: bahasa Indonesia yang hangat, paling banyak 60 huruf, tanpa emoji, jangan memberi saran obat. "
    "Alat yang tidak berhubungan dengan kalimat Ibu, tulis sama seperti sekarang.";

Perintah kini;  // keadaan alat sekarang

// Keadaan alat sekarang, dalam kata-kata.
String bacaKeadaan() {
  String s = "Alat sekarang: ";
  s += "warna [" + String(kini.merah) + "," + String(kini.hijau) + "," + String(kini.biru) + "]";
  s += ", makan " + String(kini.makan) + ", minum " + String(kini.minum) + ", obat " + String(kini.obat);
  s += ", kipas " + String(kini.kipas);
  return s + ". ";
}

void gerakkan() {
  rgbLedWrite(PIN_LAMPU, kini.merah / 3, kini.hijau / 3, kini.biru / 3);  // dibagi 3 supaya tidak silau
  digitalWrite(PIN_MAKAN, kini.makan);
  digitalWrite(PIN_MINUM, kini.minum);
  digitalWrite(PIN_OBAT, kini.obat);
  digitalWrite(PIN_KIPAS, kini.kipas);
  for (int i = 0; i < kini.bunyi; i++) {
    ledcWrite(PIN_BUZZER, 512); delay(200);
    ledcWrite(PIN_BUZZER, 0);   delay(200);
  }
}

void jalankan(const String &kalimat) {
  String keadaan = bacaKeadaan();                                     // 1. baca, ubah jadi kata
  Serial.println(keadaan);
  String jawaban = tanyaDeepSeek(SURAT, keadaan + "Kalimat: " + kalimat);  // 2. kirim
  if (jawaban == "") return;
  if (!periksa(jawaban.c_str(), kini)) {                              // 3. periksa
    Serial.println("Jawabannya aneh. Alatnya tidak diubah.");
    return;
  }
  gerakkan();                                                         // 4. gerakkan
  Serial.println(kini.pesan.c_str());
}

void setup() {
  Serial.begin(115200);
  for (int pin : {PIN_MAKAN, PIN_MINUM, PIN_OBAT}) pinMode(pin, OUTPUT);
  pinMode(PIN_KIPAS, OUTPUT);
  ledcAttach(PIN_BUZZER, 2000, 10);  // nada 2000 Hz
  gerakkan();
  sambungWiFi();
}

void loop() {
  String kalimat = bacaKetikan();
  if (kalimat != "") jalankan(kalimat);
  delay(20);
}
