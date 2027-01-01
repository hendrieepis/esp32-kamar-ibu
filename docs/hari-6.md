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

    Di kamar gelap, lampunya kadang ikut menyala untuk kalimat yang tidak ada hubungannya, misalnya "ibu sudah makan". Obatnya dipasang di [hari 9](hari-9.md#4-pagar-di-program).

**Pelajaran hari ini:** yang kemarin benar bisa jadi salah setelah ada alat baru. Selalu uji lagi yang lama.

## Yuk, intip kodenya

### Jadikan persen

```cpp
int persen(int pin) {
  long jumlah = 0;
  for (int i = 0; i < 16; i++) jumlah += analogRead(pin);
  return jumlah / 16 * 100 / 4095;
}
```

`analogRead` menghasilkan angka nol sampai empat ribu sembilan puluh lima. Dibaca enam belas kali juga, supaya tenang.

Angka sebesar itu susah dibayangkan. Jadi diubah ke persen, nol sampai seratus.

### Gelap atau terang

```cpp
const int BATAS_GELAP = 30;  // persen, sesuaikan dengan kamar kalian
s += persen(PIN_CAHAYA) < BATAS_GELAP ? ", kamar gelap, perlu lampu untuk membaca"
                                      : ", kamar terang, cukup untuk membaca tanpa lampu";
```

Batasnya tiga puluh persen. Kamar kalian pasti berbeda, jadi angka ini boleh diganti.

Tanda tanya di sini artinya memilih. Kalau di bawah batas, pakai kalimat gelap. Kalau tidak, pakai kalimat terang.

[Lanjut ke hari 7](hari-7.md){ .tombol }
