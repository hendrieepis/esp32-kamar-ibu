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
| Kalimat tiap hari ke DeepSeek asli, dari laptop dengan sensor tiruan, masing-masing 10 kali | 408 dari 410 benar. Yang meleset: sekali lampu tidur tidak menyala, sekali lampu minum tidak padam |
| Kalimat panjang "ibu sudah makan, sekarang mau tidur, tapi kok gerah ya" | 10 dari 10, lalu 9 dari 10 waktu diulang |
| Surat hari 9 dengan pengecualian dan `ubah`, 30 keadaan, masing-masing 20 kali | 593 dari 600 benar. Yang meleset, semuanya alat yang ikut menyala: lampu waktu "selamat pagi" di kamar gelap (4), lampu waktu kenop diputar di kamar gelap (2), dan kipas waktu cuma ditanya pengap atau tidak (1) |
| Dua aturan yang bertabrakan, hari 9 | meriang dan gerah 20 dari 20, tidur dan membaca 18 dari 20, tidur waktu kipas menyala 40 dari 40 |
| Lampu ikut menyala di kamar gelap, lima kalimat yang tidak soal lampu | 35 dari 50 sebelum ada `ubah`, 3 dari 200 sesudahnya |
| Hari 9 di kit, tujuh kalimat berurutan di kamar gelap | benar semua, 0,7 sampai 1,1 detik. Di percobaan sebelumnya DeepSeek sempat minta lampu menyala tanpa menyebutnya di `ubah`, dan pagarnya menahan |
| Di kit ESP32-S3 dengan DeepSeek asli | membaca, pagi, sudah makan, gerah, meriang, panggil, tidur: benar. Jawabannya 0,85 sampai 1,36 detik |
| Tombol kirim, matikan semua, dan panggil di kit | benar, termasuk waktu Wi-Fi putus. Tekanannya ditirukan lewat program, bukan jari |
| Pemeriksa jawaban dan pagar `ubah`, di laptop | 20 dari 20 uji lolos, termasuk jawaban yang sengaja dirusak |
| Program `tambah-alat` di kit | benar, lima kalimat berurutan, dengan pintu dan tirai yang ditirukan. Di kalimat panjang seperti di atas, tirainya sering tidak ikut menutup |
| DHT11 di kit | terbaca 27 derajat |
| LM35 di kit | belum terbaca benar (sekitar 205 derajat), jadi jawaban soal teh baru diuji dengan angka tiruan |
| Di kamar yang gelap, hari 6 sampai 8 | lampu sering ikut menyala untuk kalimat yang tidak berhubungan |
| Sensor cahaya di kamar terang, servo dan sensor pintu sungguhan, menyala sehari penuh | belum diuji |

Ceritanya rekaan. Kayla, Naya, dan Ibu adalah tokoh di videonya.

## Rujukan

- [Dokumentasi DeepSeek](https://api-docs.deepseek.com/)
- [Dokumentasi Arduino untuk ESP32](https://docs.espressif.com/projects/arduino-esp32/)
- [ArduinoJson](https://arduinojson.org/)

Lanjutan yang paling pas: [episode 2, kunci di server](https://hendrieepis.github.io/esp32-kunci-di-server/). Mau yang lebih sederhana dulu? [Lampu perasaan](https://hendrieepis.github.io/esp32-lampu-perasaan/), cukup satu papan tanpa merangkai apa pun.
