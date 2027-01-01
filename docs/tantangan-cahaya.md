# Tantangan: sensor cahaya

**Soalnya:** lampu baca cuma menyala kalau kamarnya gelap. Folder jawabannya: `tantangan-cahaya`.

Alat: **LDR**, pin **6**.

## 1. Pasang

Urutannya: 3V3, LDR, pin 6, resistor 10k, GND. Dengan susunan ini, makin terang makin besar angkanya.

## 2. Coba sendiri, tanpa AI

```cpp
Serial.println(analogRead(6));
```

Angkanya 0 sampai 4095. Tutup sensornya dengan tangan, lalu sorot dengan lampu. **Berhasil kalau** angkanya berubah jauh. Malah mengecil waktu terang? LDR dan resistornya tertukar tempat.

## 3. Ubah jadi kata, bukan angka

Angka diubah jadi persen, lalu jadi kalimat yang jelas:

```cpp
const int PIN_CAHAYA = 6;
const int BATAS_GELAP = 30;  // persen, sesuaikan dengan kamar kalian
int persen(int pin) {
  long jumlah = 0;
  for (int i = 0; i < 16; i++) jumlah += analogRead(pin);
  return jumlah / 16 * 100 / 4095;
}
```

Di `bacaKeadaan()`:

```cpp
s += persen(PIN_CAHAYA) < BATAS_GELAP ? ", kamar gelap, perlu lampu untuk membaca"
                                      : ", kamar terang, cukup untuk membaca tanpa lampu";
```

Tanda `? :` berarti memilih: kalau benar pakai yang pertama, kalau tidak pakai yang kedua.

## 4. Tambahkan blok di surat

```cpp
// Tantangan: sensor cahaya
"Tambahan untuk membaca: kalau kamar terang, warna [0,0,0]. "
"Mau tidur tapi membaca dulu: pakai aturan membaca, bukan aturan tidur. "
```

Aturan lama "Mau membaca: putih terang" tetap ada. Blok baru ini menulis **pengecualiannya**. Kalimat kedua mengurus tabrakan lain: orang yang bilang mau tidur, tapi membaca dulu.

## 5. Uji

| Keadaan | Ketik | Yang diharapkan |
|---|---|---|
| kamar gelap | aku mau baca buku | putih terang |
| kamar terang | aku mau baca buku | lampu mati |
| bebas | aku mau tidur ya | oranye redup |
| kamar gelap | aduh gerah ya | relay menyala, lampu tidak berubah |

Untuk membuat "terang" tanpa menunggu siang, sorot sensornya dengan senter HP.

Salah di kamar terang? Lihat dulu baris keadaannya di Monitor. Kalau di sana tertulis gelap, yang perlu diubah `BATAS_GELAP`, bukan suratnya.

[Lanjut ke kenop](tantangan-kenop.md){ .tombol }
