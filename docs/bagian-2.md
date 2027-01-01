# Bagian 2: tiga LED

Alat: **tiga LED**, pin **21, 47, 38**. Folder: `bagian-2`. Bagian 1 tetap, tidak ada barisnya yang dihapus.

LED menyala berarti **belum**: belum makan, belum minum, belum minum obat.

## 1. Pasang

Tiap LED: pin, resistor 220 ohm, kaki panjang LED, lalu kaki pendek ke GND.

## 2. Coba sendiri, tanpa AI

```cpp
pinMode(21, OUTPUT);
digitalWrite(21, 1);
```

Ulangi untuk pin 47 dan 38. **Berhasil kalau** ketiganya menyala.

## 3. Tambahkan satu blok di surat

Di bawah blok bagian 1:

```cpp
// Bagian 2: tiga LED
"Alat \"makan\", \"minum\", \"obat\": tiga lampu pengingat. 1 menyala kalau belum dilakukan, 0 mati kalau sudah. "
"Ubah cuma yang disebut. Hari baru: ketiganya 1. "
```

Arti menyala dan padam, kita yang menentukan. AI tidak tahu sampai kita menuliskannya.

## 4. Kode yang ditambahkan

Pinnya, dan yang menggerakkan:

```cpp
const int PIN_MAKAN = 21, PIN_MINUM = 47, PIN_OBAT = 38;
digitalWrite(PIN_MAKAN, kini.makan);
digitalWrite(PIN_MINUM, kini.minum);
digitalWrite(PIN_OBAT, kini.obat);
```

Yang melaporkan keadaannya ke DeepSeek, di `bacaKeadaan()`:

```cpp
s += ", makan " + String(kini.makan) + ", minum " + String(kini.minum) + ", obat " + String(kini.obat);
```

Di pemeriksa, baris warna tetap. Tiap LED menambah satu baris, dan isinya cuma boleh 0 atau 1:

```cpp
if (!angka(ubah["makan"], 1, baru.makan)) return false;
if (!angka(ubah["minum"], 1, baru.minum)) return false;
if (!angka(ubah["obat"], 1, baru.obat)) return false;
```

## 5. Uji yang baru, lalu yang lama

| Ketik | Yang diharapkan |
|---|---|
| selamat pagi, hari baru nih | ketiga LED menyala |
| aku sudah makan, obatnya belum | LED makan padam, obat tetap menyala |
| aku mau baca buku | lampu putih terang, seperti bagian 1 |
| aku mau tidur ya | lampu oranye redup, seperti bagian 1 |

[Lanjut ke bagian 3](bagian-3.md){ .tombol }
