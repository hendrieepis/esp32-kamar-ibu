# Bagian 5: sensor suhu

Alat: **DHT11** pin **2**, **LM35** pin **5**. Folder: `bagian-5`. Bagian 1 sampai 4 tetap.

Sebelum mengunggah, coba dulu di program bagian 4:

        tehnya masih panas nggak?

Dia menjawab belum punya sensornya. Itu kerja surat dasar: "bilang belum ada, jangan menebak".

## 1. Pasang

- **DHT11** untuk udara kamar: data ke pin 2, VCC ke 3V3, GND.
- **LM35** untuk gelas: kaki tengah ke pin 5, VCC ke 5V, GND. Tempel di **luar** gelas, jangan dicelupkan.

## 2. Coba sendiri, tanpa AI

Tiap 10 milivolt dari LM35 berarti 1 derajat:

```cpp
Serial.println(analogReadMilliVolts(5) / 10.0);
```

**Berhasil kalau** angkanya mendekati suhu ruangan. Di atas 110? Lihat [masalah LM35](masalah.md#alatnya).

## 3. Sensor ditempel ke keadaan

Sensor itu **dibaca**, bukan digerakkan. Jadi tidak ada di `ubah`, dan pemeriksanya tidak berubah. Angkanya diubah jadi kata, lalu ikut dikirim:

        Sensor: suhu kamar 28 derajat, lembap 60 persen, gelas 52 derajat. Alat sekarang: ...

## 4. Tambahkan satu blok di surat

```cpp
// Bagian 5: sensor suhu
"Suhu kamar di atas 30 derajat berarti panas. Gelas di atas 45 derajat berarti minumannya masih panas. "
"Suhu dipakai untuk menjawab, bukan alasan mengubah alat. "
```

Tulis batasnya, karena "panas" untuk kamar dan untuk teh berbeda. Kalimat kedua mencegah kipas menyala sendiri waktu orang cuma bertanya.

## 5. Kode yang ditambahkan

LM35 dibaca 16 kali lalu dirata-rata, supaya angkanya tidak goyang:

```cpp
for (int i = 0; i < 16; i++) jumlah += analogReadMilliVolts(PIN_GELAS);
return jumlah / 16 / 10.0;  // 10 milivolt = 1 derajat
```

Lalu jadi kata:

```cpp
if (gelas > 110) s += ", suhu gelas tidak terbaca";  // tidak masuk akal: cek kabelnya
else s += ", gelas " + String(gelas, 0) + " derajat";
```

Di papan uji kami, LM35 pernah terbaca sekitar 205 derajat. Lebih baik bilang "tidak terbaca" daripada mengirim angka yang salah. DHT11 dibaca oleh `include/dht11.h`.

## 6. Uji yang baru, lalu yang lama

| Ketik | Yang diharapkan |
|---|---|
| tehnya masih panas nggak? | menjawab memakai angka sensornya, tidak ada alat yang berubah |
| kamarnya pengap nggak? | menjawab saja. Kadang kipasnya ikut menyala, lihat [catatan](catatan.md#sudah-dicoba) |
| aduh gerah ya | relay menyala |
| aku mau baca buku | lampu putih terang |

DHT11 kasar, bisa meleset sekitar 2 derajat.

[Lanjut ke bagian 6](bagian-6.md){ .tombol }
