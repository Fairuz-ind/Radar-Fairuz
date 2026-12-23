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

// mencari alamat OLED (0x3C atau 0x3D) di satu jalur I2C
uint8_t cariOled(TwoWire& w) {
  for (uint8_t a : {0x3C, 0x3D}) { w.beginTransmission(a); if (w.endTransmission() == 0) return a; }
  return 0;
}

// ---------------- MATA ----------------
struct Ekspresi { float dx, dy, w, h, kelopak, marah, senang; };
Ekspresi skr = {0, 0, 36, 40, 0, 0, 0};
float dekati(float a, float b, float k) { return a + (b - a) * k; }

unsigned long kedipMulai = 0, kedipBerikut = 2500, lirikBerikut = 0;
float lirikX = 0, lirikY = 0;

Ekspresi targetEkspresi(unsigned long now) {
  Ekspresi e = {0, 0, 36, 40, 0, 0, 0};
  bool aktifT = (st == S_LACAK || st == S_KUNCI);
  float rel = constrain((tAng - ang) * 1.6f, -18.0f, 18.0f);   // arah target dari kepala

  if (now - nyalaPada < 2500) { e.senang = 1; return e; }        // senang baru menyala
  if (now < alarmSampai || st == S_KUNCI || (st == S_LACAK && mode == M_JAGA)) {
    e.marah = 18; e.w = 38; e.dx = aktifT ? rel : 0; return e;   // PENYUSUP: marah
  }
  if (pintuBuka && now - pintuT < 3000) { e.w = 40; e.h = 48; return e; }   // kaget: pintu
  switch (st) {
    case S_LACAK:  e.dx = rel; e.w = 32; break;                  // melirik ke target
    case S_SAPU:
    case S_REKAM:  e.dx = arah * 12; e.dy = -2; e.w = 34; break; // ikut arah sapuan
    case S_CARI:   e.dx = sinf(now / 450.0f) * 14; e.w = 34; break;
    case S_DIAM:   e.kelopak = 18; e.dx = lirikX * 0.5f; break;  // waspada, setengah tertutup
    case S_MANUAL: e.dx = constrain((manAng - ang) * 1.6f, -18.0f, 18.0f) + lirikX; e.dy = lirikY; break;
  }
  if (st != S_CARI && st != S_LACAK && st != S_MANUAL) { e.dx += lirikX * 0.4f; e.dy += lirikY; }
  return e;
}

void gambarSatuMata(float cx, float cy, const Ekspresi& e, float h, int sisi) {
  int w = (int)e.w, hh = max(2, (int)h);
  int x0 = (int)(cx - w / 2.0f), y0 = (int)(cy - hh / 2.0f), x1 = x0 + w, y1 = y0 + hh;
  int r = min(10, min(w, hh) / 2);
  oMata.fillRoundRect(x0, y0, w, hh, r, SSD1306_WHITE);
  if (e.kelopak > 0.5f) oMata.fillRect(x0 - 2, y0 - 2, w + 4, (int)e.kelopak + 2, SSD1306_BLACK);
  if (e.marah > 0.5f) {                               // alis menukik ke arah hidung
    int m = (int)e.marah;
    if (sisi < 0) oMata.fillTriangle(x0 - 2, y0 - 2, x1 + 2, y0 - 2, x1 + 2, y0 + m, SSD1306_BLACK);
    else          oMata.fillTriangle(x0 - 2, y0 - 2, x1 + 2, y0 - 2, x0 - 2, y0 + m, SSD1306_BLACK);
  }
  if (e.senang > 0.05f) {                             // mata senang: bawahnya melengkung ^^
    int rr = w / 2 + 6;
    oMata.fillCircle((int)cx, y1 + rr - (int)(hh * 0.45f * e.senang), rr, SSD1306_BLACK);
  }
}

void gambarMata(unsigned long now) {
  // lirikan kecil acak supaya terlihat hidup
  if (now > lirikBerikut) {
    lirikBerikut = now + 1500 + random(2500);
    lirikX = random(-8, 9); lirikY = random(-3, 4);
    if (random(3) == 0) { lirikX = 0; lirikY = 0; }
  }
  Ekspresi t = targetEkspresi(now);
  const float k = 0.35f;
  skr.dx = dekati(skr.dx, t.dx, k); skr.dy = dekati(skr.dy, t.dy, k);
  skr.w = dekati(skr.w, t.w, k);    skr.h = dekati(skr.h, t.h, k);
  skr.kelopak = dekati(skr.kelopak, t.kelopak, k);
  skr.marah = dekati(skr.marah, t.marah, k);
  skr.senang = dekati(skr.senang, t.senang, k);

  // kedip: tiap 2-6 detik, cepat saat marah tidak berkedip
  float tinggi = skr.h;
  if (now > kedipBerikut && t.marah < 1) { kedipMulai = now; kedipBerikut = now + 2000 + random(4000); if (random(5) == 0) kedipBerikut = now + 350; }
  unsigned long dk = now - kedipMulai;
  if (dk < 160) tinggi = skr.h * (dk < 80 ? 1 - dk / 80.0f : (dk - 80) / 80.0f) + 2;

  oMata.clearDisplay();
  gambarSatuMata(38 + skr.dx, 32 + skr.dy, skr, tinggi, -1);
  gambarSatuMata(90 + skr.dx, 32 + skr.dy, skr, tinggi, 1);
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
    if (adaMata) gambarMata(now);                         // ~30 fps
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
