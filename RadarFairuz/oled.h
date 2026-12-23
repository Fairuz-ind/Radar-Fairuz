// =====================================================================
//   Radar Fairuz - 2 layar OLED 0.96" (SSD1306, 128x64, I2C)
//   OLED 1 = MATA   : SDA 21, SCL 22  (di kepala, ikut menoleh)
//   OLED 2 = STATUS : SDA 18, SCL 23  (di badan, boleh belum dipasang)
//   Keduanya VCC -> 3V3, GND -> GND.
//   Layar digambar di inti (core) 0 supaya radar di inti 1 tidak melambat.
// =====================================================================
#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int PIN_SDA_MATA = 21, PIN_SCL_MATA = 22;
const int PIN_SDA_STAT = 18, PIN_SCL_STAT = 23;

Adafruit_SSD1306 oMata(128, 64, &Wire, -1, 400000, 400000);
Adafruit_SSD1306 oStat(128, 64, &Wire1, -1, 400000, 400000);
bool adaMata = false, adaStat = false;
unsigned long nyalaPada = 0;
extern unsigned long senangSampai;   // diisi saat HP tersambung

// mencari alamat OLED (0x3C atau 0x3D) di satu jalur I2C
uint8_t cariOled(TwoWire& w) {
  for (uint8_t a : {0x3C, 0x3D}) { w.beginTransmission(a); if (w.endTransmission() == 0) return a; }
  return 0;
}

bool layarFitur(unsigned long now);   // di fitur.h
// ---------------- MATA (model Kotak Cowok, dinamis) ----------------
// Ekspresi: santai, melirik, curiga, kaget, mengantuk, senang, marah + mode pesan.
// Gerak memakai "pegas" (sedikit memantul), pupil ikut arah pandangan, kedipan kelopak realistis.
enum Eks { E_SANTAI, E_MELIRIK, E_CURIGA, E_KAGET, E_KANTUK, E_SENANG, E_MARAH };
struct Wajah { float w, h, cy, a, lidL, lidR, boL, biL, boR, biR; };
const Wajah W_EKS[] = {
  // w   h   cy   a  lidL lidR boL biL boR biR
  {32, 32, 34,  0,  0,  0, 10, 10, 10, 10},   // santai
  {28, 32, 34,  0,  0,  0, 10, 11, 10, 11},   // melirik
  {32, 32, 34,  0, 16,  0, 24, 26, 10,  4},   // curiga
  {34, 38, 36,  0,  0,  0,  4,  2,  4,  2},   // kaget
  {32, 22, 38,  0, 10, 10, 22, 24, 22, 24},   // mengantuk
  {32, 32, 34,  0,  0,  0,  6,  8,  9, 11},   // senang
  {36, 26, 37,  1,  0,  0, 10, 10, 10, 10},   // marah
};
struct Pegas {
  float v, vel, t, k, c;
  float step(float dt) { for (int i = 0; i < 4; i++) { float a = k * (t - v) - c * vel; vel += a * dt / 4; v += vel * dt / 4; } return v; }
};
Wajah wj = W_EKS[E_SENANG];
Eks eks = E_SENANG, eksLama = E_SENANG;
Pegas pOx = {0, 0, 0, 260, 13}, pOy = {0, 0, 0, 200, 11}, pSx = {1, 0, 1, 320, 10}, pSy = {1, 0, 1, 320, 10};
Pegas pGx = {0, 0, 0, 520, 20}, pGy = {0, 0, 0, 520, 20}, pKm = {0, 0, 0, 120, 16};
unsigned long eksMulai = 0, kedipMulai = 0, kedipBerikut = 2500, lihatBerikut = 0, diamMulai = 0, tLalu = 0;
float lihatX = 0, lihatY = 0, sudutN = 0;
int getarFase = 0;
// pesan dari HP
char pesanTeks[64] = "";
unsigned long pesanMulai = 0, pesanLama = 0;
bool pesanBaru = false;

float ke(float a, float b, float t) { return a + (b - a) * t; }
float batas(float v, float a, float b) { return v < a ? a : v > b ? b : v; }

