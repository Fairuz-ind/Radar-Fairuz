// =====================================================================
//   Radar Fairuz - FITUR TAMBAHAN di layar mata
//   Tahun Baru, sapaan sesuai jam, mode horor, layar diretas,
//   mengikuti tangan, lagu 8-bit, mode pameran.
//   (dipanggil dari gambarMata di oled.h)
// =====================================================================
#pragma once
#include "lagu.h"

// ---------- keadaan ----------
unsigned long retasMulai = 0;          // layar diretas (sekali jalan, 6 detik)
unsigned long sapaMulai = 0; int sapaPeriode = -1; long sapaHari = -1; long sapaKunci = -1;
unsigned long hororMulai = 0;          // adegan horor saat ada gerakan
int pirLalu = 0;
int laguMain = -1; unsigned long laguMulai = 0; int laguI = 0; unsigned long laguT = 0, laguNadaMulai = 0;
unsigned long tbRayaMulai = 0; long tbTahunRaya = -1;   // perayaan Tahun Baru
int detikTbLalu = -1;
// mengikuti tangan
bool ikutAktif = false;
float ikutPusat = 90; int ikutSisi = -1, ikutFase = 0; int ikutKiri = -1, ikutKanan = -1;
unsigned long ikutDapat = 0; float ikutArah = 0; int ikutJarak = -1;

// ---------- tanggal dari jam HP ----------
void tanggal(long hari, int& y, int& m, int& d) {           // hari sejak 1970-01-01 -> tanggal
  long z = hari + 719468, era = (z >= 0 ? z : z - 146096) / 146097;
  unsigned doe = (unsigned)(z - era * 146097), yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  y = (int)(yoe + era * 400); unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100), mp = (5 * doy + 2) / 153;
  d = doy - (153 * mp + 2) / 5 + 1; m = mp < 10 ? mp + 3 : mp - 9; if (m <= 2) y++;
}
long hariDari(int y, int m, int d) {                         // tanggal -> hari sejak 1970-01-01
  y -= m <= 2; long era = (y >= 0 ? y : y - 399) / 400; unsigned yoe = (unsigned)(y - era * 400);
  unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1, doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (long)doe - 719468;
}
long detikKeTahunBaru(int& tahun) {
  int y, m, d; tanggal(hariKe(), y, m, d); tahun = y + 1;
  return hariDari(y + 1, 1, 1) * 86400L - detikSekarang();
}

// ---------- lagu ----------
// lagu buatan sendiri dari web (nomor 100), tersimpan di memori alat
Nada laguBuat[262]; int laguBuatN = 0; char judulBuat[24] = ""; unsigned long laguBuatLama = 0;
const Nada* ambilLagu(int i) { return i == 100 ? laguBuat : LAGU[i]; }
const char* judulLagu(int i) { return i == 100 ? judulBuat : JUDUL_LAGU[i]; }
unsigned long lamaLagu(int i) { return i == 100 ? laguBuatLama : LAMA_LAGU[i]; }
void muatLaguku() {
  prefs.begin("radar", true);
  size_t n = prefs.getBytesLength("lagu");
  if (n && n <= sizeof(laguBuat)) { prefs.getBytes("lagu", laguBuat, n); laguBuatN = n / sizeof(Nada); String j = prefs.getString("laguj", "Lagu buatanku"); strlcpy(judulBuat, j.c_str(), sizeof(judulBuat)); }
  prefs.end();
  laguBuatLama = 0; for (int i = 0; i < laguBuatN; i++) laguBuatLama += laguBuat[i].ms;
}
// format dari web: "judul|frek,ms;frek,ms;..."  (frek 0 = jeda)
void terimaLaguku(const String& a) {
  int p = a.indexOf('|'); if (p < 0) return;
  String j = a.substring(0, p); j.trim(); if (!j.length()) j = "Lagu buatanku";
  strlcpy(judulBuat, j.c_str(), sizeof(judulBuat));
  int n = 0; unsigned long lama = 0; int i = p + 1;
  while (i < (int)a.length() && n < 261) {
    int k = a.indexOf(',', i), e = a.indexOf(';', i); if (k < 0) break; if (e < 0) e = a.length();
    int fr = a.substring(i, k).toInt(), ms = a.substring(k + 1, e).toInt();
    if (ms > 0) { laguBuat[n++] = {(uint16_t)fr, (uint16_t)fr, (uint16_t)constrain(ms, 1, 4000)}; lama += ms; }
    i = e + 1;
  }
  laguBuat[n] = {0, 0, 0}; laguBuatN = n + 1; laguBuatLama = lama;
  prefs.begin("radar", false); prefs.putBytes("lagu", laguBuat, laguBuatN * sizeof(Nada)); prefs.putString("laguj", judulBuat); prefs.end();
  tambahLog("SYS", String("Lagu baru: ") + judulBuat);
  kirimCfg();
}
void mainLagu(int i) {
  if (i == 100 && laguBuatN > 1) { laguMain = 100; laguMulai = millis(); laguI = 0; laguT = 0; return; }
  if (i < 0 || i > JUMLAH_LAGU) { laguMain = -1; return; }
  laguMain = i; laguMulai = millis(); laguI = 0; laguT = 0;
}
// frekuensi yang harus dibunyikan sekarang: -1 = tidak ada lagu, 0 = jeda
int laguFrek(unsigned long now) {
  if (laguMain < 0) return -1;
  const Nada* L = ambilLagu(laguMain);
  if (now >= laguT) {
    if (L[laguI].ms == 0) { laguMain = -1; return -1; }
    laguNadaMulai = now; laguT = now + L[laguI].ms; laguI++;
  }
  const Nada& n = L[laguI - 1];
  if (n.f1 == 0) return 0;
  float t = constrain((now - laguNadaMulai) / (float)n.ms, 0.0f, 1.0f);
  return n.f1 + ((int)n.f2 - (int)n.f1) * t;
}

