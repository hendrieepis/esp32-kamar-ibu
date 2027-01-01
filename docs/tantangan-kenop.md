# Tantangan: kenop dan tombol kirim

**Soalnya:** menyuruh tanpa mengetik. Putar kenop sesuai rasanya, lalu tekan tombol. Folder jawabannya: `tantangan-kenop`.

Alat: **potensiometer 10k** pin **4**, **tombol** pin **40**.

## 1. Pasang

- **Kenop:** kaki tengah ke pin 4, dua kaki lain ke 3V3 dan GND.
- **Tombol:** satu kaki ke pin 40, satu ke GND.

## 2. Coba sendiri, tanpa AI

```cpp
pinMode(40, INPUT_PULLUP);
Serial.println(analogRead(4));      // 0 sampai 4095
Serial.println(digitalRead(40));    // dilepas 1, ditekan 0
```

## 3. Tambahkan blok di surat

```cpp
// Tantangan: kenop
"Kenop rasa: di bawah 30 kedinginan, kipas 0. Di atas 70 kegerahan, kipas 1. Di antaranya nyaman, \"ubah\" kosong. "
```

## 4. Kode yang ditambahkan

```cpp
const int PIN_KENOP = 4, PIN_KIRIM = 40;
pinMode(PIN_KIRIM, INPUT_PULLUP);
```

Fungsi `persen()` sama seperti di [sensor cahaya](tantangan-cahaya.md#3-ubah-jadi-kata-bukan-angka). Lalu di `loop()`:

```cpp
if (digitalRead(PIN_KIRIM) == LOW) {
  jalankan("Tombol ditekan. Kenop rasanya " + String(persen(PIN_KENOP)) + ".");
  while (digitalRead(PIN_KIRIM) == LOW) delay(20);  // tunggu dilepas
}
```

Tombolnya cuma mengirim kalimat yang sudah disiapkan. Bagi DeepSeek, itu sama saja dengan ketikan.

!!! note "Kenapa angkanya tidak dikirim terus?"

    Di percobaan awal memang begitu. Akibatnya, kalimat "mau baca buku" ikut menyalakan kipas, karena kenopnya kebetulan di angka 87. Jadi angkanya cuma dikirim waktu tombol ditekan.

## 5. Uji

| Lakukan | Yang diharapkan |
|---|---|
| kenop penuh ke kanan, tekan tombol | relay menyala |
| kenop penuh ke kiri, tekan tombol | relay mati |
| kenop di tengah, tekan tombol | tidak ada yang berubah |
| ketik "aku mau baca buku" | lampu putih terang, relay tidak berubah |

Arahnya terbalik? Tukar kabel 3V3 dan GND di kenopnya.

[Lanjut ke pintu dan tirai](tantangan-pintu-tirai.md){ .tombol }
