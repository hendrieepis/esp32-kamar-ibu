# Hari 6: yang kemarin jadi salah

Alat: **sensor cahaya (LDR)**, pin **6**. Folder: `hari-6`.

## 1. Pasang

Urutannya: 3V3, LDR, pin 6, resistor 10k, GND. Dengan susunan ini, makin terang makin besar angkanya.

## 2. Coba sendiri

```cpp
Serial.println(analogRead(6));
```

Angkanya 0 sampai 4095. Tutup sensornya dengan tangan, lalu sorot dengan lampu. **Berhasil kalau** angkanya berubah jauh. Malah mengecil waktu terang? LDR dan resistornya tertukar tempat.

Supaya mudah dibaca, angkanya diubah jadi persen oleh fungsi `persen()`.

## 3. Kenalkan

Awalnya kami cuma menambahkan kalimat baru di surat. Lalu kalimat hari 1 diuji lagi:

        ibu mau baca buku

Kamarnya sudah terang, tapi lampunya tetap menyala di 6 dari 10 percobaan. Ternyata dua aturannya **bentrok**:

- yang lama: membaca berarti putih terang,
- yang baru: kamar terang berarti tidak perlu lampu.

Obatnya dua.

**Aturan lama diganti, bukan ditumpuk:**

```cpp
"Mau membaca: putih terang kalau kamar gelap, mati kalau kamar terang. "
```

**ESP32 mengirim kata yang jelas, bukan angka mentah:**

```cpp
s += persen(PIN_CAHAYA) < BATAS_GELAP ? ", kamar gelap, perlu lampu untuk membaca"
                                      : ", kamar terang, cukup untuk membaca tanpa lampu";
```

Tanda `? :` artinya "kalau benar pakai yang pertama, kalau tidak pakai yang kedua". Batasnya 30 persen, dan boleh disesuaikan lewat `BATAS_GELAP`.

Setelah itu, 10 dari 10 percobaan benar, dengan sensor tiruan di laptop.

## 4. Uji

| Keadaan | Ketik | Yang diharapkan |
|---|---|---|
| kamar terang | ibu mau baca buku | lampu mati |
| kamar gelap | ibu mau baca buku | lampu putih terang |
| bebas | ibu mau tidur ya | oranye redup |

!!! note "Batas yang kami tahu"

    Di kamar gelap, lampunya kadang ikut menyala untuk kalimat yang tidak ada hubungannya, misalnya "ibu sudah makan". Kami sudah mencoba beberapa kalimat surat dan belum menemukan obatnya yang tidak merusak bagian lain.

**Pelajaran hari ini:** yang kemarin benar bisa jadi salah setelah ada alat baru. Selalu uji lagi yang lama.

[Lanjut ke hari 7](hari-7.md){ .tombol }
