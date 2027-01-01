# Kamar Ibu: satu papan, banyak alat

![Satu kalimat, tiga alat bergerak](gambar/kamar.png)

Di [episode 1](https://hendrieepis.github.io/esp32-remote-kalimat/) kita mengetik kalimat bebas, dan **satu** kipas menyala. Tantangannya waktu itu: tambahkan satu alat lagi. Di sini tantangan itu dikerjakan, dengan papan ESP32-S3:

> "sudah makan, sekarang mau tidur, tapi kok gerah ya"

LED makan padam, lampu meredup, relay menyala. Satu kalimat, tiga alat.

## Ide utamanya

**Programnya tidak pernah diganti, cuma ditambah.** DeepSeek mengenal alat kalian lewat tulisan di dalam program. Di sini tulisan itu disebut *surat*. Tiap alat baru menambah satu blok di surat, dan blok yang lama tidak disentuh.

| Bagian | Yang ditambahkan | Pin |
|---|---|---|
| [1](bagian-1.md) | LED RGB (WS2812) | 48 |
| [2](bagian-2.md) | tiga LED | 21, 47, 38 |
| [3](bagian-3.md) | relay | 41 |
| [4](bagian-4.md) | buzzer | 42 |
| [5](bagian-5.md) | sensor suhu DHT11 dan LM35 | 2 dan 5 |
| [6](bagian-6.md) | dua tombol darurat, tanpa DeepSeek | 39 dan 1 |

Setelah itu ada [tiga tantangan](tantangan.md) dengan tutorial lengkap: sensor cahaya, kenop, serta sensor pintu dan tirai.

## Siapa mengerjakan apa

| Siapa | Tugasnya |
|---|---|
| **DeepSeek** (AI) | memahami maksud kalimatnya |
| **ESP32-S3** | membaca sensor, memeriksa jawaban, menggerakkan alat |
| **Tombol** | hal yang mendadak, tanpa AI dan tanpa internet |

Belum pernah menonton episode 1? Tidak apa-apa, semua langkahnya ditulis dari awal di sini.

!!! warning "Ini proyek belajar"

    Bukan alat kesehatan dan bukan alat keselamatan. Jangan mengandalkannya untuk mengingatkan obat atau memanggil bantuan.

[Siapkan alatnya](persiapan.md){ .tombol }
