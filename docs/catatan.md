# Catatan

## Yang harus dijaga

- **Bukan alat kesehatan atau keselamatan.** AI-nya dilarang memberi saran obat, dan lampu pengingatnya cuma mencatat yang diucapkan.
- **Kuncinya ada di dalam papan.** Baca lagi [kapan itu boleh](kunci.md#boleh-atau-tidak).
- **Kalimat dan keadaan kamar diproses di server DeepSeek.** Minta izin dulu kalau dipasang di kamar orang lain.
- **AI bisa keliru**, dan jawabannya bisa berubah untuk kalimat yang sama.
- **Listriknya putus? Keadaannya lupa.** Papan mulai lagi dari semua alat mati.

## Sudah dicoba?

| Yang dicoba | Hasilnya |
|---|---|
| Bagian 1, dari laptop ke DeepSeek asli dengan sensor tiruan | 80 dari 80 benar |
| Bagian 2, dengan kalimat bagian 1 diuji lagi | 139 dari 140 |
| Bagian 3, dengan semua kalimat sebelumnya | 236 dari 240 |
| Bagian 4, dengan semua kalimat sebelumnya | 278 dari 280 |
| Bagian 5, dengan semua kalimat sebelumnya | 316 dari 320 |
| Tantangan cahaya, kenop, pintu dan tirai | 173 dari 180, 183 dari 190, 190 dari 190 |
| Yang meleset | paling sering kipas ikut menyala waktu cuma ditanya "kamarnya pengap nggak?", dan lampu ikut menyala waktu "selamat pagi" |
| Bentuk jawaban lama, semua alat ditulis ulang | di kamar gelap, lampu ikut menyala di 35 dari 50 percobaan |
| Di kit ESP32-S3 dengan DeepSeek asli, bagian 1, 3, dan 6 | semua kalimatnya benar, 0,75 sampai 1,6 detik. Bagian 6 diuji dengan sepuluh kalimat berurutan |
| Pemeriksa jawaban, di laptop | 19 dari 19 uji lolos, termasuk jawaban yang sengaja dirusak |
| DHT11 di kit | terbaca |
| LM35 di kit | belum terbaca benar (sekitar 205 derajat), jadi jawaban soal teh baru diuji dengan angka tiruan |
| Tombol matikan semua dan panggil | diuji di kit dengan tekanan yang ditirukan lewat program, di versi sebelum susunan ini. Ditekan dengan jari: belum dicatat |
| Ketiga tantangan di kit | sebelas kalimat, benar semua. Cahaya baru dicoba di kamar gelap, dan kenopnya dicoba dengan kalimat yang diketik, belum dengan tombolnya. Pintu dan tirai tanpa sensor dan servo sungguhan |
| Warna lampu dilihat langsung, servo dan sensor pintu sungguhan, menyala sehari penuh | belum diuji |

Kalimat uji tiap bagian diulang 20 kali, kalimat tantangan 10 kali. Cerita di pembuka videonya rekaan.

## Rujukan

- [Dokumentasi DeepSeek](https://api-docs.deepseek.com/)
- [Dokumentasi Arduino untuk ESP32](https://docs.espressif.com/projects/arduino-esp32/)
- [ArduinoJson](https://arduinojson.org/)

Sebelumnya: [episode 1, remote kalimat bebas](https://hendrieepis.github.io/esp32-remote-kalimat/). Lanjutan yang paling pas: [episode 3, kunci di server](https://hendrieepis.github.io/esp32-kunci-di-server/). Mau yang lebih sederhana dulu? [Lampu perasaan](https://hendrieepis.github.io/esp32-lampu-perasaan/), cukup satu papan tanpa merangkai apa pun.

Videonya: [episode 2 seri ESP32 + AI](https://youtu.be/-nK6ynqQS0M).