void quad(Adafruit_SSD1306& o, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, uint16_t c) {
  o.fillTriangle(x0, y0, x1, y1, x2, y2, c);
  o.fillTriangle(x0, y0, x2, y2, x3, y3, c);
}
void garisTebal(Adafruit_SSD1306& o, int x0, int y0, int x1, int y1, int t) {
  for (int i = 0; i < t; i++) o.drawLine(x0, y0 + i, x1, y1 + i, SSD1306_WHITE);
}
void busur(Adafruit_SSD1306& o, float cx, float cy, float r, int a0, int a1, int tebal) {
  for (int a = a0; a <= a1; a += 4) { float rd = radians(a); o.fillCircle(cx + r * cosf(rd), cy + r * sinf(rd), tebal / 2, SSD1306_WHITE); }
}
void bintang(Adafruit_SSD1306& o, int x, int y, int r) {
  o.fillTriangle(x, y - r, x + r / 3, y, x, y + r, SSD1306_WHITE); o.fillTriangle(x, y - r, x - r / 3, y, x, y + r, SSD1306_WHITE);
  o.fillTriangle(x - r, y, x, y - r / 3, x + r, y, SSD1306_WHITE); o.fillTriangle(x - r, y, x, y + r / 3, x + r, y, SSD1306_WHITE);
}
void sudutBidik(Adafruit_SSD1306& o, int n) {
  if (n < 1) return;
  const int P[4][4] = {{2, 2, 1, 1}, {125, 2, -1, 1}, {2, 61, 1, -1}, {125, 61, -1, -1}};
  for (auto& p : P) {
    o.drawFastHLine(min(p[0], p[0] + n * p[2]), p[1], n + 1, SSD1306_WHITE);
    o.drawFastVLine(p[0], min(p[1], p[1] + (n - 2) * p[3]), max(1, n - 2) + 1, SSD1306_WHITE);
  }
}
void uratMarah(Adafruit_SSD1306& o, int x, int y) {
  for (int dx = -1; dx <= 1; dx += 2) for (int dy = -1; dy <= 1; dy += 2) {
    int cx = x + dx * 4, cy = y + dy * 4;
    for (int t = 0; t < 2; t++) { o.drawLine(cx, cy + t, cx + dx * 4, cy + t, SSD1306_WHITE); o.drawLine(cx + t, cy, cx + t, cy + dy * 4, SSD1306_WHITE); }
  }
}
void tandaGetar(Adafruit_SSD1306& o) {
  for (int y : {22, 34}) {
    o.drawLine(4, y, 7, y + 3, SSD1306_WHITE); o.drawLine(7, y + 3, 4, y + 6, SSD1306_WHITE);
    o.drawLine(123, y, 120, y + 3, SSD1306_WHITE); o.drawLine(120, y + 3, 123, y + 6, SSD1306_WHITE);
  }
}
// kedip realistis: menutup 70 ms, tertutup 30 ms, membuka 140 ms
float nilaiKedip(unsigned long now) {
  unsigned long d = now - kedipMulai;
  if (d < 70) return d / 70.0f;
  if (d < 100) return 1;
  if (d < 240) return 1 - (d - 100) / 140.0f;
  return 0;
}
int lebarPesan() { return strlen(pesanTeks) * 12; }
bool pesanAktif(unsigned long now) {
  if (!pesanTeks[0]) return false;
  return now - pesanMulai < pesanLama;
}
void tampilPesan(const String& s) {           // dipanggil dari perintah "msg:"
  int n = 0;
  for (unsigned i = 0; i < s.length() && n < 60; i++) { char c = s[i]; if (c >= 32 && c <= 126) pesanTeks[n++] = c; }
  pesanTeks[n] = 0;
  if (!n) return;
  pesanMulai = millis();
  pesanLama = 900 + (unsigned long)((118 + lebarPesan()) / 55.0f * 1000) * 3 + 700;   // berjalan 3 kali
  pesanBaru = true;
}

