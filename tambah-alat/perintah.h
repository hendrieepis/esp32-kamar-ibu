// Memeriksa jawaban DeepSeek sebelum alatnya digerakkan.
#pragma once
#include <ArduinoJson.h>
#include <string>

struct Perintah {
  int merah = 0, hijau = 0, biru = 0;   // 0 sampai 255
  int makan = 0, minum = 0, obat = 0;   // 1 belum, 0 sudah
  int kipas = 0;                        // 1 menyala, 0 mati
  int bunyi = 0;                        // 0 sampai 3 kali
  int tirai = 0;                        // BARU: 1 terbuka, 0 tertutup
  std::string pesan;
};

// Benar kalau angkanya bulat dan ada di antara 0 dan paling.
inline bool angka(JsonVariantConst nilai, int paling, int &hasil) {
  if (nilai.isNull()) return true;      // tidak disebut: biarkan seperti sekarang
  if (!nilai.is<int>() || nilai.as<int>() < 0 || nilai.as<int>() > paling) return false;
  hasil = nilai;
  return true;
}

// Mulai hari 9, AI menyebut alat yang diubah. Yang tidak disebut, dibiarkan.
inline bool diubah(const JsonDocument &d, const char *alat) {
  if (d["ubah"].isNull()) return true;  // hari 1 sampai 8 belum memakainya
  for (JsonVariantConst nama : d["ubah"].as<JsonArrayConst>()) if (nama == alat) return true;
  return false;
}

// Satu saja yang aneh, semuanya ditolak dan `p` tidak berubah.
inline bool periksa(const char *jawaban, Perintah &p) {
  JsonDocument d;
  if (deserializeJson(d, jawaban) || !d.is<JsonObject>()) return false;  // bukan JSON

  Perintah baru = p;
  baru.bunyi = 0;
  if (!d["warna"].isNull()) {
    JsonArrayConst w = d["warna"];
    if (w.size() != 3 || w[0].isNull() || w[1].isNull() || w[2].isNull()) return false;
    if (!angka(w[0], 255, baru.merah) || !angka(w[1], 255, baru.hijau) || !angka(w[2], 255, baru.biru)) return false;
  }
  if (!angka(d["makan"], 1, baru.makan) || !angka(d["minum"], 1, baru.minum) || !angka(d["obat"], 1, baru.obat)) return false;
  if (!angka(d["kipas"], 1, baru.kipas) || !angka(d["bunyi"], 3, baru.bunyi)) return false;
  if (!angka(d["tirai"], 1, baru.tirai)) return false;  // BARU
  if (!d["ubah"].isNull() && !d["ubah"].is<JsonArrayConst>()) return false;

  // Alat di luar daftar "ubah" dikembalikan ke keadaan lama.
  if (!diubah(d, "warna")) { baru.merah = p.merah; baru.hijau = p.hijau; baru.biru = p.biru; }
  if (!diubah(d, "makan")) baru.makan = p.makan;
  if (!diubah(d, "minum")) baru.minum = p.minum;
  if (!diubah(d, "obat"))  baru.obat = p.obat;
  if (!diubah(d, "kipas")) baru.kipas = p.kipas;
  if (!diubah(d, "bunyi")) baru.bunyi = 0;
  if (!diubah(d, "tirai")) baru.tirai = p.tirai;  // BARU
  baru.pesan = d["pesan"] | "";
  p = baru;
  return true;
}
