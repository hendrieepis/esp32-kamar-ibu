# Hari nol: merancang

Kayla sudah mau merangkai. Naya menahannya: "Tunggu, kita gambar dulu."

## 1. Mindmap: kebutuhan dulu, baru alat

![Mindmap: di tengah Ibu nyaman di kamar, cabangnya kebutuhan lalu alatnya](gambar/mindmap.png)

Di tengahnya bukan nama alat, tapi **tujuannya**. Lalu tulis kebutuhannya. Alatnya paling akhir.

| Kebutuhan Ibu | Alatnya |
|---|---|
| suka membaca sebelum tidur | lampu warna dan sensor cahaya |
| sering lupa sudah makan, minum, atau minum obat | tiga LED pengingat |
| kegerahan, tapi sungkan bilang | kipas, sensor suhu, kenop |
| butuh bantuan | bel dan tombol |

**Coba buat punya kalian:** ganti tulisan di tengahnya. Misalnya "tanaman tidak kering" atau "kucing tidak lapar".

## 2. Diagram blok: apa masuk, apa keluar

![Diagram blok: masukan di kiri, ESP32 di tengah, keluaran di kanan, DeepSeek di seberang internet](gambar/diagram-blok.png)

- **Kiri, yang masuk:** kalimat, sensor, dan tombol.
- **Tengah:** ESP32-S3.
- **Kanan, yang keluar:** lampu, kipas, dan bel.
- **Atas:** DeepSeek, di seberang internet. Yang dikirim kalimat dan keadaan kamar. Yang pulang cuma daftar angka dan satu pesan pendek.

Lalu Naya bertanya: kalau internetnya putus bagaimana? Jadilah garis merah di bawah: dua tombol yang langsung ke ESP32, tanpa lewat AI.

## 3. Timeline: satu hari, satu bagian

![Timeline sembilan hari](gambar/timeline.png)

Satu hari satu bagian. Kalau ada yang salah, ketahuan dari mana asalnya.

Kalian boleh mengerjakannya lebih cepat atau lebih lambat. Yang penting urutannya dan **empat langkah** ini, yang diulang tiap hari:

1. **Pasang** alatnya.
2. **Coba sendiri**, tanpa AI. Kalau belum jalan, masalahnya di kabel, bukan di AI.
3. **Kenalkan** ke DeepSeek, lewat surat.
4. **Uji**, termasuk kalimat dari hari-hari sebelumnya.

[Lanjut ke yang disiapkan](persiapan.md){ .tombol }
