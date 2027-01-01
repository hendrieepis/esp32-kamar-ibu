# Hari 3: kipas

Alat: **relay**, pin **41**. Folder: `hari-3`.

![ESP32 memberi sinyal kecil ke relay, relay menyambungkan listrik kipas](gambar/relay.png)

Kipas butuh listrik lebih besar daripada yang sanggup diberikan pin ESP32. Jadi ada perantaranya: relay, saklar yang ditekan oleh ESP32.

## 1. Pasang

IN ke pin 41. Kipas USB-nya disambungkan lewat COM dan NO di relay. **Jangan memakai listrik PLN untuk belajar.**

## 2. Coba sendiri

```cpp
pinMode(41, OUTPUT);
digitalWrite(41, 1);
```

**Berhasil kalau** terdengar bunyi "tik" dan kipasnya berputar. Terbalik, 0 malah menyala? Lihat [Kalau ada masalah](masalah.md#alatnya).

## 3. Kenalkan

Kodenya sama persis dengan LED kemarin, cuma pin-nya berbeda:

```cpp
const int PIN_KIPAS = 41;

digitalWrite(PIN_KIPAS, kini.kipas);
```

Di surat, bentuk JSON-nya ditambah `kipas`, lalu:

```cpp
"Kipas: 1 menyala, 0 mati. Ibu kegerahan: 1. Ibu kedinginan atau meriang: 0. "
```

## 4. Uji

| Ketik | Yang diharapkan |
|---|---|
| aduh, gerah ya | kipas menyala |
| ibu agak meriang nih | kipas mati |
| ibu sudah makan | lampu makan padam, kipas tetap |

Ibu tidak menyebut "kipas" sama sekali, dan itulah gunanya AI di sini.

## Yuk, intip kodenya

### Siapkan, lalu gerakkan

```cpp
const int PIN_KIPAS = 41;
pinMode(PIN_KIPAS, OUTPUT);
digitalWrite(PIN_KIPAS, kini.kipas);
```

Cuma tiga baris. Beri nama pinnya, jadikan keluaran, lalu beri angkanya.

Waktu angkanya satu, relaynya menyambung, dan kipasnya mendapat listrik. Waktu nol, sambungannya lepas.

### Kenalkan di surat

```cpp
"{\"warna\":[0,0,0],\"makan\":0,\"minum\":0,\"obat\":0,\"kipas\":0,\"pesan\":\"Halo, Bu!\"}. "
"Kipas: 1 menyala, 0 mati. Ibu kegerahan: 1. Ibu kedinginan atau meriang: 0. "
```

Di surat, contoh jawabannya ditambah satu nama, kipas. Garis miring itu cuma cara menulis tanda kutip di dalam program.

Lalu artinya. Ibu kegerahan, satu. Ibu kedinginan atau meriang, nol. Lihat, kita menulis keadaannya, bukan semua kalimatnya.

[Lanjut ke hari 4](hari-4.md){ .tombol }
