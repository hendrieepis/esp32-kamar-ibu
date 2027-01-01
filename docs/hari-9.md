# Hari 9: semuanya digabung

Folder: `hari-9`. Hari ini tidak ada alat baru. Yang ditambahkan adalah **pengecualian** di surat dan **pagar** di program, supaya semua alat bisa bekerja bersama tanpa saling mengganggu.

Urutannya: pahami jalannya, rapikan suratnya, cari aturan yang bertabrakan, pasang pagar, lalu uji.

## Jalannya satu kalimat

```cpp
void jalankan(const String &kalimat) {
  String keadaan = bacaKeadaan();                                     // 1. baca, ubah jadi kata
  Serial.println(keadaan);
  String jawaban = tanyaDeepSeek(SURAT, keadaan + "Kalimat: " + kalimat);  // 2. kirim
  if (jawaban == "") return;
  if (dibatalkan) return;  // tombol "matikan semua" ditekan waktu menunggu
  if (!periksa(jawaban.c_str(), kini)) {                              // 3. periksa
    Serial.println("Jawabannya aneh. Alatnya tidak diubah.");
    return;
  }
  gerakkan();                                                         // 4. gerakkan
  Serial.println(kini.pesan.c_str());
}
```

1. **Baca.** Sensor dan keadaan alat diubah jadi kata.
2. **Kirim** bersama surat dan kalimatnya.
3. **Periksa** jawabannya.
4. **Gerakkan** alatnya.

## Jangan langsung percaya

`include/perintah.h` memeriksa setiap angka: kipas cuma boleh 0 atau 1, bunyi paling banyak 3, warna harus tiga angka 0 sampai 255. Satu saja yang aneh, semuanya ditolak dan alatnya tidak berubah.

```cpp
if (!angka(d["kipas"], 1, baru.kipas) || !angka(d["bunyi"], 3, baru.bunyi)) return false;
```

Ini bukan jaga-jaga kosong. Waktu menguji di papan, DeepSeek sempat mengirim ini:

        "warna":[255,255,,255,255]

Komanya dobel dan angkanya kelebihan. Programnya menolak, dan kalimatnya tinggal diulang.

## 1. Susunan suratnya

Waktu alatnya masih satu, urutan surat tidak terasa penting. Waktu alatnya banyak, surat yang rapi membuat aturan yang bentrok lebih mudah ketahuan.

| Bagian | Isinya | Contoh dari surat kita |
|---|---|---|
| 1. Siapa dia | tugasnya, dan batas alatnya | `Kamu menemani Ibu di kamarnya.` |
| 2. Bentuk jawaban | contoh JSON | `Jawab selalu dengan JSON berisi: ...` |
| 3. Arti tiap alat | angkanya, dan kapan dipakai | `Kipas: 1 menyala, 0 mati. Ibu kegerahan: 1.` |
| 4. Arti tiap sensor | angka berapa berarti apa | `Suhu kamar di atas 30 derajat berarti panas.` |
| 5. Pengecualian | siapa yang menang | `meriang mengalahkan gerah, kipas 0.` |
| 6. Aturan umum | untuk semua yang tidak disebut | `tulis sama seperti sekarang.` |

Alat baru masuk ke bagian 2 dan 3, sensor baru masuk ke bagian 4.

Surat itu dikirim bersama keadaan kamar dan kalimat Ibu. Ini yang dikirim papan kami waktu diuji:

        Sensor: suhu kamar 28 derajat, lembap 61 persen, suhu gelas tidak terbaca,
        kamar gelap, perlu lampu untuk membaca. Alat sekarang: warna [0,0,0],
        makan 0, minum 0, obat 1, kipas 1.
        Kalimat: ibu agak meriang, tapi kok gerah ya

## 2. Tiga jenis aturan

| Jenis | Bentuknya | Contoh |
|---|---|---|
| Biasa | kalau A, lakukan B | Ibu kegerahan: kipas 1 |
| Bersyarat | kalau A, lihat dulu C | mau membaca: terang **kalau kamar gelap**, mati **kalau kamar terang** |
| Umum | untuk semua sisanya | alat yang tidak berhubungan, tulis sama seperti sekarang |

Aturan bersyarat menyambungkan **sensor** dengan **alat**. Aturan umum menjaga alat lain, dan cuma bisa bekerja kalau DeepSeek tahu keadaan sekarang. Itu sebabnya `bacaKeadaan()` selalu mengirim keadaan semua alat.

## 3. Kalau dua aturan bertabrakan

"Ibu agak meriang, tapi kok gerah ya." Aturan gerah bilang kipas 1, aturan meriang bilang kipas 0. Kalau pemenangnya tidak ditulis, DeepSeek memilih sendiri, dan pilihannya berubah-ubah.

**Cara mencarinya:** buat tabel, satu baris untuk tiap alat, lalu tulis semua yang bisa menggerakkannya. Kalau isinya lebih dari satu, tanyakan "kalau dua-duanya terjadi, siapa yang menang?"

| Alat | Yang menggerakkan | Bisa bertabrakan? | Pemenangnya |
|---|---|---|---|
| Kipas | gerah, meriang, kenop | meriang dan gerah | meriang |
| Lampu | membaca, tidur, cahaya kamar | mau tidur, tapi membaca dulu | membaca |
| Bunyi | minta dipanggilkan, butuh pertolongan | tidak perlu ditulis, 3 sudah mencakup 1 | |
| Pengingat | sudah atau belum, hari baru | belum kami temukan | |

Pemenangnya lalu ditulis di surat:

```cpp
"Kalau dua aturan bertemu: meriang mengalahkan gerah, kipas 0. "
"Masih mau membaca sebelum tidur: ikuti aturan membaca. "
"Mau tidur saja: kipas tetap seperti sekarang. "
```