// ---------- mengikuti tangan (menggerakkan servo) ----------
void urusTangan(unsigned long now) {
  // bergantian mengintip 5 derajat ke kiri & kanan, lalu bergeser ke sisi yang lebih dekat
  if (ikutFase == 0) { ang = constrain(ikutPusat + ikutSisi * 5, cfg.sMin, cfg.sMax); tulisServo(ang); ikutFase = 1; tAksi = now + 70; return; }
  int d = ukurStabil(); jarak = d;
  if (ikutSisi < 0) ikutKiri = d; else ikutKanan = d;
  ikutSisi = -ikutSisi; ikutFase = 0;
  if (ikutSisi < 0) {                                        // sepasang bacaan lengkap
    int a = ikutKiri > 0 ? ikutKiri : 999, b = ikutKanan > 0 ? ikutKanan : 999, mn = min(a, b);
    if (mn < 80) {
      ikutJarak = mn;
      if (abs(a - b) > 3) { float g = a < b ? -3 : 3; ikutPusat += g; ikutArah = g; } else ikutArah *= 0.5f;
      if (mn < 12 && now - ikutDapat > 2500) { ikutDapat = now; mainkan(MEL_SENANG); bip(60); }
    } else { ikutJarak = -1; ikutPusat += ikutArah >= 0 ? 1.5f : -1.5f; ikutArah = ikutArah >= 0 ? 1 : -1; }
    if (ikutPusat <= cfg.sMin + 6) { ikutPusat = cfg.sMin + 6; ikutArah = 1; }
    if (ikutPusat >= cfg.sMax - 6) { ikutPusat = cfg.sMax - 6; ikutArah = -1; }
    tAng = ikutPusat; tJarak = ikutJarak;
  }
  tAksi = now + 10;
}
void setIkut(bool on) {
  ikutAktif = on; ikutPusat = ang; ikutFase = 0; ikutArah = 0;
  if (!on) { st = dasar(); }
  tambahLog("SYS", on ? "Mengikuti tangan: aktif" : "Mengikuti tangan: mati");
}

