# Memasang program

Halaman ini cukup dikerjakan sekali. Setelah itu, tiap bagian tinggal mengunggah programnya.

## 1. Pasang alatnya

Sudah pernah memakai PlatformIO? Langsung ke langkah 2.

1. Pasang [Visual Studio Code](https://code.visualstudio.com/) dan [Git](https://git-scm.com/downloads).
2. Buka VS Code, klik ikon **Extensions** di sisi kiri, cari **PlatformIO IDE**, lalu klik **Install**.
3. Tunggu sampai selesai, lalu tutup dan buka lagi VS Code.

**Berhasil kalau** ikon PlatformIO, berbentuk kepala semut, muncul di sisi kiri.

Lalu cek versinya. Klik ikon PlatformIO, pilih **Miscellaneous**, **New Terminal**, dan ketik:

```bash
pio --version
```

Minimal 6.1.19. Kurang dari itu? Jalankan `pio upgrade`.

## 2. Ambil programnya

1. Di VS Code, tekan `Ctrl+Shift+P`, ketik `Git: Clone`, lalu tekan Enter.
2. Tempel alamat ini, lalu tekan Enter: `https://github.com/hendrieepis/esp32-kamar-ibu.git`
3. Pilih folder tempat menyimpannya, lalu klik **Open**.

**Berhasil kalau** di sisi kiri terlihat folder `bagian-1` sampai `bagian-6`, tiga folder `tantangan`, `include`, dan file `platformio.ini`.

## 3. Buat kunci DeepSeek

1. Daftar di [platform.deepseek.com](https://platform.deepseek.com/).
2. Isi saldonya, sedikit saja.
3. Buka **API keys**, lalu buat kunci baru.
4. Langsung salin kuncinya, karena biasanya cuma ditampilkan sekali.

**Berhasil kalau** kalian memegang kode panjang yang diawali `sk-`.

**Kunci ini seperti dompet.** Siapa pun yang memegangnya bisa memakai saldo kalian. Jangan masuk ke screenshot, chat, atau GitHub.

## 4. Isi secrets.h

1. Di folder `include`, salin `secrets.example.h` menjadi `secrets.h`.
2. Isi ketiganya. Tanda kutipnya jangan dihapus:

        #define WIFI_NAMA "Wi-Fi rumah"
        #define WIFI_SANDI "password-nya"
        #define DEEPSEEK_API_KEY "sk-kunci-dari-langkah-3"

3. Simpan dengan `Ctrl+S`.

**Berhasil kalau** ada dua berkas: `secrets.example.h` yang masih berisi contoh, dan `secrets.h` yang berisi punya kalian.

`secrets.h` sudah didaftarkan di `.gitignore`, jadi tidak ikut terkirim kalau kalian mengunggah proyeknya lewat Git.

## 5. Unggah bagian pertama

1. Sambungkan papannya ke laptop.
2. Klik ikon PlatformIO, buka **bagian-1**, lalu klik **Upload**.
3. Tunggu. Pertama kali agak lama, karena PlatformIO mengunduh alat dan library-nya.
4. Di menu yang sama, klik **Monitor**.

Lebih suka mengetik perintah?

```bash
pio run -e bagian-1 -t upload
pio device monitor
```

**Berhasil kalau** di Monitor muncul `Siap! Ketik satu kalimat, lalu tekan Enter.`

!!! note "Program lama di papan ikut terganti"

    Masih butuh isi lamanya? Cadangkan dulu dengan `esptool read-flash`. Simpan sendiri, karena isinya bisa memuat password Wi-Fi.

[Kenalan dengan DeepSeek](deepseek.md){ .tombol }
