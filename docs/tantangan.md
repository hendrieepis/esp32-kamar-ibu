# Tantangan

Kerjakan dengan empat langkah yang sama: pasang, coba sendiri, kenalkan, uji. Selain yang pertama, tantangan ini belum kami coba.

## 1. Sensor pintu dan tirai

Ikuti [Menambah alat sendiri](tambah-alat.md) tanpa menyalin folder `tambah-alat`. Kalau macet, baru bandingkan.

## 2. Ganti penghuninya

Ubah surat dan batasnya untuk orang yang kalian sayangi. Siapa yang kalian bantu? Kalimat apa yang biasa dia ucapkan?

Petunjuk: yang diubah cukup kalimat "Kamu menemani Ibu ..." dan artinya tiap alat. Bentuk JSON-nya jangan diubah.

## 3. Nada yang berbeda

Sekarang bunyinya sama untuk semua panggilan. Buat nada tinggi kalau dipanggil tiga kali.

Petunjuk: `ledcWriteTone(PIN_BUZZER, 3000)` mengubah nadanya.

## 4. Kipas berhenti sendiri

Buat kipasnya mati setelah satu jam, **tanpa** bertanya ke AI.

Petunjuk: catat `millis()` waktu kipas menyala, lalu cek selisihnya di `loop()`.

## 5. Pindahkan kuncinya

Supaya papannya aman dibagikan, pindahkan kuncinya ke server. Caranya di [episode 2](https://hendrieepis.github.io/esp32-kunci-di-server/).

[Kalau ada masalah](masalah.md){ .tombol }
