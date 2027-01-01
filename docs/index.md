# Kamar Ibu, jadi dalam sembilan hari

![Ibu bilang gerah waktu mau tidur: lampu meredup dan kipas berputar](gambar/kamar.png)

Ibunya Kayla sering kegerahan, tapi tidak pernah bilang. Takut merepotkan. Kayla pernah memasang aplikasi di HP Ibu, tapi tombolnya banyak sekali, jadi tidak pernah dibuka.

Jadi Kayla dan sahabatnya, Naya, membuat kamar yang mengerti kalimat biasa:

> "ibu sudah makan, sekarang mau tidur, tapi kok gerah ya"

Lampu makan padam, lampu kamar meredup, kipas berputar. Satu kalimat, tiga alat.

## Kenapa tidak pakai if?

Kita harus menebak semua kalimatnya:

```cpp
if (kalimat == "gerah")      kipas = 1;
if (kalimat == "panas")      kipas = 1;
if (kalimat == "sumuk")      kipas = 1;
```

Tidak ada habisnya. Jadi tugasnya dibagi:

| Siapa | Tugasnya |
|---|---|
| **DeepSeek** (AI) | memahami maksud kalimatnya |
| **ESP32** | membaca sensor, memeriksa jawaban, dan menggerakkan alat |
| **Tombol** | hal yang mendadak, tanpa AI dan tanpa internet |

## Satu hal yang perlu diingat

**AI tidak mengenal papan kalian. Kita yang mengenalkannya, lewat tulisan.** Di program ini tulisan itu disebut *surat*. Tiap alat baru berarti menambah satu atau dua kalimat di surat.

## Yang akan kalian pelajari

- [merancang](rancangan.md) dengan mindmap, diagram blok, dan timeline,
- keluaran digital: LED dan relay,
- masukan digital: tombol,
- masukan analog: LM35, sensor cahaya, dan kenop,
- mengubah angka sensor jadi kata yang dimengerti AI,
- memeriksa jawaban AI sebelum dipakai,
- [menambah alat kalian sendiri](tambah-alat.md).

!!! warning "Ini proyek belajar"

    Bukan alat kesehatan dan bukan alat keselamatan. Jangan mengandalkannya untuk mengingatkan obat atau memanggil bantuan.

[Mulai dari hari nol](rancangan.md){ .tombol }
