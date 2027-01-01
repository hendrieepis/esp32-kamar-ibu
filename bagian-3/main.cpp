// Bagian 3: relay, ditambahkan ke bagian 2
#include "deepseek.h"
#include "perintah.h"

const int PIN_LAMPU = 48;
const int PIN_MAKAN = 21, PIN_MINUM = 47, PIN_OBAT = 38;
const int PIN_KIPAS = 41;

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
    // Bagian 2: tiga LED
    "Alat \"makan\", \"minum\", \"obat\": tiga lampu pengingat. 1 menyala kalau belum dilakukan, 0 mati kalau sudah. "
    "Ubah cuma yang disebut. Hari baru: ketiganya 1. "
    // Bagian 3: relay
    "Alat \"kipas\": 1 menyala, 0 mati. Kegerahan: 1. Kedinginan atau meriang: 0. "
    "Meriang sekaligus gerah: 0. "
    "Mau tidur bukan alasan mematikan kipas: jangan tulis kipas. "
    ;

Perintah kini;  // keadaan alat sekarang

// Keadaan alat (dan sensor, kalau ada) diubah jadi kata-kata.
String bacaKeadaan() {
  String s = "";
  s += "Alat sekarang: ";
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
  gerakkan();
  sambungWiFi();
}

void loop() {
  String kalimat = bacaKetikan();
  if (kalimat != "") jalankan(kalimat);
  delay(20);
}