Eks pilihEkspresi(unsigned long now, bool& getar, bool& kunci) {
  getar = false; kunci = false;
  if (paksaEks >= 0 && now < paksaSampai) {
    if (paksaEks == 7) { kunci = true; return E_MARAH; }
    if (paksaEks == 8) { getar = true; return E_MARAH; }
    return (Eks)constrain(paksaEks, 0, 6);
  }
  if (now - nyalaPada < 2500 || now < senangSampai) return E_SENANG;
  bool jagaLacak = (st == S_LACAK && mode == M_JAGA);
  if (st == S_KUNCI) { kunci = true; return E_MARAH; }
  if (now < alarmSampai) { getar = true; return E_MARAH; }
  if (jagaLacak) return E_MARAH;
  if (pesanAktif(now)) return E_SANTAI;
  if (pintuBuka && now - pintuT < 3000) return E_KAGET;
  if (st == S_CARI) return E_CURIGA;
  if (st == S_DIAM) {
    if (diamMulai == 0) diamMulai = now;
    return (now - diamMulai > (unsigned long)cfg.ot * 1000UL) ? E_KANTUK : E_SANTAI;
  }
  diamMulai = 0;
  if (st == S_LACAK) return E_MELIRIK;
  return E_SANTAI;
}

void gambarMata(unsigned long now) {
  // VIDEO dari HP: tampilkan bingkai apa adanya (kecuali ada penyusup)
  if (now - videoT < 1500 && !(now < alarmSampai || st == S_KUNCI)) {
    if (videoBaru) { videoBaru = false; memcpy(oMata.getBuffer(), videoBuf, 1024); oMata.invertDisplay(false); oMata.display(); }
    eksFlag = 4; tLalu = now;
    return;
  }
  if (layarFitur(now)) { tLalu = now; return; }   // fitur tambahan (fitur.h)
  float dt = tLalu ? batas((now - tLalu) / 1000.0f, 0.005f, 0.08f) : 0.033f; tLalu = now;
  bool getar, kunci;
  Eks baru = pilihEkspresi(now, getar, kunci);
  if (baru != eks) {
    eksLama = eks; eks = baru; eksMulai = now;
    if (eks == E_KAGET || (eksLama == E_KANTUK && eks != E_KANTUK)) { pSx.v = 1.35f; pSy.v = 1.4f; pOy.v = -6; }   // membesar memantul / terbangun
  }
  bool marah = (eks == E_MARAH), pesan = pesanAktif(now) && !marah;
  eksNow = eks; eksFlag = getar ? 1 : kunci ? 2 : pesan ? 3 : 0;
  float ts = (now - eksMulai) / 1000.0f, tt = now / 1000.0f, napas = sinf(tt * 2.1f);
  float rel = batas((tAng - ang) * 1.2f, -12, 12);

  // bentuk dasar ekspresi (halus)
  const Wajah& t = W_EKS[eks];
  float* a = (float*)&wj; const float* b = (const float*)&t;
  for (int i = 0; i < 10; i++) a[i] += (b[i] - a[i]) * (marah ? 0.3f : 0.25f);
  sudutN += ((marah ? (getar || kunci ? 10 : 8) : 0) - sudutN) * 0.3f;

  // arah pandang acak saat santai
  if (now > lihatBerikut) {
    lihatBerikut = now + 1100 + random(2200);
    const int8_t L[6][2] = {{-12, 0}, {10, -4}, {0, 0}, {12, 2}, {-8, -5}, {0, 0}};
    int i = random(6); lihatX = L[i][0]; lihatY = L[i][1];
  }
  // target pegas per ekspresi
  pOx.t = 0; pOy.t = 0; pSx.t = 1; pSy.t = 1; pKm.t = pesan ? 1 : 0;
  float gx = 0, gy = 0, pup = 1, symy = 0; int jx = 0, jy = 0; bool wink = false, menguap = false;
  switch (eks) {
    case E_SANTAI:
      pSy.t = 1 + 0.04f * napas;
      if (st == S_SAPU || st == S_REKAM) { pOx.t = arah * 6 + lihatX * 0.4f; pOy.t = lihatY * 0.5f + 0.8f * napas; }
      else { pOx.t = lihatX; pOy.t = lihatY + 0.8f * napas; }
      gx = pOx.t * 0.9f; gy = (pOy.t - 0.8f * napas) * 1.4f;
      if (pesan) { pOx.t = 0; pOy.t = 2; gx = 0; gy = 6; }
      break;
    case E_MELIRIK: pOx.t = rel; gx = rel * 1.1f; break;
    case E_CURIGA: pOx.t = 12 * sinf(ts * 2.4f); pOy.t = -1; gx = pOx.t * 1.1f; symy = 2 * sinf(ts * 6); break;
    case E_KAGET: pup = 0.6f; symy = -3 * fabsf(sinf(ts * 9)) * max(0.0f, 1 - ts); break;
    case E_KANTUK:
      pOy.t = min(6.0f, ts * 3); gy = 4; symy = 2 * sinf(ts * 3);
      menguap = fmodf(ts, 7.0f) > 0.4f && fmodf(ts, 7.0f) < 1.4f;
      break;
    case E_SENANG:
      wink = ts > 0.25f; pOy.t = -6 * fabsf(sinf(ts * 7)) * max(0.0f, 1 - ts / 2.2f) - 1;
      pSy.t = 1 + 0.08f * sinf(ts * 14); symy = ts * 5; gy = 4; break;
    case E_MARAH:
      if (ts > 0.5f) { jx = random(3) - 1; jy = random(3) - 1; pSy.t = 1 + 0.05f * sinf(ts * 18); }
      if (st == S_LACAK || st == S_KUNCI) pOx.t = rel * 0.8f;
      gx = pOx.t * 0.8f; gy = 2; break;
  }
  if (getar) jx = (getarFase++ % 2) ? 2 : -2;
  pGx.t = gx; pGy.t = gy;
  float ox = pOx.step(dt), oy = pOy.step(dt), sx = pSx.step(dt), sy = pSy.step(dt);
  float gxv = pGx.step(dt), gyv = pGy.step(dt), k = batas(pKm.step(dt), 0, 1);

  // kedip: jeda acak 2-6 detik, kadang dua kali
  if (now > kedipBerikut) {
    if (!marah) kedipMulai = now;
    kedipBerikut = now + 2000 + random(4000);
    if (random(5) == 0) kedipBerikut = now + 260;
  }
  float kd = nilaiKedip(now);
  if (eks == E_KANTUK) kd = max(kd, min(0.75f, 0.2f + ts * 0.2f) + 0.1f * sinf(tt * 2.2f));
  float A = wj.a;

  oMata.clearDisplay();
  for (int s = -1; s <= 1; s += 2) {
    float cx = ke(s < 0 ? 36 : 92, 64 + s * 16, k) + ox + jx, cy = ke(wj.cy, 10, k) + oy + jy;
    float w = wj.w * sx * ke(1, 0.42f, k), h = wj.h * sy * ke(1, 0.42f, k);
    float lid = (s < 0 ? wj.lidL : wj.lidR) * ke(1, 0.4f, k);
    float y0 = cy - h / 2, y1 = cy + h / 2;
    if (wink && s > 0) {
      busur(oMata, cx, cy + 4, 14, 200, 340, 5);
    } else {
      oMata.fillRoundRect(cx - w / 2, y0, w, h, (int)max(1.0f, min(7.0f, min(h / 2, w / 2))), SSD1306_WHITE);
      if (lid > 0.5f) oMata.fillRect(cx - w / 2 - 2, y0 - 2, w + 4, lid + 2, SSD1306_BLACK);
      if (A > 0.02f) {
        float x0 = cx - w / 2 - 5, x1 = cx + w / 2 + 5;
        float yt = ke(y0 - 2, 10 + oy + jy, A), yi = ke(y0 - 2, 40 + oy + jy, A);
        if (s < 0) quad(oMata, x0, yt - 8, x1, yt - 8, x1, yi, x0, yt, SSD1306_BLACK);
        else       quad(oMata, x0, yt - 8, x1, yt - 8, x1, yt, x0, yi, SSD1306_BLACK);
        oMata.fillRect(x0, y1 - 7 * A, x1 - x0, 7 * A + 3, SSD1306_BLACK);
      }
      if (A < 0.3f && k < 0.5f) {                      // pupil ikut arah pandangan
        float ps = max(4.0f, 7 * pup), mx = w / 2 - ps / 2 - 4, my = h / 2 - ps / 2 - 4;
        float px = cx + batas(gxv, -mx, mx), py = cy + batas(gyv, -my, my);
        oMata.fillRoundRect(px - ps / 2, py - ps / 2, ps, ps, 2, SSD1306_BLACK);
        oMata.fillRect(px + ps / 2 - 3, py - ps / 2 + 1, 2, 2, SSD1306_WHITE);
      }
      if (kd > 0.01f) {                                 // kelopak atas turun, bawah naik sedikit
        float ya = y0 - 3 + (h * 0.86f + 3) * kd, yb = y1 + 2 - (h * 0.14f + 2) * kd;
        oMata.fillRect(cx - w / 2 - 3, y0 - 6, w + 6, ya - y0 + 6, SSD1306_BLACK);
        oMata.fillRect(cx - w / 2 - 3, yb, w + 6, y1 + 4 - yb, SSD1306_BLACK);
        if (kd > 0.85f) garisTebal(oMata, cx - w / 2 + 2, (ya + yb) / 2, cx + w / 2 - 2, (ya + yb) / 2, 2);
      }
    }
    if (k < 0.6f) {                                     // alis
      float bo = s < 0 ? wj.boL : wj.boR, bi = s < 0 ? wj.biL : wj.biR;
      float th = 5 + 2 * A, boa = ke(bo, 8, A) + oy + jy + 2 * kd, bia = ke(bi, 24, A) + oy + jy + 2 * kd;
      float xo = cx + s * (w / 2 + 3), xi = cx - s * (w / 2 + 1);
      quad(oMata, xo, boa, xi, bia, xi, bia + th, xo, boa + th, SSD1306_WHITE);
    }
  }

  // mulut & simbol
  int mx = ox, my = oy;
  oMata.setTextColor(SSD1306_WHITE);
  if (k < 0.3f && now - eksMulai > 120) switch (eks) {
    case E_SANTAI:  garisTebal(oMata, 58 + mx, 55 + my, 68 + mx, 55 + my, 2); garisTebal(oMata, 68 + mx, 54 + my, 71 + mx, 52 + my, 2); break;
    case E_MELIRIK: garisTebal(oMata, 52 + mx, 56 + my, 62 + mx, 55 + my, 2); break;
    case E_CURIGA:  garisTebal(oMata, 58 + mx, 56 + my, 70 + mx, 54 + my, 2);
                    oMata.setTextSize(2); oMata.setCursor(115, 26 + symy); oMata.print('?'); break;
    case E_KAGET:   { int r = 3 + sy * 2; oMata.drawCircle(64 + mx, 57 + my, r, SSD1306_WHITE); oMata.drawCircle(64 + mx, 57 + my, r - 1, SSD1306_WHITE); }
                    oMata.setTextSize(2); oMata.setCursor(59, symy); oMata.print('!'); break;
    case E_KANTUK:
      if (menguap) { oMata.fillCircle(64 + mx, 55 + my, 6, SSD1306_WHITE); oMata.fillCircle(64 + mx, 55 + my, 3, SSD1306_BLACK); }
      else garisTebal(oMata, 58 + mx, 56 + my, 70 + mx, 56 + my, 2);
      oMata.setTextSize(1); oMata.setCursor(106, 6 + symy); oMata.print('z'); oMata.setCursor(114, max(0.0f, 1 + symy * 1.3f)); oMata.print('Z'); break;
    case E_SENANG:
      for (int y = 53; y <= 60; y++) {
        float dy = (y - 53) / 7.0f; int hw = 10 * sqrtf(max(0.0f, 1 - dy * dy));
        oMata.drawFastHLine(64 - hw + mx, y + my, hw * 2 + 1, SSD1306_WHITE);
      }
      oMata.drawFastHLine(56 + mx, 53 + my, 17, SSD1306_BLACK);
      bintang(oMata, 118, 9, 4 + 3 * fabsf(sinf(symy))); bintang(oMata, 10, 10, 2 + 2 * fabsf(sinf(symy)));
      break;
    case E_MARAH:
      if (A > 0.6f) { uratMarah(oMata, 64 + jx, 10 + jy); tandaGetar(oMata); }
      break;
  }
  sudutBidik(oMata, (int)sudutN);

  // pesan berjalan
  if (k > 0.05f && pesanTeks[0]) {
    int by = ke(64, 24, k);
    float tp = (now - pesanMulai) / 1000.0f - 0.8f;
    int lebar = 118 + lebarPesan();
    int geser = tp > 0 ? (int)(tp * 55) % lebar : 0;
    oMata.setTextSize(2); oMata.setTextWrap(false);
    oMata.setCursor(123 - geser, by + 12); oMata.print(pesanTeks);
    oMata.fillRect(0, by, 4, 40, SSD1306_BLACK); oMata.fillRect(124, by, 4, 40, SSD1306_BLACK);   // potong tepi
    oMata.drawRoundRect(2, by, 124, 38, 6, SSD1306_WHITE);
  }
  if (pesanBaru) { pesanBaru = false; }
  oMata.invertDisplay(cfg.ok && kunci && ((now - eksMulai) / 250) % 2 == 0);
  oMata.display();
}