| Kalimat | Sebelum ditulis | Sesudah ditulis |
|---|---|---|
| ibu agak meriang, tapi kok gerah ya | 8 dari 10 kipas mati | 20 dari 20 |
| ibu mau tidur, tapi baca buku dulu sebentar | 1 dari 10 putih terang | 18 dari 20 |
| ibu mau tidur ya, waktu kipas sedang menyala | 9 dari 40 kipas tetap menyala | 40 dari 40 |

Baris ketiga tidak kami duga. Semua uji awal dimulai dengan kipas mati, jadi tidak ada yang aneh. Baru waktu dicoba berurutan di papan, kipas yang tadi dinyalakan karena gerah ikut mati waktu Ibu pamit tidur. Jadi **uji juga dari keadaan yang berbeda**: kipas sudah menyala, lampu sudah redup.

Tulis yang memang bertabrakan saja. Pemenangnya kalian yang menentukan, sesuai kebutuhan orang yang memakainya.

## 4. Pagar di program

Pengecualian saja belum cukup. Di kamar gelap, Ibu minta dipanggilkan Kayla. Kaylanya dipanggil, tapi lampunya ikut menyala. Aturan umum sudah melarangnya, tapi AI tidak selalu patuh.

**Pertama, minta DeepSeek menyebut dulu alat yang diubah.** Di contoh JSON, `ubah` ditaruh paling depan, supaya dia menentukan alatnya sebelum menulis angkanya:

```cpp
"Ubah: tulis dulu alat yang perlu berubah karena kalimat Ibu, "
"pilih dari warna, makan, minum, obat, kipas, bunyi. "
"Warna cuma kalau Ibu membicarakan membaca, tidur, atau lampu. Cuma bertanya: kosong. "
```

**Kedua, program yang menjaganya.** Di `include/perintah.h`:

```cpp
if (!diubah(d, "kipas")) baru.kipas = p.kipas;
```

Artinya: kalau "kipas" tidak ada di daftar `ubah`, pakai angka yang lama, apa pun yang ditulis DeepSeek. Ada satu baris seperti itu untuk tiap alat.

Ini benar-benar terjadi di papan kami, di kamar yang gelap, untuk kalimat "ibu sudah makan, obatnya belum":

        {"ubah":["makan","obat"],"warna":[255,255,255],"makan":0,"minum":0,"obat":1, ...}

`warna` minta lampu putih terang, tapi tidak ada di daftar `ubah`. Jadi lampunya tetap mati.

| Lima kalimat yang tidak soal lampu, di kamar gelap | Lampu ikut menyala |
|---|---|
| Sebelum ada `ubah` | 35 dari 50 |
| Sesudah | 3 dari 200 |

Belum nol, karena DeepSeek kadang keliru memasukkan `warna` ke daftarnya. Pagarnya cuma menjaga alat yang **tidak** disebut.

## 5. Ditulis di surat, atau di program?

| Di surat: yang butuh pengertian | Di program: yang tidak boleh salah |
|---|---|
| arti "gerah", "pengap", "panas banget" | batas angka, misalnya kipas cuma 0 atau 1 |
| kapan lampu diperlukan | sensor yang tidak terbaca |
| siapa yang menang kalau bertabrakan | tombol matikan semua |
| isi pesannya | alat yang tidak disebut dikembalikan |

Kalau semuanya berkata berbeda, ini urutannya dari yang paling kuat:

1. **Tombol.** BTN1 mematikan semuanya, dan jawaban yang sedang ditunggu dibuang.
2. **Pemeriksa.** Jawaban yang aneh ditolak seluruhnya, dan alat di luar daftar `ubah` dikembalikan.
3. **DeepSeek.** Dia cuma mengusulkan, program yang menggerakkan.

## 6. Cara menguji gabungannya

Siapkan empat jenis kalimat, dan simpan daftarnya. Tiap ada alat baru, ulangi semuanya.

| Jenis | Contoh | Yang diharapkan |
|---|---|---|
| Tiap alat | aduh, gerah ya | kipas menyala |
| | selamat pagi | tiga pengingat menyala |
| | tolong panggilkan Kayla | satu bunyi |
| | ibu mau baca buku | putih kalau gelap, mati kalau terang |
| Gabungan | **ibu sudah makan, sekarang mau tidur, tapi kok gerah ya** | makan padam, lampu redup, kipas menyala |
| Bertabrakan | ibu agak meriang, tapi kok gerah ya | kipas mati |
| | ibu mau tidur, tapi baca buku dulu sebentar | putih terang kalau gelap |
| Tidak berhubungan | tehnya masih panas nggak? | dijawab, tidak ada alat yang berubah |
| Tanpa mengetik | kenop lalu BTN2 | kipas mengikuti kenop |
| | BTN1 | semuanya mati |
| | lepas kabel sensor | mengaku tidak terbaca |
| | matikan Wi-Fi, tekan BTN1 dan IO1 | tombolnya tetap bekerja |

Tiga kebiasaan yang membantu:

- **Ulangi tiap kalimat 10 kali.** Sekali benar belum tentu selalu benar.
- **Ubah satu kalimat surat saja, lalu uji lagi semuanya.** Kalau dua diubah sekaligus, kalian tidak tahu mana yang berpengaruh.
- **Lihat Monitor.** Di sana ada keadaan yang dikirim dan JSON jawabannya. Keadaannya salah berarti masalahnya di sensor. `ubah` salah berarti di surat. JSON benar tapi alatnya diam berarti di kabel atau `gerakkan()`.

Ada yang sesekali meleset? AI memang bisa begitu. Lihat angka uji kami di [Catatan](catatan.md#sudah-dicoba).

[Lanjut menambah alat sendiri](tambah-alat.md){ .tombol }
