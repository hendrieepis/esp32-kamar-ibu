# Menambah alat sendiri

Ini halaman terpentingnya. Dengan resep ini, kalian bisa menambah alat apa saja.

**Tanya dulu: alatnya masuk, atau keluar?**

| | MASUK | KELUAR |
|---|---|---|
| Contoh | sensor pintu, sensor gerak, sensor tanah | tirai, lampu lain, pompa |
| Siapa yang bekerja | ESP32 membaca | ESP32 menggerakkan |
| Langkah 1 | baca pin-nya | kenalkan di surat |
| Langkah 2 | tempelkan katanya ke keadaan | tambahkan namanya di pemeriksa dan pagarnya |
| Langkah 3 | kenalkan di surat | satu baris di `gerakkan()` |

Contoh jadinya ada di folder `tambah-alat`.

## Contoh MASUK: sensor pintu

Sensor pintu magnet, satu kaki ke pin 7, satu ke GND.

**1. Baca pin-nya.** Di atas dan di `setup()`:

```cpp
const int PIN_PINTU = 7;

pinMode(PIN_PINTU, INPUT_PULLUP);
```

**2. Tempelkan katanya** di `bacaKeadaan()`, sebelum `". Alat sekarang: "`:

```cpp
s += digitalRead(PIN_PINTU) == LOW ? ", pintu tertutup" : ", pintu terbuka";
```

**3. Kenalkan di surat:**

```cpp
"Sensor pintu memberi tahu pintu terbuka atau tertutup. "
```

**Uji:** "pintunya sudah ditutup belum?" Sebelum dipasang, dia bilang sensornya belum ada. Sesudahnya, dia menjawab sesuai pintunya.

## Contoh KELUAR: tirai dengan servo

Kabel sinyal servo ke pin 15. Servo memakai sumber 5V sendiri, dan GND-nya disatukan dengan papan.

**1. Kenalkan di surat.** Tambahkan `\"tirai\":0` di bentuk JSON-nya, lalu:

```cpp
"Tirai: 1 terbuka, 0 tertutup. Mau tidur: tutup. "
```

Namanya juga masuk ke pilihan `ubah`. Kalau lupa, perubahan tirainya tidak akan dipakai:

```cpp
"pilih dari warna, makan, minum, obat, kipas, bunyi, tirai. "
```

Keadaannya juga dikirim, di `bacaKeadaan()`:

```cpp
s += ", tirai " + String(kini.tirai);
```

**2. Tambahkan di pemeriksa.** Di `perintah.h`, satu baris di `struct Perintah` dan dua baris di `periksa()`, yaitu batas angka dan [pagarnya](hari-9.md#4-pagar-di-program):

```cpp
int tirai = 0;                        // 1 terbuka, 0 tertutup

if (!angka(d["tirai"], 1, baru.tirai)) return false;
if (!diubah(d, "tirai")) baru.tirai = p.tirai;
```

**3. Gerakkan.** Di `setup()` dan `gerakkan()`:

```cpp
ledcAttach(PIN_TIRAI, 50, 14);     // servo: 50 kali sedetik

ledcWrite(PIN_TIRAI, kini.tirai ? 1638 : 819);  // 2 milidetik terbuka, 1 milidetik tertutup
```

**Uji:** "ibu mau tidur ya". Lampunya meredup dan tirainya menutup.

!!! note "Yang sudah kami uji"

    Program `tambah-alat` berjalan di papan dan jawabannya benar, termasuk pintu terbuka dan tertutup yang ditirukan di pin-nya. Sensor pintu dan servo sungguhan belum kami pasang.

## Empat aturan supaya tidak pusing

1. **Satu alat sekali waktu.** Jangan memasang tiga sekaligus.
2. **Coba tanpa AI dulu.** Kalau belum jalan, masalahnya di kabel.
3. **Cari aturan lama yang bentrok.** Ganti, jangan ditumpuk. Kalau dua-duanya perlu, [tulis pemenangnya](hari-9.md#3-kalau-dua-aturan-bertabrakan).
4. **Uji lagi kalimat yang lama.**

## Memilih pin

Hindari pin yang sudah dipakai di [tabel pin](persiapan.md#tabel-pin). Di ESP32-S3 dengan PSRAM 8 MB seperti N16R8, pin 26 sampai 37 dipakai memori, 19 dan 20 dipakai USB, serta 0, 3, 45, dan 46 berpengaruh waktu papan menyala. Untuk sensor analog, pakai pin 1 sampai 10, karena pin analog yang lain bisa terganggu Wi-Fi.

[Lanjut ke kunci di dalam papan](kunci.md){ .tombol }
