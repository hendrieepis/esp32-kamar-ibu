# Kunci di dalam papan

Halaman pendek, tapi jangan dilewati.

Cara ini mudah karena papannya langsung bertanya ke DeepSeek. Akibatnya, **kunci DeepSeek dan password Wi-Fi kalian tersimpan di dalam papan**. Orang yang memegang papannya bisa menyalin isi memorinya lewat USB, lalu mencari kuncinya di sana.

## Boleh atau tidak?

| Keadaan | Cara ini |
|---|---|
| Belajar sendiri di rumah, saldo sedikit | boleh |
| Papannya dipinjamkan, dijual, atau dipasang di tempat umum | jangan |
| Programnya diunggah ke GitHub | boleh, asal `secrets.h` tidak ikut |
| Dibuat banyak untuk orang lain | jangan |

## Kebiasaan yang baik

1. **Isi saldonya sedikit.** Kalau kuncinya bocor, kerugiannya tidak lebih dari saldo itu, asal isi ulang otomatisnya tidak menyala.
2. **Pakai kunci khusus** untuk proyek ini, jadi bisa dihapus tanpa mengganggu yang lain.
3. **Sebelum papannya berpindah tangan,** hapus kuncinya di situs DeepSeek, lalu kosongkan papannya: ikon PlatformIO, **hari-9**, **Platform**, **Erase Flash**.
4. **Sebelum mengunggah ke GitHub,** jalankan `git status`. `secrets.h` tidak boleh ada di daftarnya.

**Telanjur tersebar?** Hapus kuncinya di situs DeepSeek sekarang juga, lalu buat yang baru. Menghapus berkasnya dari GitHub saja tidak cukup, karena riwayatnya masih tersimpan.

## Kalau mau dipakai orang lain

Pindahkan kuncinya ke server. Papan cuma membawa kartu yang bisa dicabut kapan saja, dan kunci DeepSeek tidak pernah ada di dalamnya. Caranya ada di [episode 2: kunci di server](https://hendrieepis.github.io/esp32-kunci-di-server/).

[Lanjut ke tantangan](tantangan.md){ .tombol }
