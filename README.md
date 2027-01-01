# Kamar Ibu: ESP32-S3 + DeepSeek, alatnya ditambah satu per satu

![Satu kalimat, tiga alat bergerak](docs/gambar/kamar.png)

> "sudah makan, sekarang mau tidur, tapi kok gerah ya"

LED makan padam, lampu meredup, relay menyala. Lanjutan dari [episode 1, remote kalimat bebas](https://github.com/hendrieepis/esp32-remote-kalimat). Tiap bagian cuma **menambah**: surat untuk DeepSeek dan kode yang lama tidak diganti.

**Tutorial lengkap: https://hendrieepis.github.io/esp32-kamar-ibu/**

## Cara singkat

1. Salin `include/secrets.example.h` jadi `include/secrets.h`, lalu isi Wi-Fi dan kunci DeepSeek.
2. Unggah bagian pertama: `pio run -e bagian-1 -t upload`, lalu `pio device monitor`.
3. Ketik satu kalimat, tekan Enter. Kalau sudah jalan, lanjut ke `bagian-2`.

| Folder | Yang ditambahkan | Pin |
|---|---|---|
| `bagian-1` | LED RGB (WS2812) | 48 |
| `bagian-2` | tiga LED | 21, 47, 38 |
| `bagian-3` | relay untuk kipas | 41 |
| `bagian-4` | buzzer | 42 |
| `bagian-5` | DHT11 dan LM35 | 2 dan 5 |
| `bagian-6` | tombol matikan semua dan tombol panggil | 39 dan 1 |
| `tantangan-cahaya` | sensor cahaya (LDR) | 6 |
| `tantangan-kenop` | kenop dan tombol kirim | 4 dan 40 |
| `tantangan-pintu-tirai` | sensor pintu dan tirai | 7 dan 15 |

Ini proyek belajar, **bukan alat kesehatan atau keselamatan**. Kunci DeepSeek disimpan di dalam papan: jangan bagikan papannya dan jangan unggah `secrets.h`. Jangan menyambung listrik PLN ke relay tanpa orang yang paham.

## Uji di laptop

```bash
pio run    # sekalian mengunduh ArduinoJson
g++ -std=c++17 -I bagian-6 -I .pio/libdeps/bagian-6/ArduinoJson/src uji/uji.cpp -o /tmp/uji && /tmp/uji
```

Video: [episode 2 seri ESP32 + AI](https://youtu.be/-nK6ynqQS0M). Lisensi: [MIT](LICENSE).
