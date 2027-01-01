# Menggabungkan semuanya

Ini halaman terpentingnya. Dengan cara ini, kalian bisa menambah alat apa saja.

## Surat lengkapnya

Setelah enam bagian, suratnya seperti ini. Blok pertama masih sama persis dengan di bagian 1:

```cpp
// Surat dasar
"Kamu mengatur alat di kamar lewat papan ESP32-S3. "
"Alat dan sensormu cuma yang disebut di surat ini. Selain itu belum ada: "
"bilang belum ada, jangan menebak dan jangan mengaku sudah melakukannya. "
"Jawab selalu dengan JSON berbentuk {\"ubah\":{},\"pesan\":\"\"}. "
"Isi \"ubah\" cuma alat yang perlu berubah karena kalimat pengguna, beserta angka barunya. "
"Alat lain jangan ditulis. Cuma bertanya, atau alatnya belum ada: \"ubah\" kosong. "
"\"pesan\": bahasa Indonesia yang hangat, paling banyak 60 huruf, tanpa emoji, jangan memberi saran obat. "
// Bagian 1: LED RGB
"Alat \"warna\": lampu, berisi [merah,hijau,biru], masing-masing 0 sampai 255, mati berarti [0,0,0]. "
"Diubah cuma kalau pengguna membicarakan lampu, membaca, atau tidur. "
"Mau membaca: putih terang. Mau tidur: oranye redup, tiap angka paling banyak 40. "
// Bagian 2: tiga LED
"Alat \"makan\", \"minum\", \"obat\": tiga lampu pengingat. 1 menyala kalau belum dilakukan, 0 mati kalau sudah. "
"Ubah cuma yang disebut. Hari baru: ketiganya 1. "
// Bagian 3: relay
"Alat \"kipas\": 1 menyala, 0 mati. Kegerahan: 1. Kedinginan atau meriang: 0. "
"Meriang sekaligus gerah: 0. "
"Mau tidur bukan alasan mematikan kipas: jangan tulis kipas. "
// Bagian 4: buzzer
"Alat \"bunyi\": berapa kali buzzer berbunyi. Minta dipanggilkan orang: 1. Butuh pertolongan segera: 3. "
// Bagian 5: sensor suhu
"Suhu kamar di atas 30 derajat berarti panas. Gelas di atas 45 derajat berarti minumannya masih panas. "
"Suhu dipakai untuk menjawab, bukan alasan mengubah alat. "
```

## Empat tambahan untuk tiap alat

| | Yang ditambahkan | Tempatnya |
|---|---|---|
| 1 | nomor pinnya | atas `main.cpp`, dan `setup()` |
| 2 | satu blok di surat | `SURAT` |
| 3 | satu baris di pemeriksa | `perintah.h` |
| 4 | satu baris yang menggerakkan | `gerakkan()` |

Keadaannya juga dilaporkan di `bacaKeadaan()`. Kalau alatnya **sensor**, langkah 3 dan 4 tidak perlu. Gantinya, angkanya diubah jadi kata di `bacaKeadaan()`.

## Kalau aturannya bertabrakan

Tabrakan terjadi kalau dua aturan menggerakkan alat yang **sama**. Setiap menambah blok, tanyakan:

1. Aturan mana yang menggerakkan alat ini juga?
2. Bisakah keduanya terjadi di satu kalimat?
3. Kalau bisa, siapa pemenangnya? **Tulis.**

| Tabrakan | Pemenang yang ditulis |
|---|---|
| gerah (1) dan meriang (0) | `Meriang sekaligus gerah: 0.` |
| gerah (1) dan mau tidur | `Mau tidur bukan alasan mematikan kipas: jangan tulis kipas.` |
| membaca dan kamar terang ([tantangan](tantangan-cahaya.md)) | `kalau kamar terang, warna [0,0,0].` |

Tidak perlu menulis semua kemungkinan. Tulis yang memang ditemukan waktu menguji.

## Di surat, atau di program?

| Kalau ... | Taruh di |
|---|---|
| soal maksud kalimat orang | surat |
| harus selalu benar: batas angka, jawaban rusak | program (`perintah.h`) |
| harus bekerja tanpa internet | program (tombol) |

Surat itu permintaan. Program itu pagar.

## Cara mengujinya

1. **Simpan semua kalimat uji** dalam satu daftar.
2. **Uji lagi dari awal** setiap menambah blok, bukan cuma yang baru.
3. **Ulangi berkali-kali.** Jawaban AI bisa berubah untuk kalimat yang sama.
4. **Mulai dari keadaan yang berbeda.** Kipas menyala, kipas mati, lampu menyala.

Hasil uji kami ada di [Catatan](catatan.md#sudah-dicoba).

[Lanjut ke tantangan](tantangan.md){ .tombol }
