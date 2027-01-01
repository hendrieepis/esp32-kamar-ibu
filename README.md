# Kamar Ibu: ESP32-S3 + DeepSeek dalam sembilan hari

![Ibu bilang gerah, lampu meredup dan kipas berputar](docs/gambar/kamar.png)

> "ibu sudah makan, sekarang mau tidur, tapi kok gerah ya"

Lampu makan padam, lampu kamar meredup, kipas berputar. Satu kalimat, tiga alat. Dibuat bertahap: tiap hari satu alat dipasang, dicoba sendiri, dikenalkan ke DeepSeek, lalu diuji.

**Tutorial lengkap: https://hendrieepis.github.io/esp32-kamar-ibu/**

## Cara singkat

1. Salin `include/secrets.example.h` jadi `include/secrets.h`, lalu isi Wi-Fi dan kunci DeepSeek.
2. Unggah hari pertama: `pio run -e hari-1 -t upload`, lalu `pio device monitor`.
3. Ketik satu kalimat, tekan Enter. Kalau sudah jalan, lanjut ke `hari-2`.

| Folder | Yang ditambahkan | Pin |
|---|---|---|
| `hari-1` | lampu WS2812 | 48 |
| `hari-2` | tiga LED pengingat | 21, 47, 38 |
| `hari-3` | relay untuk kipas | 41 |
| `hari-4` | buzzer | 42 |
| `hari-5` | DHT11 dan LM35 | 2 dan 5 |
| `hari-6` | sensor cahaya (LDR) | 6 |
| `hari-7` | kenop dan tombol kirim | 4 dan 40 |
| `hari-8` | tombol matikan semua dan tombol panggil | 39 dan 1 |
| `hari-9` | semuanya digabung: pengecualian dan pagar `ubah` | |
| `tambah-alat` | contoh sensor pintu dan tirai | 7 dan 15 |

Ini proyek belajar, **bukan alat kesehatan atau keselamatan**. Kunci DeepSeek disimpan di dalam papan: jangan bagikan papannya dan jangan unggah `secrets.h`. Jangan menyambung listrik PLN ke relay tanpa orang yang paham.

## Uji di laptop

```bash
pio run    # sekalian mengunduh ArduinoJson
g++ -std=c++17 -I include -I .pio/libdeps/hari-9/ArduinoJson/src uji/uji.cpp -o /tmp/uji && /tmp/uji
```

Bagian dari seri ESP32 + AI. Lisensi: [MIT](LICENSE).