// ---------------- STATUS ----------------
const char* namaMode() {
  if (manual) return "MANUAL";
  if (!bgSiap) return "REKAM";
  return mode == M_SAPU ? "SAPU" : mode == M_LACAK ? "LACAK" : "JAGA";
}
void teksKanan(Adafruit_SSD1306& o, int y, const String& s, int ukuran = 1) {
  o.setTextSize(ukuran); o.setCursor(128 - s.length() * 6 * ukuran, y); o.print(s);
}
String teksJam() {
  if (!jamTahu()) return "--:--";
  int m = menitHari(); char b[6]; snprintf(b, 6, "%02d:%02d", m / 60, m % 60); return b;
}
String teksSuhu() { return isnan(suhu) ? String("--") : String(suhu, 1) + "C"; }

void kepala(const char* kiri, const String& kanan) {
  oStat.setTextSize(1); oStat.setCursor(0, 0); oStat.print(kiri);
  teksKanan(oStat, 0, kanan); oStat.drawFastHLine(0, 10, 128, SSD1306_WHITE);
}

void halRadar(unsigned long now) {
  kepala(namaMode(), teksSuhu());
  const int cx = 38, cy = 63;
  for (int r : {12, 24, 36}) oStat.drawCircleHelper(cx, cy, r, 0x1 | 0x2, SSD1306_WHITE);
  float a = radians(ang);
  oStat.drawLine(cx, cy, cx + 36 * cosf(a), cy - 36 * sinf(a), SSD1306_WHITE);
  bool aktifT = (st == S_LACAK || st == S_KUNCI);
  int dj = aktifT ? tJarak : jarak;
  if (dj > 0 && dj <= cfg.jM) {
    float aa = radians(aktifT ? tAng : ang), rr = 36.0f * dj / cfg.jM;
    oStat.fillCircle(cx + rr * cosf(aa), cy - rr * sinf(aa), 2, SSD1306_WHITE);
  }
  oStat.setTextSize(1); oStat.setCursor(80, 14); oStat.print("JARAK");
  oStat.setTextSize(2); oStat.setCursor(80, 24); oStat.print(dj > 0 ? String(dj) : String("--"));
  oStat.setTextSize(1); oStat.setCursor(80, 42); oStat.print("SUDUT");
  oStat.setTextSize(2); oStat.setCursor(80, 50); oStat.print((int)lround(aktifT ? tAng : ang));
}

