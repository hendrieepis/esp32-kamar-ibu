# Hari 9: semuanya digabung

Folder: `hari-9`. Isinya sama dengan hari 8. Hari ini tidak menambah alat, tapi memahami dan menguji semuanya.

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

## Daftar uji terakhir

| Ketik atau lakukan | Yang diharapkan |
|---|---|
| selamat pagi | tiga pengingat menyala |
| ibu sudah makan | lampu makan padam |
| aduh, gerah ya | kipas menyala |
| ibu agak meriang nih | kipas mati |
| tolong panggilkan Kayla | satu bunyi |
| tehnya masih panas nggak? | menjawab dari sensornya |
| ibu mau baca buku | putih kalau gelap, mati kalau terang |
| **ibu sudah makan, sekarang mau tidur, tapi kok gerah ya** | makan padam, lampu redup, kipas menyala |
| kenop lalu BTN2 | kipas mengikuti kenop |
| BTN1 | semuanya mati |

Ada yang sesekali meleset? AI memang bisa begitu. Lihat angka uji kami di [Catatan](catatan.md#sudah-dicoba).

[Lanjut menambah alat sendiri](tambah-alat.md){ .tombol }
