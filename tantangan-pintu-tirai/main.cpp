// Tantangan: sensor pintu dan tirai, ditambahkan ke bagian 6
#include "deepseek.h"
#include "perintah.h"
#include "dht11.h"

const int PIN_LAMPU = 48;
const int PIN_MAKAN = 21, PIN_MINUM = 47, PIN_OBAT = 38;
const int PIN_KIPAS = 41;
const int PIN_BUZZER = 42;
const int PIN_SUHU = 2, PIN_GELAS = 5;
const int PIN_MATI = 39, PIN_PANGGIL = 1;
const int PIN_PINTU = 7;   // saklar magnet: satu kaki ke pin 7, satu ke GND
const int PIN_TIRAI = 15;  // kabel sinyal servo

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
    // Bagian 4: buzzer
    "Alat \"bunyi\": berapa kali buzzer berbunyi. Minta dipanggilkan orang: 1. Butuh pertolongan segera: 3. "
    // Bagian 5: sensor suhu
    "Suhu kamar di atas 30 derajat berarti panas. Gelas di atas 45 derajat berarti minumannya masih panas. "
    "Suhu dipakai untuk menjawab, bukan alasan mengubah alat. "
    // Tantangan: sensor pintu dan tirai
    "Sensor pintu memberi tahu pintu terbuka atau tertutup. "
    "Alat \"tirai\": 1 terbuka, 0 tertutup. Mau tidur: 0. "
    ;

Perintah kini;  // keadaan alat sekarang
volatile bool dibatalkan = false;

// Dibaca 16 kali lalu dirata-rata, supaya angkanya tidak goyang.
float derajatLM35() {
  long jumlah = 0;
  for (int i = 0; i < 16; i++) jumlah += analogReadMilliVolts(PIN_GELAS);
  return jumlah / 16 / 10.0;  // 10 milivolt = 1 derajat
}

// Keadaan alat (dan sensor, kalau ada) diubah jadi kata-kata.
String bacaKeadaan() {
  String s = "";
  static float suhu = NAN, lembap = NAN;
  if (!bacaDht11(PIN_SUHU, suhu, lembap)) { delay(1100); if (!bacaDht11(PIN_SUHU, suhu, lembap)) suhu = lembap = NAN; }
  s += "Sensor: ";
  if (isnan(suhu)) s += "suhu kamar tidak terbaca";
  else s += "suhu kamar " + String(suhu, 0) + " derajat, lembap " + String(lembap, 0) + " persen";
  float gelas = derajatLM35();
  if (gelas > 110) s += ", suhu gelas tidak terbaca";  // tidak masuk akal: cek kabelnya
  else s += ", gelas " + String(gelas, 0) + " derajat";
  s += digitalRead(PIN_PINTU) == LOW ? ", pintu tertutup" : ", pintu terbuka";
  s += ". ";
  s += "Alat sekarang: ";
  s += "warna [" + String(kini.merah) + "," + String(kini.hijau) + "," + String(kini.biru) + "]";
  s += ", makan " + String(kini.makan) + ", minum " + String(kini.minum) + ", obat " + String(kini.obat);
  s += ", kipas " + String(kini.kipas);
  s += ", tirai " + String(kini.tirai);
  return s + ". ";
}

void gerakkan() {
  rgbLedWrite(PIN_LAMPU, kini.merah / 3, kini.hijau / 3, kini.biru / 3);  // dibagi 3 supaya tidak silau
  digitalWrite(PIN_MAKAN, kini.makan);
  digitalWrite(PIN_MINUM, kini.minum);
  digitalWrite(PIN_OBAT, kini.obat);
  digitalWrite(PIN_KIPAS, kini.kipas);
  ledcWrite(PIN_TIRAI, kini.tirai ? 1638 : 819);  // 2 milidetik terbuka, 1 milidetik tertutup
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
  if (dibatalkan) return;  // tombol "matikan semua" ditekan waktu menunggu
  if (!periksa(jawaban.c_str(), kini)) {                              // 3. periksa
    Serial.println("Jawabannya aneh. Alatnya tidak diubah.");
    return;
  }
  gerakkan();                                                         // 4. gerakkan
  Serial.println(kini.pesan.c_str());
}

void matikanSemua() {
  rgbLedWrite(PIN_LAMPU, 0, 0, 0);
  for (int pin : {PIN_MAKAN, PIN_MINUM, PIN_OBAT, PIN_KIPAS}) digitalWrite(pin, LOW);
  ledcWrite(PIN_BUZZER, 0);
  dibatalkan = true;
}

// Berjalan sendiri di samping loop(), jadi tombolnya tetap bekerja
// waktu internet putus atau DeepSeek belum menjawab.
void jagaTombol(void *) {
  bool memanggil = false, mematikan = false;
  while (true) {
    bool mati = digitalRead(PIN_MATI) == LOW;
    if (mati && !mematikan) matikanSemua();
    mematikan = mati;
    bool ditekan = digitalRead(PIN_PANGGIL) == LOW;
    if (ditekan != memanggil) ledcWrite(PIN_BUZZER, ditekan ? 512 : 0);
    memanggil = ditekan;
    delay(20);
  }
}

void setup() {
  Serial.begin(115200);
  for (int pin : {PIN_MAKAN, PIN_MINUM, PIN_OBAT}) pinMode(pin, OUTPUT);
  pinMode(PIN_KIPAS, OUTPUT);
  ledcAttach(PIN_BUZZER, 2000, 10);  // nada 2000 Hz
  pinMode(PIN_MATI, INPUT_PULLUP);
  pinMode(PIN_PANGGIL, INPUT_PULLUP);
  pinMode(PIN_PINTU, INPUT_PULLUP);
  ledcAttach(PIN_TIRAI, 50, 14);     // servo: 50 kali sedetik
  gerakkan();
  xTaskCreate(jagaTombol, "tombol", 4096, NULL, 1, NULL);
  sambungWiFi();
}

void loop() {
  if (dibatalkan) { dibatalkan = false; kini = Perintah(); gerakkan(); }
  String kalimat = bacaKetikan();
  if (kalimat != "") jalankan(kalimat);
  delay(20);
}
