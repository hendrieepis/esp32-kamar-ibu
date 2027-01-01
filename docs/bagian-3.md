# Bagian 3: relay

Alat: **modul relay**, pin **41**, untuk kipas USB. Folder: `bagian-3`. Bagian 1 dan 2 tetap.

![ESP32 memberi sinyal kecil ke relay, relay menyambungkan listrik kipas](gambar/relay.png)

Relay itu cuma **saklar** yang ditekan ESP32. Kipasnya memakai sumber listriknya sendiri, bukan dari pin.

!!! danger "Pakai kipas USB"

    Jangan menyambung listrik PLN 220 volt tanpa orang yang paham. Cabut USB dulu setiap kali mengubah kabel.

## 1. Pasang

IN ke pin 41, VCC dan GND sesuai modulnya. Kabel plus kipas USB lewat kaki COM dan NO.

## 2. Coba sendiri, tanpa AI

```cpp
pinMode(41, OUTPUT);
digitalWrite(41, 1);
```

**Berhasil kalau** terdengar "klik" dan kipasnya berputar. Terbalik? Lihat [masalah relay](masalah.md#alatnya).

## 3. Tambahkan satu blok di surat

```cpp
// Bagian 3: relay
"Alat \"kipas\": 1 menyala, 0 mati. Kegerahan: 1. Kedinginan atau meriang: 0. "
"Meriang sekaligus gerah: 0. "
"Mau tidur bukan alasan mematikan kipas: jangan tulis kipas. "
```

Baris pertama mengenalkan relay. Dua baris terakhir ditambahkan karena **aturannya mulai bertabrakan**.

### Tabrakan 1: meriang, tapi gerah

        agak meriang, tapi kok gerah ya

Gerah minta menyala, meriang minta mati. Aturan lama tidak dihapus. Kita tambahkan **pemenangnya**: `Meriang sekaligus gerah: 0.`

### Tabrakan 2: mau tidur, kipasnya ikut mati

Waktu surat versi awal diuji di papan, kalimat "mau tidur" ikut mematikan kipas. AI mengira tidur berarti semuanya dimatikan. Jadi ditambah: `Mau tidur bukan alasan mematikan kipas`.

Kesalahan ini baru ketahuan waktu kipasnya **sedang menyala**. Kalau ujinya selalu dimulai dari semua alat mati, tidak akan kelihatan.

## 4. Kode yang ditambahkan

```cpp
const int PIN_KIPAS = 41;
pinMode(PIN_KIPAS, OUTPUT);
digitalWrite(PIN_KIPAS, kini.kipas);
s += ", kipas " + String(kini.kipas);
```

Dan satu baris di pemeriksa. Angka 2 akan ditolak:

```cpp
if (!angka(ubah["kipas"], 1, baru.kipas)) return false;
```

## 5. Uji yang baru, lalu yang lama

| Ketik | Yang diharapkan |
|---|---|
| aduh gerah ya | relay menyala |
| aku mau tidur ya | lampu redup, relay **tetap** menyala |
| agak meriang, tapi kok gerah ya | relay mati |
| sudah makan, sekarang mau tidur, tapi kok gerah ya | LED makan padam, lampu redup, relay menyala |
| aku mau baca buku | lampu putih terang |

[Lanjut ke bagian 4](bagian-4.md){ .tombol }
