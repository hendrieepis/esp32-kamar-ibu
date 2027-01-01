# Hari 4: memanggil Kayla

Alat: **buzzer pasif**, pin **42**. Folder: `hari-4`.

## 1. Pasang

Satu kaki ke pin 42, satu ke GND.

## 2. Coba sendiri

Buzzer pasif berbunyi kalau diberi getaran. Yang membuatnya `ledcWrite`:

```cpp
ledcAttach(42, 2000, 10);   // 2000 getaran per detik, angkanya 0 sampai 1023
ledcWrite(42, 512);         // bunyi
delay(200);
ledcWrite(42, 0);           // diam
```

**Berhasil kalau** terdengar satu bunyi pendek.

## 3. Kenalkan

DeepSeek cukup menjawab **berapa kali**. Di surat:

```cpp
"Bunyi: berapa kali buzzer memanggil Kayla. 1 kalau Ibu minta dipanggilkan, "
"3 kalau Ibu butuh pertolongan segera, selain itu 0. "
```

Program yang mengulangnya:

```cpp
for (int i = 0; i < kini.bunyi; i++) {
  ledcWrite(PIN_BUZZER, 512); delay(200);
  ledcWrite(PIN_BUZZER, 0);   delay(200);
}
```

## 4. Uji

| Ketik | Yang diharapkan |
|---|---|
| tolong panggilkan Kayla | satu bunyi |
| tolong, ibu jatuh | tiga bunyi |
| aduh, gerah ya | kipas menyala, tidak berbunyi |

!!! danger "Jangan berhenti di sini"

    Kalau sungguh jatuh, mana sempat mengetik? Karena itu ada [tombol di hari 8](hari-8.md). Dan tombol itu pun bukan alat keselamatan.

## Yuk, intip kodenya

### Siapkan getarannya

```cpp
const int PIN_BUZZER = 42;
ledcAttach(PIN_BUZZER, 2000, 10);  // nada 2000 Hz
```

Buzzer ini berbunyi kalau diberi getaran. Jadi tidak cukup nol atau satu.

Baris ini menyiapkan dua ribu getaran tiap detik. Makin besar angkanya, makin tinggi nadanya.

### Berbunyi, lalu diam

```cpp
for (int i = 0; i < kini.bunyi; i++) {
  ledcWrite(PIN_BUZZER, 512); delay(200);
  ledcWrite(PIN_BUZZER, 0);   delay(200);
}
```

Kata for mengulang sebanyak jawaban DeepSeek. Kalau jawabannya nol, tidak berbunyi sama sekali.

Di dalamnya, bunyikan, tunggu dua ratus milidetik. Lalu diamkan, dan tunggu lagi. Jadinya terdengar putus-putus.

### Kenalkan di surat

```cpp
"Bunyi: berapa kali buzzer memanggil Kayla. 1 kalau Ibu minta dipanggilkan, "
"3 kalau Ibu butuh pertolongan segera, selain itu 0. "
```

Di surat, tiap angka diberi arti. Satu, minta dipanggilkan. Tiga, butuh pertolongan. Selain itu, nol.

[Lanjut ke hari 5](hari-5.md){ .tombol }
