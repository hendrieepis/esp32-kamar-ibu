# Bagian 1: LED RGB

Alat: **WS2812**, pin **48**. Folder: `bagian-1`.

## 1. Pasang

Banyak papan ESP32-S3 sudah punya lampu ini. Kalau punya kalian terpisah, sambungkan DIN ke pin 48.

## 2. Coba sendiri, tanpa AI

Warnanya dari tiga angka: merah, hijau, biru, masing-masing 0 sampai 255. Tulis sementara di `setup()`:

```cpp
rgbLedWrite(48, 40, 40, 40);
```

**Berhasil kalau** lampunya putih redup. Setelah itu, hapus lagi barisnya.

## 3. Tambahkan satu blok di surat

Di bawah [surat dasar](deepseek.md#surat-dasar):

```cpp
// Bagian 1: LED RGB
"Alat \"warna\": lampu, berisi [merah,hijau,biru], masing-masing 0 sampai 255, mati berarti [0,0,0]. "
"Diubah cuma kalau pengguna membicarakan lampu, membaca, atau tidur. "
"Mau membaca: putih terang. Mau tidur: oranye redup, tiap angka paling banyak 40. "
```

Kalimat "Diubah cuma kalau ..." itu penting. Tanpa batas seperti ini, AI bisa menyalakan lampu untuk kalimat yang tidak soal lampu.

## 4. Kodenya

`kini` adalah catatan keadaan semua alat sekarang:

```cpp
const int PIN_LAMPU = 48;
Perintah kini;  // keadaan alat sekarang
```

Yang menggerakkan, di `gerakkan()`. Dibagi tiga supaya tidak silau:

```cpp
rgbLedWrite(PIN_LAMPU, kini.merah / 3, kini.hijau / 3, kini.biru / 3);
```

Yang memeriksa, di `perintah.h`:

```cpp
if (deserializeJson(d, jawaban) || !d["ubah"].is<JsonObject>()) return false;
JsonObjectConst ubah = d["ubah"];
if (!warna(ubah["warna"], baru)) return false;
```

JSON-nya rusak, atau warnanya bukan tiga angka 0 sampai 255? Jawabannya ditolak dan **tidak ada alat yang berubah**. Ini bukan jaga-jaga kosong: waktu kami uji, DeepSeek pernah mengirim `[255,255,,255,255]`.

### Empat langkah yang dipakai sampai akhir

Fungsi `jalankan()` ini sama di semua bagian:

```cpp
String keadaan = bacaKeadaan();
String jawaban = tanyaDeepSeek(SURAT, keadaan + "Kalimat: " + kalimat);
if (!periksa(jawaban.c_str(), kini)) {
gerakkan();
```

Baca keadaan, kirim, periksa, gerakkan.

## 5. Uji

Unggah **bagian-1**, buka Monitor, lalu ketik:

| Ketik | Yang diharapkan |
|---|---|
| aku mau baca buku | putih terang |
| aku mau tidur ya | oranye redup |
| nyalakan kipasnya | bilang kipasnya belum ada |

Ini salinan dari papan kami:

        Alat sekarang: warna [0,0,0].
        [200, 877 ms] {"ubah":{"warna":[255,255,255]},"pesan":"Siap, lampu putih terang untuk membaca."}

`200` berarti berhasil, `877 ms` lamanya. Kalimat balasan kalian bisa berbeda.

**Simpan ketiga kalimat ini.** Di bagian berikutnya akan diuji lagi.

[Lanjut ke bagian 2](bagian-2.md){ .tombol }
