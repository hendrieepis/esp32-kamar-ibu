# DeepSeek: dikirim apa, dijawab apa

![Diagram blok: masukan di kiri, ESP32-S3 di tengah, keluaran di kanan, DeepSeek di seberang internet](gambar/diagram-blok.png)

Baca halaman ini sebelum bagian 1. Semua bagian memakai cara yang sama.

## Yang dikirim: dua pesan

| Pesan | Isinya |
|---|---|
| `system` | **surat** kita: alat apa saja yang ada, dan apa aturannya |
| `user` | **keadaan** alat sekarang, lalu **kalimat** yang diketik |

Kodenya ada di `include/deepseek.h`:

```cpp
tanya["model"] = "deepseek-flash";
tanya["response_format"]["type"] = "json_object";
tanya["messages"][0]["role"] = "system";
tanya["messages"][0]["content"] = surat;
tanya["messages"][1]["role"] = "user";
tanya["messages"][1]["content"] = isi;
```

Contoh isi pesan `user`:

        Alat sekarang: warna [0,0,0], makan 0, minum 0, obat 0, kipas 0. Kalimat: aduh gerah ya

**DeepSeek tidak mengingat pertanyaan sebelumnya.** Jadi surat dan keadaannya dikirim lagi setiap kali. Kalau keadaannya tidak dikirim, dia tidak tahu kipasnya sedang menyala atau tidak.

## Kuncinya ikut dikirim

```cpp
http.addHeader("Authorization", String("Bearer ") + DEEPSEEK_API_KEY);
int kode = http.POST(badan);
```

Dari kunci itu DeepSeek tahu saldo siapa yang dipakai. Lalu dia membalas dengan angka:

| Angka | Artinya |
|---|---|
| 200 | berhasil |
| 401 | kuncinya salah |
| 402 | saldonya habis |

Jawabannya ada di dalam `choices`, `message`, `content`:

```cpp
jawaban = jawab["choices"][0]["message"]["content"] | "";
```

## Yang dijawab: cuma yang berubah

        {"ubah":{"kipas":1},"pesan":"Kipasnya kunyalakan ya."}

- `ubah` berisi alat yang perlu berubah, dengan angka barunya.
- Alat yang tidak ditulis, dibiarkan.
- `pesan` adalah balasan untuk orangnya.

### Kenapa tidak semua alat saja?

Awalnya begitu: setiap jawaban menulis ulang semua alat. Akibatnya, di kamar gelap lampu ikut menyala di **35 dari 50** percobaan, padahal kalimatnya tidak soal lampu. Dengan `ubah`, program cuma menyentuh alat yang ditulis. AI-nya masih bisa keliru, tapi jauh lebih jarang.

## Surat dasar

Sebelum ada alat satu pun, suratnya sudah berisi aturan main. Bagian ini **tidak diubah lagi** sampai akhir:

```cpp
// Surat dasar
"Kamu mengatur alat di kamar lewat papan ESP32-S3. "
"Alat dan sensormu cuma yang disebut di surat ini. Selain itu belum ada: "
"bilang belum ada, jangan menebak dan jangan mengaku sudah melakukannya. "
"Jawab selalu dengan JSON berbentuk {\"ubah\":{},\"pesan\":\"\"}. "
"Isi \"ubah\" cuma alat yang perlu berubah karena kalimat pengguna, beserta angka barunya. "
"Alat lain jangan ditulis. Cuma bertanya, atau alatnya belum ada: \"ubah\" kosong. "
"\"pesan\": bahasa Indonesia yang hangat, paling banyak 60 huruf, tanpa emoji, jangan memberi saran obat. "
```

| Kalimat | Gunanya |
|---|---|
| Alat dan sensormu cuma yang disebut ... | supaya tidak mengaku punya alat lain |
| Jawab selalu dengan JSON ... | supaya jawabannya bisa dibaca program |
| Isi "ubah" cuma alat yang perlu berubah ... | supaya alat lain tidak ikut bergerak |
| "pesan": ... jangan memberi saran obat | membatasi balasannya |

Tanda `\"` artinya tanda kutip di dalam tulisan.

[Mulai bagian 1](bagian-1.md){ .tombol }
