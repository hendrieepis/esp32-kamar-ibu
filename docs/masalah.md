# Kalau ada masalah

Buka **Monitor**, lalu ketik satu kalimat. Angka di dalam kurung siku memberi tahu letak masalahnya.

## Jawaban AI-nya

| Yang terjadi | Artinya, dan yang dilakukan |
|---|---|
| `[401, ...]` dan "Kunci API ditolak." | kuncinya salah atau sudah dihapus. Salin ulang ke `secrets.h`, tanpa spasi, lalu unggah lagi |
| `[402, ...]` dan "Saldo habis." | isi saldo DeepSeek |
| `[429, ...]` atau `[503, ...]` | layanannya sedang ramai. Tunggu sebentar |
| `[-1, ...]` atau angka minus lain | papannya tidak berhasil menghubungi DeepSeek. Cek internetnya |
| "Tidak ada internet." | Wi-Fi-nya putus. Tombol BTN1 dan IO1 tetap bekerja |
| "Jawabannya aneh. Alatnya tidak diubah." | jawabannya tidak lolos pemeriksaan. Ketik lagi. Sering terjadi setelah surat diubah? Cek bentuk JSON-nya |
| Mengaku punya alat yang tidak ada | pastikan kalimat "Alat dan sensormu cuma yang disebut di surat ini" tidak terhapus |
| Alat lain ikut berubah | tulis batasnya di blok alat itu, misalnya "Diubah cuma kalau ...". Lalu [uji lagi dari awal](menggabungkan.md#cara-mengujinya) |
| Pesannya benar, tapi alatnya tidak berubah | lihat `ubah` di Monitor. Nama alatnya harus ada di sana, dan sama persis dengan di surat dan `perintah.h` |
| Jawabannya berubah-ubah untuk kalimat yang sama | mungkin dua aturan [bertabrakan](menggabungkan.md#kalau-aturannya-bertabrakan) |

## Alatnya

Selalu coba tanpa AI dulu, seperti langkah 2 di tiap bagian.

| Yang terjadi | Artinya, dan yang dilakukan |
|---|---|
| LED tidak menyala | kakinya terbalik. Yang panjang ke arah pin |
| Merah jadi hijau di WS2812 | urutan warnanya berbeda. Tukar `kini.merah` dan `kini.hijau` di `rgbLedWrite` |
| Relay menyala waktu diberi 0 | modulnya aktif LOW. Tulis `!kini.kipas` di `gerakkan()`, dan `HIGH` untuk `PIN_KIPAS` di `matikanSemua()` |
| Buzzer cuma bunyi "tik" | mungkin buzzer aktif, bukan pasif |
| Suhu kamar tidak terbaca | cek kabel data DHT11 di pin 2, dan kabel jumpernya dengan multimeter |
| **Suhu gelas tidak terbaca, atau ratusan derajat** | LM35-nya tidak tersambung benar: kakinya terbalik, GND lepas, atau kabelnya putus. Cabut USB, lalu cocokkan dengan datasheet |
| Kamar terang dibilang gelap | ubah `BATAS_GELAP`, atau LDR dan resistornya tertukar tempat |
| Kenopnya terbalik | tukar 3V3 dan GND di kenopnya |
| Tombol bereaksi sendiri | cek sambungannya ke GND dan nomor pin-nya |

## Wi-Fi dan mengunggah

| Yang terjadi | Yang dilakukan |
|---|---|
| "Wi-Fi belum tersambung. Cek secrets.h." | cek nama dan password. Huruf besar dan kecil dibedakan, dan harus 2,4 GHz |
| `secrets.h: No such file or directory` | berkasnya belum dibuat. Ulangi [langkah 4](memasang.md#4-isi-secretsh) |
| Port tidak ketemu | ganti kabel USB, atau pindah lubang USB |
| Gagal menyambung waktu mengunggah | tahan **BOOT**, klik **Upload**, lalu lepas setelah mulai menulis |
| Port sedang dipakai | tutup Monitor yang lain |
| Mengetik di Monitor tidak terjadi apa-apa | klik dulu di dalam jendela Monitor, lalu tekan Enter setelah mengetik |

Masih macet? Tulis di [Issues](https://github.com/hendrieepis/esp32-kamar-ibu/issues), sertakan baris dari Monitor. **Jangan** sertakan isi `secrets.h`.
