# Tantangan: sensor pintu dan tirai

**Soalnya:** tambahkan satu **masukan** dan satu **keluaran** yang tidak ada di kit. Folder jawabannya: `tantangan-pintu-tirai`.

Alat: **sensor pintu magnet** pin **7**, **servo** untuk tirai pin **15**.

## 1. Pasang

- **Sensor pintu:** satu kaki ke pin 7, satu ke GND.
- **Servo:** kabel sinyal ke pin 15. Servo memakai sumber 5V sendiri, dan GND-nya disatukan dengan papan.

## 2. Masukan: sensor pintu

Dibaca, lalu jadi kata. Pemeriksa dan `gerakkan()` tidak berubah:

```cpp
const int PIN_PINTU = 7;   // saklar magnet: satu kaki ke pin 7, satu ke GND
pinMode(PIN_PINTU, INPUT_PULLUP);
s += digitalRead(PIN_PINTU) == LOW ? ", pintu tertutup" : ", pintu terbuka";
```

## 3. Keluaran: tirai

Empat tambahan, seperti di [Menggabungkan](menggabungkan.md#empat-tambahan-untuk-tiap-alat). Pinnya dan servonya:

```cpp
const int PIN_TIRAI = 15;  // kabel sinyal servo
ledcAttach(PIN_TIRAI, 50, 14);     // servo: 50 kali sedetik
```

Yang menggerakkan dan melaporkan:

```cpp
ledcWrite(PIN_TIRAI, kini.tirai ? 1638 : 819);  // 2 milidetik terbuka, 1 milidetik tertutup
s += ", tirai " + String(kini.tirai);
```

Di `perintah.h`, satu catatan di `struct Perintah` dan satu baris di pemeriksa:

```cpp
int tirai = 0;                        // 1 terbuka, 0 tertutup
if (!angka(ubah["tirai"], 1, baru.tirai)) return false;
```

## 4. Tambahkan blok di surat

```cpp
// Tantangan: sensor pintu dan tirai
"Sensor pintu memberi tahu pintu terbuka atau tertutup. "
"Alat \"tirai\": 1 terbuka, 0 tertutup. Mau tidur: 0. "
```

"Mau tidur" sekarang menggerakkan dua alat: lampu dan tirai. Itu bukan tabrakan, karena alatnya berbeda.

## 5. Uji

| Ketik | Yang diharapkan |
|---|---|
| pintunya sudah ditutup belum? | menjawab sesuai pintunya, tidak ada alat yang berubah |
| buka tirainya dong | tirai terbuka |
| aku mau tidur ya | lampu redup, tirai tertutup |
| aduh gerah ya | relay menyala, tirai tidak berubah |

!!! note "Yang belum kami coba"

    Sensor pintu dan servo sungguhan belum kami pasang. Yang diuji jawaban DeepSeek-nya dan kompilasi programnya. Kalau servo kalian berputar terlalu jauh atau kurang, ubah angka 1638 dan 819 sedikit demi sedikit.

## Memilih pin

Hindari pin yang sudah dipakai di [tabel pin](persiapan.md#tabel-pin). Di ESP32-S3 dengan PSRAM 8 MB seperti N16R8, pin 26 sampai 37 dipakai memori, 19 dan 20 dipakai USB, serta 0, 3, 45, dan 46 berpengaruh waktu papan menyala. Untuk sensor analog, pakai pin 1 sampai 10, karena pin analog yang lain bisa terganggu Wi-Fi.

[Lanjut ke kunci di dalam papan](kunci.md){ .tombol }
