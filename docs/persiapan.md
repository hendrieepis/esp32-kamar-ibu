# Yang disiapkan

![Peta alat dan pin-nya di papan](gambar/papan.png)

| Barang | Dipakai di | Keterangan |
|---|---|---|
| Papan ESP32-S3 | semua bagian | kami memakai kit ESP32-S3 N16R8 |
| Kabel USB data dan laptop | semua bagian | kabel yang cuma untuk mengisi daya tidak bisa dipakai |
| Wi-Fi 2,4 GHz | semua bagian | ESP32-S3 tidak bisa memakai Wi-Fi 5 GHz |
| Akun DeepSeek dan sedikit saldo | semua bagian | dibuat di [Memasang program](memasang.md#3-buat-kunci-deepseek) |
| Lampu WS2812 | bagian 1 | sering sudah menempel di papan ESP32-S3 |
| 3 LED | bagian 2 | dengan resistor |
| Modul relay dan kipas USB | bagian 3 | |
| Buzzer pasif | bagian 4 | |
| DHT11 dan LM35 | bagian 5 | |
| Sensor cahaya (LDR) | [tantangan cahaya](tantangan-cahaya.md) | dengan resistor 10k |
| Potensiometer 10k dan 1 tombol | [tantangan kenop](tantangan-kenop.md) | |
| 2 tombol | bagian 6 | |
| Sensor pintu magnet dan servo | [tantangan pintu dan tirai](tantangan-pintu-tirai.md) | |

Belum punya semuanya? Mulai saja dari yang ada. Bagian yang alatnya belum ada bisa dicoba nanti.

## Kalau kalian sudah kenal Arduino Uno

Kodenya mirip. Yang beda:

| | Arduino Uno | ESP32-S3 |
|---|---|---|
| Tegangan pin | 5 volt | **3,3 volt**, jangan diberi 5 volt |
| Wi-Fi | perlu modul tambahan | sudah ada di dalam chip |
| `analogRead` | 0 sampai 1023 | 0 sampai 4095 |
| Dua pekerjaan bersamaan | tidak ada bawaannya | bisa, dipakai di [bagian 6](bagian-6.md) |

## Tabel pin

Kalau kit kalian sudah terangkai, cocokkan nomor pin-nya. Kalau merangkai sendiri, ikuti kolom kanan.

| Alat | Pin | Cara menyambung |
|---|---|---|
| WS2812 | 48 | DIN ke pin 48 |
| LED makan, minum, obat | 21, 47, 38 | pin, resistor 220 ohm, kaki panjang LED, kaki pendek ke GND |
| Relay | 41 | IN ke pin 41, VCC dan GND sesuai modulnya |
| Buzzer pasif | 42 | satu kaki ke pin 42, satu ke GND |
| DHT11 | 2 | data ke pin 2, VCC ke 3V3, GND |
| LM35 | 5 | kaki tengah ke pin 5, VCC ke **5V**, GND |
| LDR | 6 | 3V3, LDR, pin 6, resistor 10k, GND |
| Potensiometer | 4 | kaki tengah ke pin 4, dua kaki lain ke 3V3 dan GND |
| BTN2, kirim | 40 | satu kaki ke pin 40, satu ke GND |
| BTN1, matikan semua | 39 | satu kaki ke pin 39, satu ke GND |
| IO1, panggil | 1 | satu kaki ke pin 1, satu ke GND |

Rangkaian di kolom kanan adalah cara yang umum. Yang kami uji adalah kitnya, bukan rangkaian di breadboard.

!!! danger "Relay dan listrik"

    Pakai **kipas USB** untuk belajar. Jangan menyambung listrik PLN 220 volt tanpa orang yang paham. Cabut USB dulu setiap kali mengubah kabel.

!!! warning "LM35"

    Kalau VCC dan GND-nya tertukar, LM35 bisa panas sekali. Cocokkan kakinya dengan datasheet sebelum USB disambungkan. Pasang di **luar** gelas, jangan dicelupkan.

## Istilah yang akan muncul

| Istilah | Artinya di sini |
|---|---|
| **Pin** | kaki kecil di pinggir papan, tempat alat disambungkan. Tiap pin punya nomor |
| **Digital** | isinya cuma 0 atau 1, seperti saklar |
| **Analog** | isinya bisa sedikit, setengah, atau penuh, seperti keran air |
| **Keluaran** | ESP32 yang menyuruh: lampu, kipas, buzzer |
| **Masukan** | ESP32 yang membaca: sensor dan tombol |
| **JSON** | tulisan yang bentuknya rapi, supaya mudah dibaca program |
| **Surat** | petunjuk untuk AI yang kita tulis di program. Istilah umumnya *prompt* |
| **Kunci API** | kode rahasia supaya DeepSeek tahu saldo siapa yang dipakai |
| **Monitor** | jendela untuk berbicara dengan papan lewat USB (Serial Monitor) |

!!! note "Yang dikirim ke DeepSeek"

    Kalimat yang kalian ketik dan keadaan kamarnya diproses di server DeepSeek. Jangan mengetik password atau rahasia. Tiap kalimat memakai sedikit saldo.

[Lanjut memasang program](memasang.md){ .tombol }
