// g++ -std=c++17 -I include -I .pio/libdeps/hari-9/ArduinoJson/src uji/uji.cpp -o /tmp/uji && /tmp/uji
#include <cstdio>
#include "perintah.h"
int gagal = 0;
void cek(const char *nama, bool benar) { if (!benar) { gagal++; printf("SALAH: %s\n", nama); } }
bool tolak(const char *j) {  // ditolak, dan keadaan lama utuh
  Perintah p; p.kipas = 1; p.merah = 9;
  return !periksa(j, p) && p.kipas == 1 && p.merah == 9;
}
int main() {
  Perintah p;
  cek("lengkap", periksa(R"({"warna":[40,20,0],"makan":0,"minum":1,"obat":1,"kipas":1,"bunyi":2,"pesan":"Halo"})", p)
      && p.merah == 40 && p.hijau == 20 && p.minum == 1 && p.obat == 1 && p.kipas == 1 && p.bunyi == 2 && p.pesan == "Halo");
  cek("yang tidak disebut tetap", periksa(R"({"warna":[1,2,3],"pesan":"x"})", p) && p.kipas == 1 && p.obat == 1 && p.merah == 1);
  cek("bunyi tidak diulang", p.bunyi == 0);
  cek("bukan JSON", tolak("kipasnya sudah nyala ya"));
  cek("kosong", tolak(""));
  cek("daftar, bukan objek", tolak("[1,2]"));
  cek("warna lewat batas", tolak(R"({"warna":[300,0,0]})"));
  cek("warna minus", tolak(R"({"warna":[-1,0,0]})"));
  cek("warna cuma dua", tolak(R"({"warna":[1,2]})"));
  cek("warna pakai kata", tolak(R"({"warna":"merah"})"));
  cek("warna berisi kosong", tolak(R"({"warna":[1,null,2]})"));
  cek("kipas dua", tolak(R"({"kipas":2})"));
  cek("kipas pakai kata", tolak(R"({"kipas":"nyala"})"));
  cek("kipas benar, obat ngawur", tolak(R"({"kipas":0,"obat":7})"));
  cek("bunyi lima", tolak(R"({"bunyi":5})"));
  Perintah q; q.kipas = 1; q.merah = 9; q.obat = 1;
  cek("cuma kipas yang diubah", periksa(R"({"ubah":["kipas"],"warna":[255,255,255],"obat":0,"kipas":0,"bunyi":3})", q)
      && q.kipas == 0 && q.merah == 9 && q.obat == 1 && q.bunyi == 0);
  cek("ubah kosong", periksa(R"({"ubah":[],"warna":[255,255,255],"kipas":1,"pesan":"Masih panas"})", q)
      && q.kipas == 0 && q.merah == 9 && q.pesan == "Masih panas");
  cek("ubah dua alat", periksa(R"({"ubah":["warna","bunyi"],"warna":[1,2,3],"bunyi":1,"obat":0})", q)
      && q.merah == 1 && q.bunyi == 1 && q.obat == 1);
  cek("ubah bukan daftar", tolak(R"({"ubah":"kipas","kipas":0})"));
  cek("di luar daftar tetap diperiksa", tolak(R"({"ubah":[],"kipas":7})"));
  printf("gagal=%d\n", gagal);
  return gagal;
}
