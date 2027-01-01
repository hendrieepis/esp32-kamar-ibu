// Memeriksa jawaban DeepSeek sebelum alatnya digerakkan. Tiap alat menambah satu baris.
#pragma once
#include <ArduinoJson.h>
#include <string>

struct Perintah {
  int merah = 0, hijau = 0, biru = 0;   // 0 sampai 255
  int makan = 0, minum = 0, obat = 0;   // 1 belum, 0 sudah
  int kipas = 0;                        // 1 menyala, 0 mati
  int bunyi = 0;                        // 0 sampai 3 kali
  int tirai = 0;                        // 1 terbuka, 0 tertutup
  std::string pesan;
};

// Benar kalau angkanya bulat dan ada di antara 0 dan paling.
inline bool angka(JsonVariantConst nilai, int paling, int &hasil) {
  if (nilai.isNull()) return true;      // tidak ditulis: biarkan seperti sekarang
  if (!nilai.is<int>() || nilai.as<int>() < 0 || nilai.as<int>() > paling) return false;
  hasil = nilai;
  return true;
}

inline bool warna(JsonVariantConst w, Perintah &p) {
  if (w.isNull()) return true;
  if (w.size() != 3 || w[0].isNull() || w[1].isNull() || w[2].isNull()) return false;
  return angka(w[0], 255, p.merah) && angka(w[1], 255, p.hijau) && angka(w[2], 255, p.biru);
}

// Satu saja yang aneh, semuanya ditolak dan `p` tidak berubah.
inline bool periksa(const char *jawaban, Perintah &p) {
  JsonDocument d;
  if (deserializeJson(d, jawaban) || !d["ubah"].is<JsonObject>()) return false;
  JsonObjectConst ubah = d["ubah"];
  Perintah baru = p;
  baru.bunyi = 0;                       // bunyi cuma sekali jalan

  if (!warna(ubah["warna"], baru)) return false;
  if (!angka(ubah["makan"], 1, baru.makan)) return false;
  if (!angka(ubah["minum"], 1, baru.minum)) return false;
  if (!angka(ubah["obat"], 1, baru.obat)) return false;
  if (!angka(ubah["kipas"], 1, baru.kipas)) return false;
  if (!angka(ubah["bunyi"], 3, baru.bunyi)) return false;
  if (!angka(ubah["tirai"], 1, baru.tirai)) return false;

  baru.pesan = d["pesan"] | "";
  p = baru;
  return true;
}
