# Bagian 4: buzzer

Alat: **buzzer pasif**, pin **42**. Folder: `bagian-4`. Bagian 1 sampai 3 tetap.

## 1. Pasang

Satu kaki ke pin 42, satu ke GND.

## 2. Coba sendiri, tanpa AI

```cpp
ledcAttach(42, 2000, 10);
ledcWrite(42, 512); delay(200); ledcWrite(42, 0);
```

**Berhasil kalau** berbunyi sekali. Angka 2000 adalah nadanya, 2000 getaran tiap detik.

## 3. Tambahkan satu blok di surat

```cpp
// Bagian 4: buzzer
"Alat \"bunyi\": berapa kali buzzer berbunyi. Minta dipanggilkan orang: 1. Butuh pertolongan segera: 3. "
```

## 4. Kode yang ditambahkan

```cpp
const int PIN_BUZZER = 42;
ledcAttach(PIN_BUZZER, 2000, 10);  // nada 2000 Hz
```

Di `gerakkan()`, `for` mengulang sebanyak jawaban DeepSeek:

```cpp
for (int i = 0; i < kini.bunyi; i++) {
  ledcWrite(PIN_BUZZER, 512); delay(200);
  ledcWrite(PIN_BUZZER, 0);   delay(200);
}
```

Di pemeriksa, paling banyak 3. Jadi tidak mungkin berbunyi seratus kali:

```cpp
if (!angka(ubah["bunyi"], 3, baru.bunyi)) return false;
```

Ada satu baris lagi yang khusus untuk bunyi. Lampu itu keadaan, tapi bunyi itu **kejadian**. Jadi sebelum tiap jawaban dibaca, hitungannya kembali ke nol:

```cpp
baru.bunyi = 0;
```

Tanpa baris ini, buzzernya berbunyi lagi di kalimat berikutnya.

## 5. Uji yang baru, lalu yang lama

| Ketik | Yang diharapkan |
|---|---|
| tolong panggilkan orang rumah | bunyi 1 kali |
| tolong, aku jatuh | bunyi 3 kali |
| aduh gerah ya | relay menyala, tanpa bunyi |
| aku mau tidur ya | lampu redup, tanpa bunyi |

Buzzer kecil tidak terdengar jauh, dan AI bisa keliru. Jangan dipakai untuk keadaan darurat sungguhan.

[Lanjut ke bagian 5](bagian-5.md){ .tombol }
