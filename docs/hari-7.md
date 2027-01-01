# Hari 7: Ibu mencoba sendiri

Alat: **kenop (potensiometer)** pin **4**, **tombol BTN2** pin **40**. Folder: `hari-7`.

Papannya pindah ke kamar Ibu, tapi Ibu malas mengetik. Jadi: putar kenopnya, tekan tombolnya.

## 1. Pasang

- **Kenop:** kaki tengah ke pin 4, dua kaki lain ke 3V3 dan GND.
- **Tombol:** satu kaki ke pin 40, satu ke GND.

## 2. Coba sendiri

```cpp
pinMode(40, INPUT_PULLUP);
Serial.println(analogRead(4));      // 0 sampai 4095
Serial.println(digitalRead(40));    // dilepas 1, ditekan 0
```

`INPUT_PULLUP` membuat pin-nya bernilai 1 kalau dibiarkan. Waktu ditekan, pin tersambung ke GND, jadi yang terbaca 0, atau `LOW`. Terbalik dari dugaan kebanyakan orang, dan itu wajar.

## 3. Kenalkan

Di surat:

```cpp
"Kenop rasa diputar Ibu: di bawah 30 kedinginan, kipas 0. Di atas 70 kegerahan, kipas 1. Di antaranya nyaman. "
```

Di `loop()`:

```cpp
if (digitalRead(PIN_KIRIM) == LOW) {
  jalankan("Ibu menekan tombol. Kenop rasanya " + String(persen(PIN_KENOP)) + ".");
  while (digitalRead(PIN_KIRIM) == LOW) delay(20);  // tunggu dilepas
}
```

Tombolnya cuma mengirim kalimat yang sudah disiapkan. Bagi DeepSeek, itu sama saja dengan ketikan.

!!! note "Kenapa kenopnya tidak dikirim terus?"

    Awalnya begitu. Lalu waktu Ibu bilang mau baca buku, kipasnya ikut menyala karena kenopnya kebetulan di angka 87. Jadi sekarang angkanya cuma dikirim waktu tombolnya ditekan.

## 4. Uji

| Lakukan | Yang diharapkan |
|---|---|
| kenop penuh ke kanan, tekan tombol | kipas menyala |
| kenop penuh ke kiri, tekan tombol | kipas mati |
| ketik "ibu mau baca buku" | kipas tidak berubah |

Arahnya terbalik? Tukar kabel 3V3 dan GND di kenopnya.

## Yuk, intip kodenya

### Siapkan pinnya

```cpp
const int PIN_KENOP = 4, PIN_KIRIM = 40;
pinMode(PIN_KIRIM, INPUT_PULLUP);
```

Kenop di pin empat, tombol di pin empat puluh.

Tombolnya dijadikan masukan. Kata pullup artinya, selama tidak ditekan, pinnya ditahan di angka satu. Waktu ditekan, tersambung ke ground, jadi nol.

### Waktu tombolnya ditekan

```cpp
if (digitalRead(PIN_KIRIM) == LOW) {
  jalankan("Ibu menekan tombol. Kenop rasanya " + String(persen(PIN_KENOP)) + ".");
  while (digitalRead(PIN_KIRIM) == LOW) delay(20);  // tunggu dilepas
}
```

Kalau terbaca low, berarti sedang ditekan. Kenopnya dibaca, jadi persen, lalu ditempel ke kalimat.

Lalu untuk apa baris ini? Menunggu tombolnya dilepas. Jadi sekali tekan, cuma satu kalimat yang terkirim.

### Kenalkan di surat

```cpp
"Kenop rasa diputar Ibu: di bawah 30 kedinginan, kipas 0. Di atas 70 kegerahan, kipas 1. Di antaranya nyaman. "
```

Di surat, angkanya diberi arti. Di bawah tiga puluh, kedinginan. Di atas tujuh puluh, kegerahan. Di antaranya, nyaman.

[Lanjut ke hari 8](hari-8.md){ .tombol }
