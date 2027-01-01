# Bagian 6: tombol darurat

Alat: **dua tombol**, pin **39** dan **1**. Folder: `bagian-6`. Bagian 1 sampai 5 tetap.

Kalau internetnya putus, DeepSeek tidak bisa ditanya. Jadi dua tombol ini **tidak menambah apa pun di surat**.

| Tombol | Pin | Gunanya |
|---|---|---|
| BTN1 | 39 | mematikan semuanya |
| IO1 | 1 | membunyikan buzzer selama ditekan |

## 1. Pasang

Tiap tombol: satu kaki ke pin, satu kaki ke GND.

## 2. Coba sendiri

```cpp
pinMode(39, INPUT_PULLUP);
Serial.println(digitalRead(39));    // dilepas 1, ditekan 0
```

`INPUT_PULLUP` membuat pin bernilai 1 kalau dibiarkan. Waktu ditekan, pin tersambung ke GND, jadi yang terbaca 0 atau `LOW`.

## 3. Kode yang ditambahkan

Masalahnya: waktu menunggu jawaban DeepSeek, `loop()` berhenti sebentar. Kalau tombolnya dibaca di `loop()`, tombolnya ikut menunggu. Jadi dibuat pekerjaan **kedua** yang berjalan di sampingnya:

```cpp
xTaskCreate(jagaTombol, "tombol", 4096, NULL, 1, NULL);
```

Isinya mengecek dua tombol, 50 kali sedetik:

```cpp
bool mati = digitalRead(PIN_MATI) == LOW;
if (mati && !mematikan) matikanSemua();
bool ditekan = digitalRead(PIN_PANGGIL) == LOW;
if (ditekan != memanggil) ledcWrite(PIN_BUZZER, ditekan ? 512 : 0);
```

Lalu bagaimana kalau "matikan semua" ditekan **waktu menunggu jawaban**? Jawaban yang datang terlambat dibuang, supaya alatnya tidak menyala lagi sendiri:

```cpp
if (dibatalkan) return;  // tombol "matikan semua" ditekan waktu menunggu
```

## 4. Uji

| Lakukan | Yang diharapkan |
|---|---|
| nyalakan beberapa alat, tekan BTN1 | semuanya mati |
| tahan IO1 | buzzer berbunyi sampai dilepas |
| matikan Wi-Fi rumah, tekan keduanya | tetap bekerja |

[Cara menggabungkan](menggabungkan.md){ .tombol }