void halInfo() {
  kepala("STATUS", teksJam());
  const char* pir[] = {"AMAN", "GERAK", "SIAP..", "MATI"};
  String bar[5][2] = {
    {"SUHU", teksSuhu()}, {"LEMBAP", isnan(lembap) ? String("--") : String((int)lround(lembap)) + "%"},
    {"PIR", pir[constrain(pirStat, 0, 3)]}, {"DETEKSI", String(jumlah)},
    {"PINTU", pintuBuka ? "TERBUKA" : "TERTUTUP"}};
  oStat.setTextSize(1);
  for (int i = 0; i < 5; i++) { oStat.setCursor(0, 13 + i * 10); oStat.print(bar[i][0]); teksKanan(oStat, 13 + i * 10, bar[i][1]); }
}

void halPenyusup(unsigned long now) {
  bool balik = (now / 300) % 2;          // berkedip
  if (balik) oStat.fillRect(0, 0, 128, 64, SSD1306_WHITE);
  oStat.setTextColor(balik ? SSD1306_BLACK : SSD1306_WHITE);
  oStat.setTextSize(2); oStat.setCursor(10, 6); oStat.print("PENYUSUP!");
  oStat.setTextSize(1); oStat.setCursor(40, 28); oStat.print("TERKUNCI");
  String s = String(tJarak > 0 ? tJarak : jarak) + "cm " + String((int)lround(tAng));
  oStat.setTextSize(2); oStat.setCursor(max(0, 64 - (int)s.length() * 6), 44); oStat.print(s);
  oStat.setTextColor(SSD1306_WHITE);
}

