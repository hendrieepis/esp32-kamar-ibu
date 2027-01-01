// g++ -std=c++17 -I bagian-6 -I .pio/libdeps/bagian-6/ArduinoJson/src uji/uji.cpp -o /tmp/uji && /tmp/uji
#include <cstdio>
#include "perintah.h"
int gagal = 0, jumlah = 0;
void cek(const char *nama, bool benar) { jumlah++; if (!benar) { gagal++; printf("SALAH: %s\n", nama); } }
bool tolak(const char *j) {  // ditolak, dan keadaan lama utuh
  Perintah p; p.kipas = 1; p.merah = 9;
  return !periksa(j, p) && p.kipas == 1 && p.merah == 9;
}
int main() {
  Perintah p;
  cek("lengkap", periksa(R"({"ubah":{"warna":[40,20,0],"makan":0,"minum":1,"obat":1,"kipas":1,"bunyi":2},"pesan":"Halo"})", p)
      && p.merah == 40 && p.hijau == 20 && p.minum == 1 && p.obat == 1 && p.kipas == 1 && p.bunyi == 2 && p.pesan == "Halo");
  cek("yang tidak ditulis tetap", periksa(R"({"ubah":{"warna":[1,2,3]},"pesan":"x"})", p) && p.kipas == 1 && p.obat == 1 && p.merah == 1);
  cek("bunyi tidak diulang", p.bunyi == 0);
  cek("ubah kosong", periksa(R"({"ubah":{},"pesan":"Masih panas"})", p) && p.kipas == 1 && p.merah == 1 && p.pesan == "Masih panas");
  cek("alat yang tidak dikenal diabaikan", periksa(R"({"ubah":{"tv":1}})", p) && p.kipas == 1);
  cek("bukan JSON", tolak("kipasnya sudah nyala ya"));
  cek("JSON rusak", tolak(R"({"ubah":{"warna":[255,255,,255,255]}})"));
  cek("kosong", tolak(""));
  cek("tanpa ubah", tolak(R"({"kipas":0,"pesan":"x"})"));
  cek("ubah berisi daftar", tolak(R"({"ubah":["kipas"],"kipas":0})"));
  cek("warna lewat batas", tolak(R"({"ubah":{"warna":[300,0,0]}})"));
  cek("warna minus", tolak(R"({"ubah":{"warna":[-1,0,0]}})"));
  cek("warna cuma dua", tolak(R"({"ubah":{"warna":[1,2]}})"));
  cek("warna pakai kata", tolak(R"({"ubah":{"warna":"merah"}})"));
  cek("warna berisi kosong", tolak(R"({"ubah":{"warna":[1,null,2]}})"));
  cek("kipas dua", tolak(R"({"ubah":{"kipas":2}})"));
  cek("kipas pakai kata", tolak(R"({"ubah":{"kipas":"nyala"}})"));
  cek("kipas benar, obat ngawur", tolak(R"({"ubah":{"kipas":0,"obat":7}})"));
  cek("bunyi lima", tolak(R"({"ubah":{"bunyi":5}})"));
  printf("%d uji, gagal=%d\n", jumlah, gagal);
  return gagal;
}
