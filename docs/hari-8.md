# Hari 8: internetnya putus

Alat: **BTN1** pin **39**, **IO1** pin **1**. Folder: `hari-8`.

Hujan deras, internet putus, DeepSeek tidak bisa ditanya. Dua tombol ini bekerja **tanpa AI**:

| Tombol | Tugasnya |
|---|---|
| BTN1 | mematikan semuanya |
| IO1 | memanggil Kayla, berbunyi selama ditekan |

## 1. Pasang

Masing-masing satu kaki ke pin-nya, satu ke GND.

## 2. Tulis kodenya

Cukup `if` biasa. Yang istimewa cuma tempatnya: dia berjalan sendiri **di samping** `loop()`.

```cpp
void jagaTombol(void *) {
  bool memanggil = false, mematikan = false;
  while (true) {
    bool mati = digitalRead(PIN_MATI) == LOW;
    if (mati && !mematikan) matikanSemua();
    mematikan = mati;
    bool ditekan = digitalRead(PIN_PANGGIL) == LOW;
    if (ditekan != memanggil) ledcWrite(PIN_BUZZER, ditekan ? 512 : 0);
    memanggil = ditekan;
    delay(20);
  }
}
```

Dijalankan dari `setup()`:

```cpp
xTaskCreate(jagaTombol, "tombol", 4096, NULL, 1, NULL);
```

**Kenapa tidak ditaruh di `loop()` saja?** Waktu menunggu jawaban DeepSeek, `loop()` ikut berhenti. Tombol darurat tidak boleh ikut menunggu.

Satu lagi: kalau "matikan semua" ditekan waktu jawaban sedang ditunggu, jawaban yang datang belakangan tidak dipakai:

```cpp
if (dibatalkan) return;
```

## 3. Kenalkan ke DeepSeek?

Tidak. Hari ini tidak ada yang berubah di surat.

## 4. Uji

1. Matikan Wi-Fi di router, atau pakai hotspot HP lalu matikan.
2. Ketik satu kalimat. Di Monitor muncul `Tidak ada internet.`
3. Tekan IO1: berbunyi. Tekan BTN1: semuanya mati.
4. Nyalakan lagi Wi-Fi-nya, lalu ketik kalimat seperti biasa.

**Ingat pembagiannya:** kalimat manusia serahkan ke AI, yang mendadak serahkan ke tombol.

## Yuk, intip kodenya

### Mematikan semuanya

```cpp
void matikanSemua() {
  rgbLedWrite(PIN_LAMPU, 0, 0, 0);
  for (int pin : {PIN_MAKAN, PIN_MINUM, PIN_OBAT, PIN_KIPAS}) digitalWrite(pin, LOW);
  ledcWrite(PIN_BUZZER, 0);
  dibatalkan = true;
}
```

Lampunya diberi nol. Tiga pengingat dan kipas dimatikan. Buzzernya diam.

Baris terakhir ini catatan. Kalau jawaban DeepSeek datang terlambat, jawabannya tidak dipakai lagi.

### Berjalan di samping

```cpp
bool ditekan = digitalRead(PIN_PANGGIL) == LOW;
if (ditekan != memanggil) ledcWrite(PIN_BUZZER, ditekan ? 512 : 0);
xTaskCreate(jagaTombol, "tombol", 4096, NULL, 1, NULL);
```

Tombol panggil lebih sederhana. Ditekan, berbunyi. Dilepas, diam.

Baris ini menjalankan penjaga tombolnya di samping loop. Seperti dua orang yang bekerja bersamaan. Satu menunggu jawaban, satu lagi menjaga tombol.

[Lanjut ke hari 9](hari-9.md){ .tombol }