// ---------- bantu gambar ----------
void teksTengah(Adafruit_SSD1306& o, int y, const char* s, int uk) {
  o.setTextSize(uk); int w = strlen(s) * 6 * uk; o.setCursor((128 - w) / 2, y); o.print(s);
}
void wajahKecil(Adafruit_SSD1306& o, int x, int y, int tipe) {   // 0 senang, 1 santai, 2 ngantuk, 3 kaget
  for (int s = 0; s < 2; s++) {
    int cx = x + 10 + s * 26;
    if (tipe == 0) busur(o, cx, y + 16, 8, 200, 340, 3);
    else if (tipe == 2) o.fillRect(cx - 8, y + 14, 16, 3, SSD1306_WHITE);
    else { o.fillRoundRect(cx - 8, y + 2, 16, tipe == 3 ? 22 : 18, 4, SSD1306_WHITE); o.fillRect(cx + 1, y + 6, 4, 4, SSD1306_BLACK); }
  }
}
void ikonNada(Adafruit_SSD1306& o, int x, int y) {
  o.fillCircle(x + 3, y + 8, 3, SSD1306_WHITE); o.drawFastVLine(x + 6, y - 3, 11, SSD1306_WHITE); o.drawLine(x + 6, y - 3, x + 10, y, SSD1306_WHITE);
}
void glitch(Adafruit_SSD1306& o, unsigned long now) {
  uint8_t* buf = o.getBuffer(); int baris = (now / 70) % 8; int geser = (int)(random(9)) - 4;
  if (geser == 0 || random(3)) return;
  uint8_t tmp[128]; memcpy(tmp, buf + baris * 128, 128);
  for (int x = 0; x < 128; x++) buf[baris * 128 + x] = tmp[(x - geser + 128) % 128];
}