void halPintu() {
  oStat.drawRect(2, 2, 124, 60, SSD1306_WHITE);
  oStat.drawRect(14, 14, 21, 39, SSD1306_WHITE);
  oStat.drawLine(34, 14, 46, 20, SSD1306_WHITE); oStat.drawLine(46, 20, 46, 48, SSD1306_WHITE);
  oStat.drawLine(46, 48, 34, 52, SSD1306_WHITE);
  oStat.setTextSize(2); oStat.setCursor(56, 12); oStat.print("PINTU");
  oStat.setCursor(52, 30); oStat.print("DIBUKA");
  oStat.setTextSize(1); oStat.setCursor(72, 50); oStat.print(teksJam());
}

void gambarStatus(unsigned long now) {
  oStat.clearDisplay(); oStat.setTextColor(SSD1306_WHITE);
  if (now - nyalaPada < 2500) {
    oStat.setTextSize(2); oStat.setCursor(4, 14); oStat.print("RADAR");
    oStat.setCursor(4, 34); oStat.print("FAIRUZ");
    oStat.setTextSize(1); oStat.setCursor(92, 54); oStat.print("v" VERSI);
  }
  else if (now < alarmSampai || st == S_KUNCI || (st == S_LACAK && mode == M_JAGA)) halPenyusup(now);
  else if (pintuBuka && now - pintuT < 5000) halPintu();
  else if ((now / 5000) % 2 == 0) halRadar(now);
  else halInfo();
  oStat.display();
}

