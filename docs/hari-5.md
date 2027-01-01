# Hari 5: mulai merasakan

Alat: **DHT11** pin **2**, **LM35** pin **5**. Folder: `hari-5`.

Sebelum mengunggah, coba dulu di program hari 4:

        tehnya masih panas nggak?

Dia menjawab belum punya sensornya. Itu karena di surat ada kalimat "bilang belum ada, jangan menebak". Tanpa aturan seperti itu, AI bisa mengarang.

## 1. Pasang

- **DHT11** untuk udara kamar: data ke pin 2, VCC ke 3V3.
- **LM35** untuk gelas: kaki tengah ke pin 5, VCC ke 5V. Tempel di luar gelas, jangan dicelupkan.

## 2. Coba sendiri

LM35 adalah masukan **analog**. Yang dibaca tegangannya: tiap 10 milivolt berarti 1 derajat.

```cpp
Serial.println(analogReadMilliVolts(5) / 10.0);
```

Jadi 520 milivolt berarti 52 derajat. **Berhasil kalau** angkanya mendekati suhu ruangan. Di atas 110? Lihat [masalah LM35](masalah.md#alatnya).

Di program, LM35 dibaca 16 kali lalu dirata-rata supaya tidak goyang:

```cpp
float derajatLM35() {
  long jumlah = 0;
  for (int i = 0; i < 16; i++) jumlah += analogReadMilliVolts(PIN_GELAS);
  return jumlah / 16 / 10.0;  // 10 milivolt = 1 derajat
}
```

DHT11 mengirim data dengan cara sendiri, jadi dibaca oleh `include/dht11.h`.

## 3. Kenalkan

Sensor berbeda dari lampu. Dia tidak masuk ke JSON, tapi **ditempel ke kalimat yang dikirim**:

```cpp
s += ", gelas " + String(gelas, 0) + " derajat";
```

Yang diterima DeepSeek jadi seperti ini:

        Sensor: suhu kamar 27 derajat, lembap 60 persen, gelas 52 derajat. Alat sekarang: ... Kalimat: tehnya masih panas nggak?

Lalu artinya ditulis di surat:

```cpp
"Suhu kamar di atas 30 derajat berarti panas. Gelas di atas 45 derajat berarti tehnya masih panas. "
```

## Sensor juga bisa salah

Di papan uji kami, LM35 membaca sekitar 205 derajat. Tidak mungkin ada gelas sepanas itu di kamar, jadi kemungkinan besar kabelnya. Makanya ada baris ini:

```cpp
if (gelas > 110) s += ", suhu gelas tidak terbaca";  // tidak masuk akal: cek kabelnya
```

Lebih baik bilang "tidak terbaca" daripada mengirim angka yang salah.

## 4. Uji

| Ketik | Yang diharapkan |
|---|---|
| tehnya masih panas nggak? | menjawab memakai angka sensornya |
| kamarnya panas nggak? | menjawab memakai suhu kamar |
| aduh, gerah ya | kipas menyala, seperti hari 3 |

DHT11 kasar, bisa meleset sekitar 2 derajat.

[Lanjut ke hari 6](hari-6.md){ .tombol }
