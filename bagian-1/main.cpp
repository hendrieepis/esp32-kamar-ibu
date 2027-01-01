// Bagian 1: LED RGB (WS2812)
#include "deepseek.h"
#include "perintah.h"

const int PIN_LAMPU = 48;

const char SURAT[] =
    // Surat dasar
    "Kamu mengatur alat di kamar lewat papan ESP32-S3. "
    "Alat dan sensormu cuma yang disebut di surat ini. Selain itu belum ada: "
    "bilang belum ada, jangan menebak dan jangan mengaku sudah melakukannya. "
    "Jawab selalu dengan JSON berbentuk {\"ubah\":{},\"pesan\":\"\"}. "
    "Isi \"ubah\" cuma alat yang perlu berubah karena kalimat pengguna, beserta angka barunya. "
    "Alat lain jangan ditulis. Cuma bertanya, atau alatnya belum ada: \"ubah\" kosong. "
    "\"pesan\": bahasa Indonesia yang hangat, paling banyak 60 huruf, tanpa emoji, jangan memberi saran obat. "
    // Bagian 1: LED RGB
    "Alat \"warna\": lampu, berisi [merah,hijau,biru], masing-masing 0 sampai 255, mati berarti [0,0,0]. "
    "Diubah cuma kalau pengguna membicarakan lampu, membaca, atau tidur. "
    "Mau membaca: putih terang. Mau tidur: oranye redup, tiap angka paling banyak 40. "
    ;

Perintah kini;  // keadaan alat sekarang

// Keadaan alat (dan sensor, kalau ada) diubah jadi kata-kata.
String bacaKeadaan() {
  String s = "";
  s += "Alat sekarang: ";
  s += "warna [" + String(kini.merah) + "," + String(kini.hijau) + "," + String(kini.biru) + "]";
  return s + ". ";
}

void gerakkan() {
  rgbLedWrite(PIN_LAMPU, kini.merah / 3, kini.hijau / 3, kini.biru / 3);  // dibagi 3 supaya tidak silau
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
  gerakkan();
  sambungWiFi();
}

void loop() {
  String kalimat = bacaKetikan();
  if (kalimat != "") jalankan(kalimat);
  delay(20);
}