// ---------- layar-layar fitur ----------
void layarTahunBaru(unsigned long now, long sisa, int tahun) {
  oMata.setTextColor(SSD1306_WHITE);
  char b[24];
  if (sisa > 10) {
    snprintf(b, sizeof(b), "MENUJU %d", tahun); teksTengah(oMata, 2, b, 1);
    long hr = sisa / 86400; long j = (sisa % 86400) / 3600, mn = (sisa % 3600) / 60, dt = sisa % 60;
    if (hr > 0) { snprintf(b, sizeof(b), "%ld HARI", hr); teksTengah(oMata, 18, b, 2); }
    snprintf(b, sizeof(b), "%02ld:%02ld:%02ld", j, mn, dt); teksTengah(oMata, hr > 0 ? 42 : 26, b, 2);
  } else {                                                    // 10 detik terakhir: angka besar
    snprintf(b, sizeof(b), "%ld", max(1L, sisa)); oMata.setTextSize(5); oMata.setCursor(14, 14); oMata.print(b);
    wajahKecil(oMata, 70, 18, 3);
  }
}
void layarRaya(unsigned long now, int tahun) {
  unsigned long t = now - tbRayaMulai;
  for (int k = 0; k < 5; k++) {
    const int X[5] = {24, 100, 64, 40, 90}, Y[5] = {18, 14, 26, 10, 30};
    long st0 = (long)t % 3000 - k * 350; if (st0 < 0) continue;
    if (st0 < 400) { oMata.drawFastVLine(X[k], 63 - (63 - Y[k]) * st0 / 400, (63 - Y[k]) * st0 / 400, SSD1306_WHITE); continue; }
    float r = min(16.0f, (st0 - 400) / 33.0f);
    for (int j = 0; j < 12; j++) { float a = j * PI / 6; oMata.drawPixel(X[k] + cosf(a) * r, Y[k] + sinf(a) * r + (st0 - 400) / 250.0f, SSD1306_WHITE); oMata.drawPixel(X[k] + cosf(a) * r * .6f, Y[k] + sinf(a) * r * .6f, SSD1306_WHITE); }
  }
  char b[12]; snprintf(b, sizeof(b), "%d!", tahun); teksTengah(oMata, 42, b, 3);
}
void layarSapa(unsigned long now) {
  int p = sapaPeriode;                                        // 0 pagi, 1 siang, 2 sore, 3 malam
  wajahKecil(oMata, 2, 22, p == 3 ? 2 : p == 0 ? 0 : 1);
  if (p == 0) { oMata.drawCircle(12, 8, 5, SSD1306_WHITE); for (int k = 0; k < 8; k++) { float a = k * PI / 4; oMata.drawLine(12 + cosf(a) * 7, 8 + sinf(a) * 7, 12 + cosf(a) * 9, 8 + sinf(a) * 9, SSD1306_WHITE); } }
  if (p == 3) { oMata.fillCircle(10, 9, 7, SSD1306_WHITE); oMata.fillCircle(14, 6, 6, SSD1306_BLACK); }
  const char* L1[4] = {"Pagi,", "Siang,", "Sore!", "Udah"};
  const char* L2[4] = {"Fairuz!", "Fairuz!", "Udah makan?", "malem,"};
  const char* L3[4] = {"", "", "", "tidur!"};
  int masuk = max(0, 60 - (int)(now - sapaMulai) / 5);       // teks meluncur masuk
  oMata.setTextColor(SSD1306_WHITE); oMata.setTextSize(p == 2 ? 1 : 2);
  oMata.setTextSize(2); oMata.setCursor(60 + masuk, 6); oMata.print(L1[p]);
  oMata.setTextSize(p == 2 || p == 3 ? 1 : 2); oMata.setCursor(60 + masuk, p == 2 || p == 3 ? 30 : 28); oMata.print(L2[p]);
  if (L3[p][0]) { oMata.setTextSize(2); oMata.setCursor(60 + masuk, 44); oMata.print(L3[p]); }
}
void layarHororDiam(unsigned long now) {
  for (int s = 0; s < 2; s++) {
    int cx = s ? 92 : 36;
    oMata.fillCircle(cx, 32, 17, SSD1306_WHITE); oMata.fillCircle(cx, 32, 13, SSD1306_BLACK);
    int px = cx + (int)(3 * sinf(now / 900.0f + s)); oMata.fillCircle(px, 32, 2, SSD1306_WHITE);
  }
  if ((now / 1700) % 3 == 0) glitch(oMata, now);
}
void layarHororAdegan(unsigned long now) {
  unsigned long t = now - hororMulai;
  oMata.setTextColor(SSD1306_WHITE);
  if (t < 1800) {
    const char* s = "di belakangmu..."; char b[20]; int n = min((int)strlen(s), (int)(t / 100));
    memcpy(b, s, n); b[n] = 0; oMata.setTextSize(1); oMata.setCursor(16, 26); oMata.print(b);
    if ((t / 80) % 4 == 0) glitch(oMata, now);
  } else {                                                    // seringai
    oMata.fillTriangle(20, 8, 48, 14, 44, 26, SSD1306_WHITE); oMata.fillTriangle(20, 8, 44, 26, 22, 22, SSD1306_WHITE);
    oMata.fillTriangle(108, 8, 80, 14, 84, 26, SSD1306_WHITE); oMata.fillTriangle(108, 8, 84, 26, 106, 22, SSD1306_WHITE);
    for (int y = 34; y < 64; y++) { float dy = (y - 34) / 30.0f; int hw = 50 * sqrtf(max(0.0f, 1 - dy * dy)); oMata.drawFastHLine(64 - hw, y, hw * 2, SSD1306_WHITE); }
    for (int x = 18; x < 110; x += 8) { oMata.fillTriangle(x, 42, x + 8, 42, x + 4, 50, SSD1306_BLACK); oMata.fillTriangle(x + 4, 63, x + 8, 54, x + 12, 63, SSD1306_BLACK); }
    oMata.invertDisplay((t / 120) % 2);
  }
}
void layarRetas(unsigned long now) {
  unsigned long t = now - retasMulai;
  oMata.setTextColor(SSD1306_WHITE); oMata.setTextSize(1);
  if (t < 2500) {                                             // hujan kode
    for (int c = 0; c < 18; c++) {
      randomSeed(c * 7919); int sp = 20 + random(30), y0 = random(64), h = 3 + random(5);
      int y = ((y0 + (int)(t * sp / 1000)) % 90) - 20;
      for (int k = 0; k < h; k++) { randomSeed(c * 31 + k + t / 120); oMata.setCursor(c * 7, y - k * 8); oMata.print("01#%$&*"[random(7)]); }
    }
    randomSeed(micros());
  } else if (t < 4000) {
    oMata.fillRect(0, 0, 128, 64, SSD1306_WHITE); oMata.setTextColor(SSD1306_BLACK);
    teksTengah(oMata, 6, "SYSTEM", 2); teksTengah(oMata, 26, "HACKED", 2); teksTengah(oMata, 50, "by Fairuz", 1);
    oMata.setTextColor(SSD1306_WHITE); oMata.invertDisplay((t / 200) % 2);
  } else {
    oMata.invertDisplay(false);
    int p = min(100, (int)((t - 4000) / 18));
    teksTengah(oMata, 6, p < 100 ? "MEMULIHKAN..." : "NORMAL :)", 1);
    oMata.drawRect(10, 26, 108, 11, SSD1306_WHITE); oMata.fillRect(12, 28, 104 * p / 100, 7, SSD1306_WHITE);
    char b[6]; snprintf(b, 6, "%d%%", p); teksTengah(oMata, 46, b, 1);
  }
}
void layarIkut(unsigned long now) {
  bool dapat = now - ikutDapat < 1500;
  float dx = constrain(ikutArah * 4, -14.0f, 14.0f);
  for (int s = 0; s < 2; s++) {
    int cx = (s ? 92 : 36) + dx;
    if (dapat && s) { busur(oMata, cx, 38, 14, 200, 340, 5); continue; }
    oMata.fillRoundRect(cx - 16, 18, 32, 32, 7, SSD1306_WHITE);
    oMata.fillRoundRect(cx - 3 + dx * .6f, 30, 7, 7, 2, SSD1306_BLACK);
  }
  oMata.setTextColor(SSD1306_WHITE); oMata.setTextSize(1);
  if (dapat) { oMata.setCursor(2, 54); oMata.print("dapat!"); }
  else if (ikutJarak > 0) { char b[8]; snprintf(b, 8, "%dcm", ikutJarak); oMata.setCursor(126 - strlen(b) * 6, 0); oMata.print(b); }
  else { oMata.setCursor(2, 54); oMata.print("mana tanganmu?"); }
}
void layarLagu(unsigned long now) {
  unsigned long t = now - laguMulai;
  oMata.setTextColor(SSD1306_WHITE);
  if ((t / 4000) % 2 == 0) {
    int dy = 3 * sinf(t / 80.0f);
    wajahKecil(oMata, 34, 2 + dy, 0);
    for (int k = 0; k < 3; k++) ikonNada(oMata, (int)(t / 33 + k * 45) % 128, 12 + 6 * sinf(t / 200.0f + k));
    teksTengah(oMata, 40, judulLagu(laguMain), 1);
    oMata.drawRect(14, 54, 100, 4, SSD1306_WHITE); oMata.fillRect(14, 54, 100 * min(1.0f, t / (float)max(1UL, lamaLagu(laguMain))), 4, SSD1306_WHITE);
  } else {
    oMata.setTextSize(1); oMata.setCursor(2, 0); oMata.print(judulLagu(laguMain));
    int f = max(0, laguFrekTerakhir);
    for (int i = 0; i < 14; i++) {
      int v = 6 + (int)(26 * fabsf(sinf(t / 160.0f + i * 0.9f) * cosf(t / 430.0f + i * 0.4f))) + (f ? (f / 120 + i * 3) % 10 : 0);
      oMata.fillRect(6 + i * 8, 56 - v, 6, v, SSD1306_WHITE);
    }
  }
}
void layarPameran(unsigned long now, int s) {
  oMata.setTextColor(SSD1306_WHITE);
  char b[12]; snprintf(b, 12, "FITUR %d/8", s + 1);
  if (s) { oMata.setTextSize(1); oMata.setCursor(2, 0); oMata.print(b); }
  switch (s) {
    case 0: oMata.drawRect(0, 0, 128, 64, SSD1306_WHITE); teksTengah(oMata, 10, "RADAR", 2); teksTengah(oMata, 28, "FAIRUZ", 2); teksTengah(oMata, 50, "by Fairuz", 1); break;
    case 1: {
      for (int r : {10, 20, 30}) oMata.drawCircleHelper(34, 60, r, 0x1 | 0x2, SSD1306_WHITE);
      float a = radians(ang); oMata.drawLine(34, 60, 34 + 30 * cosf(a), 60 - 30 * sinf(a), SSD1306_WHITE);
      oMata.setTextSize(1); oMata.setCursor(70, 22); oMata.print("Radar"); oMata.setCursor(70, 36); oMata.print("180 derajat"); } break;
    case 2: oMata.setTextSize(1); oMata.setCursor(4, 16); oMata.print("Sensor:"); oMata.setCursor(10, 30); oMata.print("- Ultrasonik");
            oMata.setCursor(10, 41); oMata.print("- PIR + DHT11"); oMata.setCursor(10, 52); oMata.print("- Remot IR"); break;
    case 3: wajahKecil(oMata, 6, 20, 1); oMata.setTextSize(1); oMata.setCursor(62, 22); oMata.print("Mata OLED"); oMata.setCursor(62, 36); oMata.print("8 ekspresi"); break;
    case 4: oMata.drawRect(10, 16, 40, 40, SSD1306_WHITE); oMata.drawLine(10, 30, 30, 30, SSD1306_WHITE); oMata.fillRect(36, 44, 10, 8, SSD1306_WHITE);
            oMata.setTextSize(1); oMata.setCursor(58, 22); oMata.print("Peta ruangan"); oMata.setCursor(58, 36); oMata.print("otomatis"); break;
    case 5: oMata.setTextSize(1); oMata.setCursor(4, 16); oMata.print("4 mode:"); oMata.setCursor(10, 30); oMata.print("SAPU  LACAK"); oMata.setCursor(10, 44); oMata.print("JAGA  MANUAL"); break;
    case 6: oMata.drawRoundRect(10, 14, 22, 40, 4, SSD1306_WHITE); oMata.drawFastHLine(16, 48, 10, SSD1306_WHITE);
            oMata.setTextSize(1); oMata.setCursor(42, 22); oMata.print("Kendali HP"); oMata.setCursor(42, 36); oMata.print("radar.fairuz"); break;
    case 7: ikonNada(oMata, 14, 26); oMata.setTextSize(1); oMata.setCursor(36, 22); oMata.print("Video & lagu"); oMata.setCursor(36, 36); oMata.print("di layar mata"); break;
  }
}

