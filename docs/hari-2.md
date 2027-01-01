# Hari 2: tiga pengingat

Alat: **tiga LED**, pin **21, 47, 38**. Folder: `hari-2`.

Ibu sering lupa sudah makan atau belum. Lampu menyala berarti **belum**.

## 1. Pasang

Tiap LED: pin, resistor, kaki panjang LED, lalu kaki pendek ke GND.

## 2. Coba sendiri

Ini keluaran digital yang paling sederhana: 1 menyala, 0 mati. Di `setup()`, tulis sementara:

```cpp
pinMode(21, OUTPUT);
digitalWrite(21, 1);
```

Ulangi untuk pin 47 dan 38. **Berhasil kalau** ketiganya menyala.

## 3. Kenalkan

Yang berubah dari hari 1:

```cpp
const int PIN_MAKAN = 21, PIN_MINUM = 47, PIN_OBAT = 38;
```

Di surat, bentuk JSON-nya ditambah `makan`, `minum`, dan `obat`, lalu dikenalkan:

```cpp
"Makan, minum, obat: tiga lampu pengingat. 1 menyala kalau belum dilakukan, 0 mati kalau sudah. "
"Ubah cuma yang disebut Ibu. Hari baru: ketiganya 1. "
```

Artinya **kita** yang menentukan. AI tidak tahu bahwa menyala berarti belum, sampai kita menuliskannya.

Keadaan lampunya juga ikut dikirim, supaya AI tahu mana yang sudah mati:

```cpp
s += ", makan " + String(kini.makan) + ", minum " + String(kini.minum) + ", obat " + String(kini.obat);
```

Dan di `gerakkan()`:

```cpp
digitalWrite(PIN_MAKAN, kini.makan);
digitalWrite(PIN_MINUM, kini.minum);
digitalWrite(PIN_OBAT, kini.obat);
```

## 4. Uji

| Ketik | Yang diharapkan |
|---|---|
| selamat pagi | ketiganya menyala |
| ibu sudah makan, obatnya belum | makan padam, obat tetap menyala |
| ibu mau tidur ya | lampu kamar redup, seperti kemarin |

Baris terakhir itu kalimat hari 1. Biasakan menguji yang lama juga.

!!! warning "Jangan diandalkan untuk obat"

    Lampu ini cuma mencatat yang diucapkan. Kalau papannya mati, catatannya hilang.

## Yuk, intip kodenya

### Siapkan pinnya

```cpp
const int PIN_MAKAN = 21, PIN_MINUM = 47, PIN_OBAT = 38;
for (int pin : {PIN_MAKAN, PIN_MINUM, PIN_OBAT}) pinMode(pin, OUTPUT);
```

Tiga lampu, tiga nomor pin.

Di baris kedua, ketiganya dijadikan output, artinya keluaran. Kata for cuma supaya kita tidak menulis hal yang sama tiga kali.

### Nyalakan atau matikan

```cpp
digitalWrite(PIN_MAKAN, kini.makan);
digitalWrite(PIN_MINUM, kini.minum);
digitalWrite(PIN_OBAT, kini.obat);
```

Lalu tiap lampu diberi angkanya sendiri. Kalau isinya satu, listriknya keluar, dan lampunya menyala. Kalau nol, padam.

### Kenalkan di surat

```cpp
s += ", makan " + String(kini.makan) + ", minum " + String(kini.minum) + ", obat " + String(kini.obat);
"Makan, minum, obat: tiga lampu pengingat. 1 menyala kalau belum dilakukan, 0 mati kalau sudah. "
"Ubah cuma yang disebut Ibu. Hari baru: ketiganya 1. "
```

Baris ini menulis keadaan lampunya jadi kata. Jadi DeepSeek tahu, mana yang sudah padam.

Di surat, kita jelaskan artinya. Lalu ada satu pagar. Ubah cuma yang disebut Ibu.

[Lanjut ke hari 3](hari-3.md){ .tombol }
