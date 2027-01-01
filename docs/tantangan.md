# Tantangan

Tiga tantangan pertama ada tutorial lengkapnya. Coba sendiri dulu, baru bandingkan. Ketiganya ditambahkan ke **bagian 6**, dan tidak ada baris lama yang diganti.

| Tantangan | Yang dipelajari | Folder |
|---|---|---|
| [Sensor cahaya](tantangan-cahaya.md) | sensor yang mengubah hasil aturan lama | `tantangan-cahaya` |
| [Kenop dan tombol kirim](tantangan-kenop.md) | menyuruh tanpa mengetik | `tantangan-kenop` |
| [Sensor pintu dan tirai](tantangan-pintu-tirai.md) | satu masukan dan satu keluaran sekaligus | `tantangan-pintu-tirai` |

## Kalau masih mau lagi

Yang ini belum kami coba.

- **Kipas berhenti sendiri** setelah satu jam, tanpa bertanya ke AI. Petunjuk: catat `millis()` waktu kipas menyala, lalu cek selisihnya di `loop()`.
- **Nada berbeda** untuk tiga kali panggil. Petunjuk: `ledcWriteTone(PIN_BUZZER, 3000)`.
- **Gabungkan ketiga tantangan** di satu program. Cari tabrakannya: apa yang menggerakkan lampu, dan apa yang menggerakkan kipas?
- **Pindahkan kuncinya ke server**, supaya papannya aman dibagikan. Caranya di [episode 2](https://hendrieepis.github.io/esp32-kunci-di-server/).

[Mulai dari sensor cahaya](tantangan-cahaya.md){ .tombol }
