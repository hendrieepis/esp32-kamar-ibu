# Hari 1: lampu kamar

Alat: **WS2812**, pin **48**. Folder: `hari-1`.

## 1. Pasang

Banyak papan ESP32-S3 sudah punya lampu ini. Kalau punya kalian terpisah, sambungkan DIN ke pin 48.

## 2. Coba sendiri

Warnanya dibuat dari tiga angka: merah, hijau, biru, masing-masing 0 sampai 255. Untuk mencobanya, tulis satu baris ini di dalam `setup()`:

```cpp
rgbLedWrite(48, 255, 255, 255);
```

**Berhasil kalau** lampunya putih. Silau? Pakai angka kecil, misalnya 40. Kalau sudah, hapus lagi barisnya.

## 3. Kenalkan

DeepSeek tidak bisa melihat kamar Ibu. Jadi kita menulis surat di `hari-1/main.cpp`:

```cpp
const char SURAT[] =
    "Kamu menemani Ibu di kamarnya. Kamu mengatur alat lewat papan ESP32-S3. "
    "Alat dan sensormu cuma yang disebut di surat ini. Selain itu belum ada: "
    "bilang belum ada, jangan menebak dan jangan mengaku sudah melakukannya. "
    "Jawab selalu dengan JSON berisi: "
    "{\"warna\":[0,0,0],\"pesan\":\"Halo, Bu!\"}. "
    "Warna: lampu kamar, yaitu merah, hijau, biru, masing-masing 0 sampai 255, mati berarti [0,0,0]. "
    "Mau membaca: putih terang. "
    "Mau tidur: oranye redup, tiap angka paling banyak 40. "
    "Pesan: bahasa Indonesia yang hangat, paling banyak 60 huruf, tanpa emoji, jangan memberi saran obat. "
    "Alat yang tidak berhubungan dengan kalimat Ibu, tulis sama seperti sekarang.";
```

Bacanya per bagian:

| Bagian | Gunanya |
|---|---|
| Kamu menemani Ibu ... | memberi tahu siapa dia |
| Alat dan sensormu cuma ... | supaya dia tidak mengaku punya alat lain |
| Jawab selalu dengan JSON ... | supaya jawabannya bisa dibaca program |
| Warna: ... | mengenalkan lampunya |
| Mau membaca, mau tidur | artinya untuk kamar ini |
| Alat yang tidak berhubungan ... | supaya alat lain tidak ikut berubah |

Tanda `\"` artinya tanda kutip di dalam tulisan.

## 4. Uji

Unggah **hari-1**, buka Monitor, lalu ketik:

| Ketik | Yang diharapkan |
|---|---|
| ibu mau baca buku sebentar | putih terang |
| ibu mau tidur ya | oranye redup |
| nyalakan kipasnya | bilang kipasnya belum ada |

Di Monitor kelihatan seperti ini:

        [200, 1013 ms] {"warna":[255,255,255],"pesan":"Selamat membaca, Bu."}

`200` berarti DeepSeek menjawab, dan `1013 ms` lamanya. Jawaban kalian bisa sedikit berbeda.

## Empat langkah di dalam program

Fungsi `jalankan()` ini dipakai sampai hari terakhir. Yang bertambah cuma isinya.

```cpp
String keadaan = bacaKeadaan();                                          // 1. baca, ubah jadi kata
String jawaban = tanyaDeepSeek(SURAT, keadaan + "Kalimat: " + kalimat);  // 2. kirim
if (!periksa(jawaban.c_str(), kini)) { ... }                             // 3. periksa
gerakkan();                                                              // 4. gerakkan
```

`tanyaDeepSeek()` ada di `include/deepseek.h`, `periksa()` ada di `include/perintah.h`. Dua berkas itu tidak perlu diubah sampai hari kesembilan.

Di `gerakkan()`, warnanya dibagi tiga supaya lampunya tidak silau:

```cpp
rgbLedWrite(PIN_LAMPU, kini.merah / 3, kini.hijau / 3, kini.biru / 3);
```

## Yuk, intip kodenya

### Diberi nama dulu

```cpp
const int PIN_LAMPU = 48;
Perintah kini;  // keadaan alat sekarang
```

Pertama, nomor pinnya diberi nama. Kalau pinnya pindah, cukup ganti di baris ini.

Lalu ada catatan bernama `kini`. Isinya keadaan semua alat sekarang. Merahnya berapa, hijaunya berapa, birunya berapa.

### Menunggu kalimat

```cpp
void loop() {
  String kalimat = bacaKetikan();
  if (kalimat != "") jalankan(kalimat);
  delay(20);
}
```

Bagian loop diulang terus. Dia melihat, ada ketikan atau tidak. Kalau kalimatnya tidak kosong, langsung dijalankan.

### Menggerakkan lampu

```cpp
void gerakkan() {
  rgbLedWrite(PIN_LAMPU, kini.merah / 3, kini.hijau / 3, kini.biru / 3);
}
```

Setelah jawabannya datang, tiga angka tadi diberikan ke lampu. Semuanya dibagi tiga, supaya tidak silau.

[Lanjut ke hari 2](hari-2.md){ .tombol }