// ---------------- tugas layar (inti 0) ----------------
void tugasLayar(void*) {
  unsigned long tStat = 0;
  for (;;) {
    unsigned long now = millis();
    if (adaMata) {
      static int obLama = -1; static bool omLama = true;
      if (cfg.om != omLama) {                              // layar mata dinyalakan/dimatikan dari web
        omLama = cfg.om; oMata.invertDisplay(false);
        oMata.ssd1306_command(cfg.om ? SSD1306_DISPLAYON : SSD1306_DISPLAYOFF);
      }
      if (cfg.ob != obLama) {                              // kecerahan
        obLama = cfg.ob; oMata.ssd1306_command(SSD1306_SETCONTRAST); oMata.ssd1306_command((uint8_t)map(cfg.ob, 5, 100, 1, 255));
      }
      if (cfg.om) gambarMata(now);                        // ~30 fps
      else {                                               // tetap hitung ekspresi supaya web tetap tahu
        bool g, k; eksNow = pilihEkspresi(now, g, k); eksFlag = g ? 1 : k ? 2 : 0;
      }
    }
    if (adaStat && now - tStat >= 120) { tStat = now; gambarStatus(now); }   // ~8 fps
    vTaskDelay(pdMS_TO_TICKS(adaMata ? 33 : 60));
  }
}

void mulaiOled() {
  nyalaPada = millis();
  Wire.begin(PIN_SDA_MATA, PIN_SCL_MATA);
  Wire1.begin(PIN_SDA_STAT, PIN_SCL_STAT);
  uint8_t aM = cariOled(Wire), aS = cariOled(Wire1);
  if (aM) adaMata = oMata.begin(SSD1306_SWITCHCAPVCC, aM);
  if (aS) adaStat = oStat.begin(SSD1306_SWITCHCAPVCC, aS);
  Serial.printf("OLED mata  : %s\n", adaMata ? "terpasang" : "tidak ditemukan (SDA 21, SCL 22)");
  Serial.printf("OLED status: %s\n", adaStat ? "terpasang" : "tidak ditemukan (SDA 18, SCL 23)");
  if (adaMata || adaStat) xTaskCreatePinnedToCore(tugasLayar, "layar", 4096, NULL, 1, NULL, 0);
}

#include "fitur.h"   // 7 fitur tambahan