// ---------- pemicu dari kejadian ----------
void cekPemicuFitur(unsigned long now) {
  bool gerakBaru = (pirStat == 1 && pirLalu != 1) || (pintuBuka && now - pintuT < 200);
  pirLalu = pirStat;
  if (!gerakBaru) return;
  if (cfg.hr && now - hororMulai > 8000) { hororMulai = now; mainkan(MEL_HOROR); return; }
  if (cfg.sj && jamTahu()) {                                 // sapa sekali per waktu (pagi/siang/sore/malam)
    int j = jamKe(); int p = (j >= 4 && j < 11) ? 0 : (j < 15 && j >= 11) ? 1 : (j < 18 && j >= 15) ? 2 : 3;
    long kunci = (j < 4 ? hariKe() - 1 : hariKe()) * 4 + p;
    if (kunci != sapaKunci) { sapaKunci = kunci; sapaPeriode = p; sapaMulai = now; mainkan(MEL_SENANG); }
  }
}

// ---------- pengatur: true = layar fitur sedang tampil ----------
volatile int fiturLayar = 0;   // 0 tidak ada, 1 tahun baru, 2 sapa, 3 horor, 4 retas, 5 ikut, 6 lagu, 7 pameran
bool layarFitur(unsigned long now) {
  cekPemicuFitur(now);
  bool bahaya = now < alarmSampai || st == S_KUNCI || (st == S_LACAK && mode == M_JAGA);
  int f = 0;
  oMata.clearDisplay(); oMata.invertDisplay(false);
  // Tahun Baru
  long sisaTb = 1L << 30; int tahun = 0;
  if (cfg.tb && jamTahu()) {
    sisaTb = detikKeTahunBaru(tahun);
    int y, m, d; tanggal(hariKe(), y, m, d);
    if (m == 1 && d == 1 && detikSekarang() % 86400 < 60 && tbTahunRaya != y) { tbTahunRaya = y; tbRayaMulai = now; mainLagu(JUMLAH_LAGU); }
    if (sisaTb <= 10 && sisaTb > 0 && sisaTb != detikTbLalu) { detikTbLalu = sisaTb; bip(80); }
  }
  if (now - retasMulai < 6000 && retasMulai) { layarRetas(now); f = 4; }
  else if (tbRayaMulai && now - tbRayaMulai < 30000) { layarRaya(now, tbTahunRaya); f = 1; }
  else if (cfg.tb && sisaTb <= 60 && sisaTb > 0) { layarTahunBaru(now, sisaTb, tahun); f = 1; }
  else if (bahaya && !cfg.hr) { return false; }                // penyusup: wajah sangar didahulukan
  else if (cfg.hr && hororMulai && now - hororMulai < 4500) { layarHororAdegan(now); f = 3; }
  else if (sapaMulai && now - sapaMulai < 4000) { layarSapa(now); f = 2; }
  else if (laguMain >= 0) { layarLagu(now); f = 6; }
  else if (ikutAktif) { layarIkut(now); f = 5; }
  else if (cfg.pm && (now / 1000) % 7 < 4) { layarPameran(now, (now / 7000) % 8); f = 7; }
  else if (cfg.hr) { layarHororDiam(now); f = 3; }
  else if (cfg.tb && sisaTb < 86400L * 40 && (now / 1000) % 15 < 4) { layarTahunBaru(now, sisaTb, tahun); f = 1; }
  fiturLayar = f;
  if (!f) return false;
  eksFlag = 5;
  oMata.display();
  return true;
}
