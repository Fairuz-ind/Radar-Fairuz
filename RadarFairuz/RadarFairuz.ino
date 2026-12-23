/*
  ==========================================================
   RADAR FAIRUZ v2.0  -  ESP32  (tampilan Liquid Glass)
   Fairuz Enterprise | _fyruz1
  ==========================================================
   Mode   : SAPU (menyapu), LACAK (ikuti objek bergerak),
            JAGA (diam, bangun saat PIR mendeteksi orang), MANUAL
   Baru v2: tampilan liquid glass, peta ruangan, zona pintu & zona
            diabaikan, deteksi pintu dibuka, riwayat 24 jam,
            jadwal jaga otomatis, buzzer senyap, simpan otomatis.
   Kendali: HP (http://radar.fairuz) + remot IR
   Semua pengaturan diatur dari HP dan tersimpan di ESP32.

   Library (Library Manager):
   - ESP32Servo          oleh Kevin Harrington
   - WebSockets          oleh Markus Sattler
   - IRremote            oleh Armin Joachimsmeyer (versi 4.4 ke atas)
   Bawaan ESP32: WiFi, WebServer, DNSServer, ESPmDNS, Preferences
   DHT11 dibaca langsung tanpa library.
  ==========================================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <ESP32Servo.h>
#include <IRremote.hpp>
#include <esp_system.h>
#include "tipe.h"
#include "halaman.h"

#define VERSI "3.4"

// ================== PIN (rangkaian terpasang, jangan diubah) ==================
const int PIN_TRIG   = 13;
const int PIN_ECHO   = 34;   // lewat pembagi tegangan R1-R2
const int PIN_SERVO  = 12;
const int PIN_MERAH  = 25;
const int PIN_KUNING = 26;
const int PIN_HIJAU  = 27;
const int PIN_BUZZER = 14;   // modul low level trigger
const int PIN_PIR    = 33;
const int PIN_LASER  = 4;
const int PIN_DHT    = 32;
const int PIN_IR     = 19;

const unsigned long PEMANASAN_PIR = 60000;  // PIR butuh +-1 menit setelah menyala
const IPAddress IP_AP(192, 168, 4, 1);

// ================== PENGATURAN (semua bisa diubah dari HP) ==================
struct Cfg {
  int ver;
  int jB, jW, jM, kp, ks, ka, lk;        // deteksi
  int sMin, sMax, sp, jd, of, bl;        // servo
  int lg, ki, wh, bt, wd, ab;            // lacak
  int pa, cm, pr, aj;                    // jaga / PIR
  int la, bz, al, lz, sh, br;            // lampu & suara
  int ia, dh;                            // remot IR, DHT
  int ir[21];                            // kode tombol remot untuk 21 aksi
  // ---- baru di v2 ----
  int zp, zpA, zpB, zpD;                 // zona pintu: aktif, sudut awal, sudut akhir, perubahan jarak (cm)
  int zi, ziA, ziB;                      // zona diabaikan: aktif, sudut awal, sudut akhir
  int jo, j1, j2;                        // jadwal jaga otomatis: aktif, mulai & selesai (menit dari 00:00)
  int sy;                                // buzzer senyap (hanya peringatan di HP)
  // ---- baru di v2.3 ----
  int om, ob, ot, ok;                    // mata OLED: nyala, kecerahan (%), detik sebelum mengantuk, kedip saat mengunci
  // ---- baru di v2.4 ----
  int bj;                                // jenis buzzer: 0 aktif, 1 pasif (bisa nada & melodi)
  // ---- baru di v2.9 ----
  int rs, rp;                            // rekam peta: sampel per sudut, jumlah putaran (1-2)
  // ---- baru di v3.3 ----
  int tb, sj, hr, pm;                    // fitur: hitung mundur Tahun Baru, sapaan sesuai jam, mode horor, mode pameran
};
const int CFG_VER = 9;
const size_t CFG_V8_LEN = offsetof(Cfg, tb);   // ukuran pengaturan versi 2.9-3.2
const size_t CFG_V7_LEN = offsetof(Cfg, rs);   // ukuran pengaturan versi 2.4-2.8
const size_t CFG_V6_LEN = offsetof(Cfg, bj);   // ukuran pengaturan versi 2.3
const size_t CFG_V5_LEN = offsetof(Cfg, om);   // ukuran pengaturan versi 2.0-2.2
const size_t CFG_V4_LEN = offsetof(Cfg, zp);   // ukuran pengaturan versi 1.0
Cfg cfg;
String sSsid, sPass, sHost;      // yang tersimpan
String runSsid, runPass, runHost; // yang sedang dipakai

// Kode bawaan remot 21 tombol (NEC)
const int IR_BAWAAN[21] = {0x45,0x46,0x47,0x44,0x40,0x43,0x07,0x15,0x09,0x19,0x0D,
                           0x16,0x0C,0x18,0x5E,0x08,0x1C,0x5A,0x42,0x52,0x4A};

struct Opt { const char* k; int* p; int mn, mx; };
Opt opts[] = {
  {"jB",&cfg.jB,5,150}, {"jW",&cfg.jW,10,250}, {"jM",&cfg.jM,30,400}, {"kp",&cfg.kp,5,80},
  {"ks",&cfg.ks,0,1}, {"ka",&cfg.ka,0,1}, {"lk",&cfg.lk,5,100},
  {"sMin",&cfg.sMin,0,90}, {"sMax",&cfg.sMax,90,180}, {"sp",&cfg.sp,1,6}, {"jd",&cfg.jd,10,120},
  {"of",&cfg.of,-20,20}, {"bl",&cfg.bl,0,1},
  {"lg",&cfg.lg,3,20}, {"ki",&cfg.ki,1,8}, {"wh",&cfg.wh,5,50}, {"bt",&cfg.bt,0,120},
  {"wd",&cfg.wd,0,60}, {"ab",&cfg.ab,0,10},
  {"pa",&cfg.pa,0,1}, {"cm",&cfg.cm,3,60}, {"pr",&cfg.pr,0,180}, {"aj",&cfg.aj,0,1},
  {"la",&cfg.la,0,1}, {"bz",&cfg.bz,0,2}, {"al",&cfg.al,0,1}, {"lz",&cfg.lz,0,2},
  {"sh",&cfg.sh,0,1}, {"br",&cfg.br,0,1},
  {"ia",&cfg.ia,0,1}, {"dh",&cfg.dh,0,1},
  {"zp",&cfg.zp,0,1}, {"zpA",&cfg.zpA,0,90}, {"zpB",&cfg.zpB,0,90}, {"zpD",&cfg.zpD,10,150},
  {"zi",&cfg.zi,0,1}, {"ziA",&cfg.ziA,90,180}, {"ziB",&cfg.ziB,90,180},
  {"jo",&cfg.jo,0,1}, {"j1",&cfg.j1,0,1439}, {"j2",&cfg.j2,0,1439}, {"sy",&cfg.sy,0,1},
  {"om",&cfg.om,0,1}, {"ob",&cfg.ob,5,100}, {"ot",&cfg.ot,5,600}, {"ok",&cfg.ok,0,1}, {"bj",&cfg.bj,0,1}, {"rs",&cfg.rs,3,15}, {"rp",&cfg.rp,1,2},
  {"tb",&cfg.tb,0,1}, {"sj",&cfg.sj,0,1}, {"hr",&cfg.hr,0,1}, {"pm",&cfg.pm,0,1},
};
const int N_OPT = sizeof(opts) / sizeof(opts[0]);

void bawaanV2() {
  cfg.zp = 1; cfg.zpA = 0; cfg.zpB = 25; cfg.zpD = 40;
  cfg.zi = 0; cfg.ziA = 150; cfg.ziB = 180;
  cfg.jo = 0; cfg.j1 = 22 * 60; cfg.j2 = 5 * 60 + 30; cfg.sy = 0;
}
void bawaanV23() { cfg.om = 1; cfg.ob = 70; cfg.ot = 30; cfg.ok = 1; cfg.bj = 0; cfg.rs = 9; cfg.rp = 2; cfg.tb = 1; cfg.sj = 1; cfg.hr = 0; cfg.pm = 0; }

void bawaanCfg() {
  cfg.ver = CFG_VER;
  cfg.jB = 30; cfg.jW = 60; cfg.jM = 200; cfg.kp = 15; cfg.ks = 1; cfg.ka = 0; cfg.lk = 20;
  cfg.sMin = 15; cfg.sMax = 165; cfg.sp = 2; cfg.jd = 30; cfg.of = 0; cfg.bl = 0;
  cfg.lg = 8; cfg.ki = 3; cfg.wh = 15; cfg.bt = 30; cfg.wd = 10; cfg.ab = 3;
  cfg.pa = 1; cfg.cm = 10; cfg.pr = 90; cfg.aj = 1;
  cfg.la = 1; cfg.bz = 1; cfg.al = 1; cfg.lz = 0; cfg.sh = 1; cfg.br = 1;
  cfg.ia = 1; cfg.dh = 1;
  for (int i = 0; i < 21; i++) cfg.ir[i] = IR_BAWAAN[i];
  bawaanV2();
  bawaanV23();
}

// ================== OBJEK ==================
Servo servo;
WebServer server(80);
WebSocketsServer ws(81);
DNSServer dns;
Preferences prefs;

// ================== STATUS ==================
Mode mode = M_SAPU;
St st = S_REKAM;
bool manual = false;
int manAng = 90;

float ang = 90;
int arah = 1;
int jarak = -1;
unsigned long tAksi = 0;

int16_t bg[181];          // peta latar: -2 = belum tahu, -1 = kosong, >0 = jarak (cm)
uint8_t bgMiss[181], bgHit[181];
// rekam peta teliti
int rekBuf[15], rekA[181];
uint8_t rekK[181], rekN = 0, rekPass = 0, rekFase = 0;
int rekPersen = -1;                   // kemajuan rekam (0-100), -1 = tidak merekam
bool bgSiap = false;

unsigned long kunciMulai = 0, abaikanSampai = 0, cariMulai = 0;
float tAng = 90; int tJarak = -1;
unsigned long lacakMulai = 0, terakhirLihat = 0, refT = 0;
float refA = 0; int refJ = 0;
int fase = 0; bool hit[3] = {false, false, false};
int jumlah = 0;

bool laserPaksa = false, bisu = false, laserNyala = false;
unsigned long bipSampai = 0, alarmSampai = 0, kilatLaser = 0, restartPada = 0;
int ajari = -1;

int pirStat = 3;  // 0 aman, 1 gerak, 2 pemanasan, 3 nonaktif
bool pirLama = false;
unsigned long pirLogT = 0;

volatile bool hpPutus = false;   // ada HP yang keluar dari WiFi
unsigned long simpanPada = 0;      // simpan otomatis beberapa detik setelah pengaturan diubah
unsigned long senangSampai = 0;    // mata OLED tersenyum saat HP tersambung
uint8_t videoBuf[1024];            // satu bingkai video 128x64 (format halaman SSD1306) dari HP
volatile unsigned long videoT = 0; // kapan bingkai terakhir datang
volatile bool videoBaru = false;
volatile int eksNow = 5, eksFlag = 0;   // ekspresi mata saat ini (dikirim ke web)
int paksaEks = -1;                 // ekspresi pilihan dari web ("coba ekspresi")
unsigned long paksaSampai = 0;
void tampilPesan(const String& s);   // di oled.h: pesan berjalan di layar mata
// fitur tambahan (isinya di fitur.h)
extern bool ikutAktif; extern int laguMain; extern unsigned long retasMulai; extern volatile int fiturLayar;
int laguFrek(unsigned long now); void mainLagu(int i); void urusTangan(unsigned long now); void setIkut(bool on);
int laguFrekTerakhir = 0;
extern char judulBuat[]; void terimaLaguku(const String& a); void muatLaguku();

// ================== BUZZER PASIF: NADA & MELODI ==================
// {frekuensi awal, frekuensi akhir, lama ms}; frekuensi 0 = jeda; ms 0 = selesai
// gaya robot: nada meluncur naik-turun supaya terdengar "berbicara"
const Nada MEL_NYALA[]  = {{400,2000,220},{0,0,40},{1047,1047,70},{1319,1319,70},{1568,1568,70},{2093,2093,90},{2093,3200,120},{0,0,0}};
const Nada MEL_SENANG[] = {{1500,2600,60},{0,0,35},{2600,1800,60},{0,0,35},{1800,3300,130},{0,0,0}};      // bi-bu-biip!
const Nada MEL_CURIGA[] = {{620,700,170},{0,0,50},{700,1400,240},{0,0,0}};                                  // hmm... hm?
const Nada MEL_KAGET[]  = {{900,3600,110},{0,0,30},{3600,3600,50},{0,0,30},{3600,3600,70},{0,0,0}};         // fwiip!
const Nada MEL_PINTU[]  = {{1319,1319,180},{0,0,40},{1047,1047,180},{0,0,40},{1568,1568,320},{0,0,0}};      // bel 3 nada
const Nada MEL_KANTUK[] = {{1300,420,650},{0,0,120},{520,300,450},{0,0,0}};                                 // huaaam
const Nada MEL_MARAH[]  = {{190,170,220},{0,0,40},{1400,3000,150},{3000,1400,150},{1400,3000,150},{3000,1400,150},
                           {1400,3000,150},{3000,1400,150},{1400,3000,150},{3000,1400,150},{0,0,0}};          // grrr + sirene
const Nada MEL_PESAN[]  = {{2093,2093,70},{0,0,30},{2637,2637,70},{0,0,30},{3136,3520,140},{0,0,0}};      // pesan masuk
const Nada MEL_HOROR[]  = {{220,180,420},{0,0,90},{233,196,520},{0,0,80},{150,110,800},{0,0,0}};      // suara horor
const Nada MEL_RETAS[]  = {{3200,3200,40},{0,0,25},{1800,1800,40},{0,0,25},{2600,2600,40},{0,0,25},{900,4000,250},{0,0,60},{4000,400,500},{0,0,0}};
const Nada MEL_KUNCI[]  = {{3000,3000,45},{0,0,30},{2200,2200,45},{0,0,30},{3000,3000,45},{0,0,30},{2200,2200,45},{0,0,30},
                           {3000,3000,45},{0,0,30},{2200,2200,45},{0,0,30},{3000,3000,45},{0,0,30},{2200,2200,45},{0,0,0}};
const Nada* melodi = nullptr;
int melI = 0;
unsigned long melT = 0, melMulai = 0;
ESP32PWM nadaPwm;
bool nadaNempel = false;
int nadaF = -1;
bool bolehBunyi();
void mainkan(const Nada* m) { if (cfg.bj && bolehBunyi()) { melodi = m; melI = 0; melT = 0; } }
void nada(int f) {                        // f = 0 -> diam
  if (!nadaNempel) { nadaPwm.attachPin(PIN_BUZZER, 2000, 10); nadaNempel = true; nadaF = -1; }
  if (f == nadaF || (f > 0 && nadaF > 0 && abs(f - nadaF) < 8)) return;   // hemat: abaikan beda frekuensi kecil
  nadaF = f;
  if (f > 0) nadaPwm.writeTone(f);
  else nadaPwm.write(cfg.al ? 1023 : 0);  // diam: tahan di level "mati" (HIGH untuk modul low-trigger)
}
void lepasNada() {                        // kembali ke buzzer aktif
  if (!nadaNempel) return;
  nadaPwm.detachPin(PIN_BUZZER); nadaNempel = false;
  pinMode(PIN_BUZZER, OUTPUT); digitalWrite(PIN_BUZZER, cfg.al ? HIGH : LOW);
}
void bunyiPasif(unsigned long now, bool b, int dj) {
  if (!bolehBunyi()) { melodi = nullptr; nada(0); return; }
  if (melodi) {
    if (now >= melT) {                    // nada berikutnya
      if (melodi[melI].ms == 0) melodi = nullptr;
      else { melMulai = now; melT = now + melodi[melI].ms; melI++; }
    }
    if (melodi) {
      const Nada& n = melodi[melI - 1];
      float t = constrain((now - melMulai) / (float)n.ms, 0.0f, 1.0f);
      nada(n.f1 == 0 ? 0 : (int)(n.f1 + ((int)n.f2 - (int)n.f1) * t));   // nada meluncur
      return;
    }
  }
  if (now < alarmSampai) {                // sirene cepat "wiu-wiu"
    float ph = ((alarmSampai - now) % 300) / 300.0f;
    nada(1400 + (int)(1600 * (ph < 0.5f ? ph * 2 : (1 - ph) * 2)));
    return;
  }
  if (now < bipSampai) { nada(3800); return; }   // bip / tik tombol
  if (b) {                                // makin dekat, makin tinggi
    int jb = max(cfg.jB, 2);
    nada(map(constrain(dj > 0 ? dj : jb, 1, jb), 1, jb, 3500, 1800));
  } else nada(0);
}

// jam: diambil dari HP setiap kali tersambung (ESP32 tidak punya jam sendiri)
long jamDasar = -1;                // detik lokal saat millis() = 0
bool jamTahu() { return jamDasar >= 0; }
long detikSekarang() { return jamDasar + (long)(millis() / 1000); }
int menitHari() { return (int)((detikSekarang() % 86400L) / 60); }
int jamKe() { return menitHari() / 60; }
long hariKe() { return detikSekarang() / 86400L; }

// riwayat 24 jam
uint16_t jamCnt[24];
int16_t jamSuhu[24];
long hariRiwayat = -1;
bool riwayatBerubah = false;

// zona pintu
int16_t refPintu[91];              // jarak normal di zona pintu (direkam bersama peta latar)
bool pintuBuka = false;
uint8_t pintuHit = 0, pintuOk = 0;
unsigned long pintuT = 0;

// jadwal
bool dalamJadwal = false;
float suhu = NAN, lembap = NAN;
unsigned long dhtT = 0, tKirim = 0;

// ================== LOG ==================
Log logs[30];
int logN = 0, logHead = 0;

String esc(const String& s) {
  String o; o.reserve(s.length() + 4);
  for (unsigned i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') o += '\\';
    if ((uint8_t)c >= 32) o += c;
  }
  return o;
}

String logJson(const Log& L) {
  return String("{\"t\":\"log\",\"k\":\"") + L.k + "\",\"m\":\"" + esc(L.m) +
         "\",\"ago\":" + String((millis() - L.t) / 1000) + "}";
}

void tambahLog(const char* k, const String& m) {
  Log& L = logs[logHead];
  L.t = millis();
  strlcpy(L.k, k, sizeof(L.k));
  strlcpy(L.m, m.c_str(), sizeof(L.m));
  logHead = (logHead + 1) % 30;
  if (logN < 30) logN++;
  String j = logJson(L);
  ws.broadcastTXT(j);
  Serial.printf("[%s] %s\n", k, m.c_str());
}

// ================== SIMPAN / MUAT ==================
void muat() {
  bawaanCfg();
  sSsid = "RADAR-FAIRUZ"; sPass = "fairuz123"; sHost = "radar.fairuz";
  prefs.begin("radar", true);
  size_t n = prefs.getBytesLength("cfg");
  if (n == sizeof(Cfg)) {
    Cfg t;
    prefs.getBytes("cfg", &t, sizeof(t));
    if (t.ver == CFG_VER) cfg = t;
  } else if (n == CFG_V4_LEN) {          // pengaturan dari versi 1.0: dipakai lagi, ditambah yang baru
    Cfg t;
    prefs.getBytes("cfg", &t, CFG_V4_LEN);
    if (t.ver == 4) { memcpy(&cfg, &t, CFG_V4_LEN); cfg.ver = CFG_VER; bawaanV2(); bawaanV23(); }
  } else if (n == CFG_V5_LEN) {          // pengaturan dari versi 2.0-2.2
    Cfg t;
    prefs.getBytes("cfg", &t, CFG_V5_LEN);
    if (t.ver == 5) { memcpy(&cfg, &t, CFG_V5_LEN); cfg.ver = CFG_VER; bawaanV23(); }
  } else if (n == CFG_V6_LEN) {          // pengaturan dari versi 2.3
    Cfg t;
    prefs.getBytes("cfg", &t, CFG_V6_LEN);
    if (t.ver == 6) { memcpy(&cfg, &t, CFG_V6_LEN); cfg.ver = CFG_VER; cfg.bj = 0; cfg.rs = 9; cfg.rp = 2; }
  } else if (n == CFG_V7_LEN) {          // pengaturan dari versi 2.4-2.8
    Cfg t;
    prefs.getBytes("cfg", &t, CFG_V7_LEN);
    if (t.ver == 7) { memcpy(&cfg, &t, CFG_V7_LEN); cfg.ver = CFG_VER; cfg.rs = 9; cfg.rp = 2; cfg.tb = 1; cfg.sj = 1; cfg.hr = 0; cfg.pm = 0; }
  } else if (n == CFG_V8_LEN) {          // pengaturan dari versi 2.9-3.2
    Cfg t;
    prefs.getBytes("cfg", &t, CFG_V8_LEN);
    if (t.ver == 8) { memcpy(&cfg, &t, CFG_V8_LEN); cfg.ver = CFG_VER; cfg.tb = 1; cfg.sj = 1; cfg.hr = 0; cfg.pm = 0; }
  }
  sSsid = prefs.getString("ssid", sSsid);
  sPass = prefs.getString("pass", sPass);
  sHost = prefs.getString("host", sHost);
  prefs.end();
}

void simpan() {
  prefs.begin("radar", false);
  prefs.putBytes("cfg", &cfg, sizeof(cfg));
  prefs.putString("ssid", sSsid);
  prefs.putString("pass", sPass);
  prefs.putString("host", sHost);
  prefs.end();
}

String labelHost() {
  String l = runHost;
  int t = l.indexOf('.');
  if (t > 0) l = l.substring(0, t);
  return l.length() ? l : String("radar");
}

String jsonCfg() {
  String s = "{\"t\":\"cfg\",\"v\":{";
  for (int i = 0; i < N_OPT; i++) {
    if (i) s += ',';
    s += '"'; s += opts[i].k; s += "\":"; s += *opts[i].p;
  }
  s += "},\"ir\":[";
  for (int i = 0; i < 21; i++) { if (i) s += ','; s += cfg.ir[i]; }
  bool rst = (sSsid != runSsid) || (sPass != runPass) || (sHost != runHost);
  s += "],\"ssid\":\"" + esc(sSsid) + "\",\"pass\":\"" + esc(sPass) + "\",\"host\":\"" + esc(sHost) +
       "\",\"ip\":\"" + WiFi.softAPIP().toString() + "\",\"ver\":\"" VERSI "\",\"aj\":" + ajari +
       ",\"rst\":" + (rst ? "true" : "false") + ",\"jk\":" + (jamTahu() ? "true" : "false") + ",\"lj\":\"" + esc(judulBuat) + "\"}";
  return s;
}

void kirimCfg() { String c = jsonCfg(); ws.broadcastTXT(c); }

// ================== ALAT BANTU ==================
int idx(float a) { return constrain((int)lround(a), 0, 180); }

void tulisServo(float a) {
  int x = cfg.bl ? 180 - (int)lround(a) : (int)lround(a);
  servo.write(constrain(x + cfg.of, 0, 180));
}

bool bolehBunyi() { return cfg.bz && !bisu && !cfg.sy; }
void bip(int ms) { if (bolehBunyi()) bipSampai = millis() + ms; }
void alarm() { if (bolehBunyi()) alarmSampai = millis() + 900; mainkan(MEL_MARAH); }

int ukur() {
  digitalWrite(PIN_TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  unsigned long batas = (unsigned long)cfg.jM * 60 + 600;
  long dur = pulseIn(PIN_ECHO, HIGH, batas);
  if (dur == 0) return -1;
  // kecepatan suara (cm/us), dikoreksi suhu bila DHT11 aktif
  float v = (cfg.ks && !isnan(suhu)) ? (331.3f + 0.606f * suhu) / 10000.0f : 0.0343f;
  int cm = (int)(dur * v / 2.0f);
  if (cm < 2 || cm > cfg.jM) return -1;
  return cm;
}

// ukur 3 kali, ambil nilai tengah (median): buang pantulan nyasar
int ukurStabil() {
  int v[3]; int n = 0;
  for (int k = 0; k < 3; k++) { int d = ukur(); if (d > 0) v[n++] = d; delay(6); }
  if (n == 0) return -1;
  if (n == 1) return v[0];
  if (n == 2) return (v[0] + v[1]) / 2;
  int a = v[0], b = v[1], c = v[2];
  return max(min(a, b), min(max(a, b), c));
}

int bgAt(int i) {
  if (bg[i] != -2) return bg[i];
  for (int j = 1; j <= 4; j++) {
    if (i - j >= 0 && bg[i - j] != -2) return bg[i - j];
    if (i + j <= 180 && bg[i + j] != -2) return bg[i + j];
  }
  return -2;
}

// apakah jarak d di sudut i berbeda dari peta latar (= objek baru / bergerak)
bool diZonaAbaikan(int i) {
  if (!cfg.zi) return false;
  int a = min(cfg.ziA, cfg.ziB), b = max(cfg.ziA, cfg.ziB);
  return i >= a && i <= b;
}

bool beda(int i, int d) {
  if (diZonaAbaikan(i)) return false;
  if (d < 0 || d > cfg.jM) return false;
  int b = bgAt(i);
  if (b == -2) return false;
  if (b == -1) return true;
  return (b - d) >= cfg.kp;
}

void belajar(float a, int d) {
  int i = idx(a);
  if (d > 0) {
    bgMiss[i] = 0;
    if (bg[i] <= 0) bg[i] = d;
    else if (abs(d - bg[i]) <= max(8, bg[i] * 8 / 100)) bg[i] = (bg[i] * 7 + d) / 8;   // hanya bacaan yang cocok, pelan-pelan

  } else if (++bgMiss[i] >= 8) {         // butuh banyak kali kosong berturut-turut
    bgMiss[i] = 8;
    bg[i] = -1;
  }
}

void serap(float a, int d) {
  for (int j = -cfg.lg; j <= cfg.lg; j++) { int i = idx(a + j); bg[i] = d; bgHit[i] = 0; }
}

void langkah() {
  ang += arah * cfg.sp;
  if (ang >= cfg.sMax) { ang = cfg.sMax; arah = -1; }
  if (ang <= cfg.sMin) { ang = cfg.sMin; arah = 1; }
  tulisServo(ang);
}

const char* namaMode(int m) { return m == 0 ? "SAPU" : m == 1 ? "LACAK" : "JAGA"; }

// ---------- riwayat 24 jam ----------
void cekHari() {
  if (!jamTahu()) return;
  long h = hariKe();
  if (h != hariRiwayat) {
    for (int i = 0; i < 24; i++) { jamCnt[i] = 0; jamSuhu[i] = -999; }
    hariRiwayat = h; riwayatBerubah = true;
  }
}
void catatKejadian() {
  if (!jamTahu()) return;
  cekHari();
  jamCnt[jamKe()]++;
  riwayatBerubah = true;
}
String jsonRiwayat() {
  String s = "{\"t\":\"hist\",\"jk\":"; s += jamTahu() ? "true" : "false"; s += ",\"c\":[";
  for (int i = 0; i < 24; i++) { if (i) s += ','; s += jamCnt[i]; }
  s += "],\"s\":[";
  for (int i = 0; i < 24; i++) { if (i) s += ','; s += jamSuhu[i]; }
  s += "]}";
  return s;
}
String jsonPeta() {
  String s = "{\"t\":\"map\",\"bg\":[";
  for (int i = 0; i <= 180; i++) { if (i) s += ','; s += bg[i]; }
  s += "]}";
  return s;
}

// ---------- zona pintu ----------
bool diZonaPintu(int i) {
  int a = min(cfg.zpA, cfg.zpB), b = max(cfg.zpA, cfg.zpB);
  return cfg.zp && i >= a && i <= b && i <= 90;
}
void simpanRefPintu() {
  for (int i = 0; i <= 90; i++) refPintu[i] = bg[i];
}
// dipanggil setiap ada hasil ukur: jarak di zona pintu jauh lebih dekat dari biasanya = daun pintu terbuka
void cekPintu(float a, int d, unsigned long now) {
  int i = idx(a);
  if (!bgSiap || !diZonaPintu(i)) return;
  int r = refPintu[i];
  bool dekat = d > 0 && (r == -1 || (r > 0 && r - d >= cfg.zpD));
  if (dekat) {
    pintuOk = 0;
    if (++pintuHit >= 2 && !pintuBuka && now - pintuT > 8000) {
      pintuBuka = true; pintuT = now; catatKejadian();
      tambahLog("DOOR", "Pintu dibuka · " + String(d) + "cm · " + String(i) + "°");
      bip(200); mainkan(MEL_PINTU);
    }
  } else if (d > 0 || r == -1) {
    pintuHit = 0;
    if (pintuBuka && ++pintuOk >= 4) { pintuBuka = false; tambahLog("DOOR", "Pintu tertutup"); }
  }
}

St dasar() {
  if (manual) return S_MANUAL;
  if (!bgSiap) return S_REKAM;
  if (mode == M_SAPU) return S_SAPU;
  if (mode == M_JAGA && cfg.pa) return S_DIAM;
  return S_CARI;
}

void keDiam() { st = S_DIAM; ang = cfg.pr; tulisServo(ang); tAksi = millis() + 300; }

// dari banyak sampel, cari kelompok jarak yang paling sering muncul (paling stabil), ambil nilai tengahnya
int nilaiStabil(int* v, int n, uint8_t& kuat) {
  int ok[15], m = 0;
  for (int i = 0; i < n; i++) if (v[i] > 0) ok[m++] = v[i];
  if (m * 2 < n) { kuat = n - m; return -1; }          // kebanyakan tidak ada pantulan
  for (int i = 1; i < m; i++) { int x = ok[i], j = i - 1; while (j >= 0 && ok[j] > x) { ok[j + 1] = ok[j]; j--; } ok[j + 1] = x; }
  int bestI = 0, bestJ = 0;
  for (int i = 0, j = 0; i < m; i++) {                 // jendela geser: rentang selebar toleransi
    while (ok[i] - ok[j] > max(3, ok[j] * 3 / 100)) j++;
    if (i - j > bestI - bestJ) { bestI = i; bestJ = j; }
  }
  kuat = bestI - bestJ + 1;
  return ok[(bestI + bestJ) / 2];
}
void gabungRekam(int i, int v, uint8_t k) {          // gabungkan putaran pergi & pulang
  int a = rekA[i]; uint8_t ka = rekK[i];
  if (a > 0 && v > 0) bg[i] = abs(a - v) <= max(5, a * 5 / 100) ? (a * ka + v * k) / (ka + k) : (ka >= k ? a : v);
  else bg[i] = a > 0 ? a : (v > 0 ? v : -1);
  bgMiss[i] = 0;
}

void mulaiRekam() {
  for (int i = 0; i <= 180; i++) { bg[i] = -2; bgMiss[i] = 0; bgHit[i] = 0; }
  bgSiap = false;
  manual = false;
  ang = cfg.sMin; arah = 1;
  tulisServo(ang);
  tAksi = millis() + 700;
  rekPass = 0; rekFase = 0; rekN = 0; rekPersen = 0;
  for (int i = 0; i <= 180; i++) { rekA[i] = -1; rekK[i] = 0; }
  st = S_REKAM;
  tambahLog("SYS", "Merekam peta latar...");
}

void setMode(int m) {
  mode = (Mode)constrain(m, 0, 2);
  manual = false;
  if (st == S_REKAM) return;          // selesaikan rekam dulu
  st = dasar();
  if (st == S_DIAM) keDiam();
  tambahLog("SYS", String("Mode ") + namaMode(mode));
}

void setManual(int a) {
  manual = true;
  manAng = constrain(a, 0, 180);
  if (st == S_MANUAL) { ang = manAng; tulisServo(ang); }   // langsung gerak, tidak menunggu giliran
  if (st == S_REKAM) { bgSiap = true; rekPersen = -1;   // rekam dihentikan, peta parsial tetap dipakai
    for (int j = 0; j <= 180; j++) if (bg[j] == -2 && rekA[j] != -1) bg[j] = rekA[j]; }
  st = S_MANUAL;
}

void mulaiLacak(float a, int d) {
  st = S_LACAK;
  tAng = a; tJarak = d;
  lacakMulai = terakhirLihat = refT = millis();
  refA = a; refJ = d;
  fase = 0; hit[0] = hit[2] = false; hit[1] = true;
  jumlah++;
  catatKejadian();
  alarm();
  tambahLog("LOCK", "Target " + String(d) + "cm · " + String((int)a) + "°");
}

void selesaiLacak(const char* alasan) {
  unsigned long now = millis();
  tambahLog("SCAN", String(alasan) + " (" + String((now - lacakMulai) / 1000) + " dtk)");
  abaikanSampai = now + (unsigned long)cfg.ab * 1000;
  if (mode == M_JAGA && cfg.pa) keDiam();
  else st = S_CARI;
}

void tandai() {
  int dj = (st == S_LACAK || st == S_KUNCI) ? tJarak : jarak;
  int aa = (st == S_LACAK || st == S_KUNCI) ? (int)tAng : (int)ang;
  tambahLog("MARK", "Ditandai " + (dj > 0 ? String(dj) + "cm" : String("--")) + " · " + String(aa) + "°");
  bip(120);
  kilatLaser = millis() + 480;
}

void aturNilai(const String& k, int v) {
  for (int i = 0; i < N_OPT; i++) {
    if (k == opts[i].k) { *opts[i].p = constrain(v, opts[i].mn, opts[i].mx); break; }
  }
  if (cfg.jW < cfg.jB) cfg.jW = cfg.jB;
  if (cfg.sMax - cfg.sMin < 20) cfg.sMax = min(180, cfg.sMin + 20);
  if (k == "pa" && mode == M_JAGA && !manual && st != S_REKAM && st != S_LACAK) {
    st = dasar();
    if (st == S_DIAM) keDiam();
  }
  if (k == "pr" && st == S_DIAM) keDiam();
}

void aksi(int i) {
  switch (i) {
    case 0: setMode(M_SAPU); break;
    case 1: setMode(M_LACAK); break;
    case 2: setMode(M_JAGA); break;
    case 3: setManual((manual ? manAng : (int)ang) - 5); break;
    case 4: setManual((manual ? manAng : (int)ang) + 5); break;
    case 5: tandai(); break;
    case 6: aturNilai("jB", cfg.jB - 5); kirimCfg(); break;
    case 7: aturNilai("jB", cfg.jB + 5); kirimCfg(); break;
    case 8: laserPaksa = !laserPaksa; break;
    case 9: mulaiRekam(); break;
    case 10: bisu = !bisu; break;
    default:
      if (i >= 11 && i <= 20) setManual(cfg.sMin + (cfg.sMax - cfg.sMin) * (i - 11) / 9);
  }
}

// ================== PERINTAH DARI HP ==================
void perintah(const String& s) {
  int c = s.indexOf(':');
  String cmd = c < 0 ? s : s.substring(0, c);
  String arg = c < 0 ? "" : s.substring(c + 1);

  if ((cmd == "mode" || cmd == "man") && ikutAktif) setIkut(false);
  if (cmd == "mode") setMode(arg.toInt());
  else if (cmd == "time") {               // jam dari HP: detik waktu lokal
    long t = arg.toInt();
    if (t > 1600000000L) {
      bool baru = !jamTahu();
      jamDasar = t - (long)(millis() / 1000);
      cekHari();
      if (baru) { tambahLog("SYS", "Jam disetel dari HP"); kirimCfg(); }
      String h = jsonRiwayat(); ws.broadcastTXT(h);
    }
  }
  else if (cmd == "peta") { String p = jsonPeta(); ws.broadcastTXT(p); }
  else if (cmd == "hist") { String h = jsonRiwayat(); ws.broadcastTXT(h); }
  else if (cmd == "man") setManual(arg.toInt());
  else if (cmd == "msg") {                 // pesan ke layar mata
    String m = arg.substring(0, 60);
    tampilPesan(m); mainkan(MEL_PESAN); if (!cfg.bj) bip(60);
    String j = String("{\"t\":\"msg\",\"m\":\"") + esc(m) + "\"}"; ws.broadcastTXT(j);
    tambahLog("SYS", "Pesan: " + m.substring(0, 34));
  }
  else if (cmd == "vstop") { videoT = 0; }   // video dihentikan dari HP
  else if (cmd == "retas") { retasMulai = millis(); mainkan(MEL_RETAS); tambahLog("SYS", "Layar diretas! (iseng)"); }
  else if (cmd == "lagu") { int i = arg.toInt(); mainLagu(i); melodi = nullptr; if (i >= 0) tambahLog("SYS", String("Memutar lagu ") + (i + 1)); }
  else if (cmd == "ikut") setIkut(arg.toInt() != 0);
  else if (cmd == "lagukirim") { terimaLaguku(arg); mainLagu(100); }   // lagu buatan sendiri dari web
  else if (cmd == "sapa") { senangSampai = millis() + 2500; paksaSampai = 0; mainkan(MEL_SENANG); }
  else if (cmd == "eks") {
    paksaEks = constrain(arg.toInt(), 0, 8); paksaSampai = millis() + 5000;
    const Nada* m[] = {nullptr, nullptr, MEL_CURIGA, MEL_KAGET, MEL_KANTUK, MEL_SENANG, MEL_MARAH, MEL_KUNCI, MEL_MARAH};
    if (m[paksaEks]) mainkan(m[paksaEks]);                  // suara ikut ekspresi
  }
  else if (cmd == "mark") tandai();
  else if (cmd == "laser") laserPaksa = !laserPaksa;
  else if (cmd == "mute") bisu = !bisu;
  else if (cmd == "act") aksi(arg.toInt());
  else if (cmd == "set") {
    int c2 = arg.indexOf(':');
    if (c2 > 0) { aturNilai(arg.substring(0, c2), arg.substring(c2 + 1).toInt()); kirimCfg(); simpanPada = millis() + 3000; }
  }
  else if (cmd == "str") {
    int c2 = arg.indexOf(':');
    if (c2 > 0) {
      String k = arg.substring(0, c2), v = arg.substring(c2 + 1);
      v.trim();
      if (k == "ssid" && v.length() > 0 && v.length() <= 31) sSsid = v;
      else if (k == "pass" && (v.length() == 0 || (v.length() >= 8 && v.length() <= 63))) sPass = v;
      else if (k == "host" && v.length() > 0 && v.length() <= 40) { v.toLowerCase(); sHost = v; }
      kirimCfg();
    }
  }
  else if (cmd == "save") { simpan(); simpanPada = 0; tambahLog("SYS", "Pengaturan disimpan"); kirimCfg(); }
  else if (cmd == "reset") { bawaanCfg(); simpan(); tambahLog("SYS", "Pengaturan kembali ke awal"); kirimCfg(); }
  else if (cmd == "restart") { tambahLog("SYS", "Restart..."); restartPada = millis() + 600; }
  else if (cmd == "relearn") mulaiRekam();
  else if (cmd == "learn") { ajari = constrain(arg.toInt(), -1, 20); kirimCfg(); }
  else if (cmd == "irclr") {
    int i = arg.toInt();
    if (i >= 0 && i < 21) { cfg.ir[i] = -1; kirimCfg(); simpanPada = millis() + 3000; }
  }
}

void wsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t len) {
  if (type == WStype_CONNECTED) {
    senangSampai = millis() + 2500; mainkan(MEL_SENANG);
    String c = jsonCfg();
    ws.sendTXT(num, c);
    { String p = jsonPeta(); ws.sendTXT(num, p); }
    { String h = jsonRiwayat(); ws.sendTXT(num, h); }
    for (int i = 0; i < logN; i++) {
      String j = logJson(logs[(logHead - logN + i + 30) % 30]);
      ws.sendTXT(num, j);
    }
    return;
  }
  if (type == WStype_BIN) {               // bingkai video dari HP: 1024 byte
    if (len == 1024) { memcpy(videoBuf, payload, 1024); videoT = millis(); videoBaru = true; }
    return;
  }
  if (type != WStype_TEXT) return;
  String s; s.reserve(len);
  for (size_t i = 0; i < len; i++) s += (char)payload[i];
  perintah(s);
}

// ================== HALAMAN WEB ==================
void halaman() {
  String h = server.hostHeader();
  h.toLowerCase();
  bool ok = h.length() == 0 || h == runHost || h == WiFi.softAPIP().toString() || h == labelHost() + ".local";
  if (!ok) {  // captive portal: arahkan semua alamat lain ke radar.fairuz
    server.sendHeader("Location", "http://" + runHost + "/", true);
    server.send(302, "text/plain", "");
    return;
  }
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html", (const char*)HALAMAN_GZ, HALAMAN_GZ_LEN);
}

// ================== SENSOR & REMOT ==================
// Dipanggil otomatis begitu penerima IR selesai menangkap sesuatu.
// Kedipan gangguan cahaya (pendek) langsung dibuang supaya penerima
// selalu siap menangkap awal sinyal remot berikutnya.
void IRAM_ATTR irSelesai() {
  if (IrReceiver.irparams.rawlen < 3 || IrReceiver.irparams.rawbuf[1] < 40) {   // < 2 ms = bukan sinyal remot
    IrReceiver.irparams.StateForISR = IR_REC_STATE_IDLE;
  }
}

void bacaIR() {
  if (!IrReceiver.decode()) return;
  IRData& r = IrReceiver.decodedIRData;
  bool ulang = r.flags & IRDATA_FLAGS_IS_REPEAT;
  // laporan ke Serial Monitor (abaikan gangguan pendek)
  if (r.protocol != UNKNOWN || r.numberOfBits > 8) {
    Serial.printf("[IR] protokol=%s kode=0x%02X bits=%d%s%s\n", getProtocolString(r.protocol), r.command,
                  r.numberOfBits, ulang ? " (ditahan)" : "", cfg.ia ? "" : " -> REMOT NONAKTIF di pengaturan");
  }
  if (cfg.ia && r.protocol != UNKNOWN) {   // terima NEC, NEC2, ONKYO, dll.
    int kode = r.command;
    if (!ulang) { String j = String("{\"t\":\"ir\",\"c\":") + kode + "}"; ws.broadcastTXT(j); }
    if (ajari >= 0 && !ulang) {
      for (int i = 0; i < 21; i++) if (cfg.ir[i] == kode) cfg.ir[i] = -1;
      cfg.ir[ajari] = kode;
      tambahLog("IR", "Tombol diajarkan (kode " + String(kode) + ")");
      ajari = -1;
      bip(80);
      kirimCfg();
      simpanPada = millis() + 3000;
    } else {
      for (int i = 0; i < 21; i++) {
        if (cfg.ir[i] == kode) {
          bool bolehUlang = (i == 3 || i == 4 || i == 6 || i == 7);
          if (!ulang || bolehUlang) { aksi(i); if (cfg.br && !ulang) bip(40); }
          break;
        }
      }
    }
  }
  IrReceiver.resume();
}

void bacaPIR(unsigned long now) {
  if (!cfg.pa) { pirStat = 3; pirLama = false; return; }
  if (now < PEMANASAN_PIR) { pirStat = 2; return; }
  bool v = digitalRead(PIN_PIR);
  pirStat = v ? 1 : 0;
  if (v && !pirLama && now - pirLogT > 5000) {
    tambahLog("PIR", "Gerakan terdeteksi");
    pirLogT = now;
    if (cfg.aj) alarm();
  }
  if (v && mode == M_JAGA && !manual) {
    if (st == S_DIAM && now >= abaikanSampai) { st = S_CARI; cariMulai = now; }
    else if (st == S_CARI) cariMulai = now;
  }
  pirLama = v;
}

// ---------- DHT11 tanpa library ----------
// tunggu selama pin bernilai 'level'; hasil = lama (us) atau -1 jika kelamaan
int32_t tungguDHT(int level, uint32_t batas) {
  uint32_t t0 = micros();
  while (digitalRead(PIN_DHT) == level) {
    if (micros() - t0 > batas) return -1;
  }
  return (int32_t)(micros() - t0);
}

bool ambilBitDHT(uint8_t d[5]) {
  if (tungguDHT(HIGH, 100) < 0) return false;   // sensor menarik LOW
  if (tungguDHT(LOW, 100) < 0) return false;    // LOW ~80us
  if (tungguDHT(HIGH, 100) < 0) return false;   // HIGH ~80us
  for (int i = 0; i < 40; i++) {
    if (tungguDHT(LOW, 80) < 0) return false;   // awal bit ~50us
    int32_t hi = tungguDHT(HIGH, 100);          // 26-28us = 0, 70us = 1
    if (hi < 0) return false;
    d[i / 8] <<= 1;
    if (hi > 40) d[i / 8] |= 1;
  }
  return true;
}

bool bacaDHT11(float& t, float& h) {
  static portMUX_TYPE kunci = portMUX_INITIALIZER_UNLOCKED;
  uint8_t d[5] = {0, 0, 0, 0, 0};
  pinMode(PIN_DHT, OUTPUT);
  digitalWrite(PIN_DHT, LOW);
  delay(20);                       // sinyal mulai (min 18 ms)
  digitalWrite(PIN_DHT, HIGH);
  delayMicroseconds(30);
  pinMode(PIN_DHT, INPUT_PULLUP);
  portENTER_CRITICAL(&kunci);      // waktu harus tepat, jangan diganggu
  bool ok = ambilBitDHT(d);
  portEXIT_CRITICAL(&kunci);
  if (!ok) return false;
  if (((d[0] + d[1] + d[2] + d[3]) & 0xFF) != d[4]) return false;   // checksum
  h = d[0] + d[1] * 0.1f;
  t = d[2] + (d[3] & 0x7F) * 0.1f;
  if (d[3] & 0x80) t = -t;
  return true;
}

void bacaDHT(unsigned long now) {
  if (!cfg.dh) { suhu = lembap = NAN; return; }
  if (now - dhtT < 4000 || !IrReceiver.isIdle()) return;
  dhtT = now;
  float t, h;
  if (bacaDHT11(t, h)) { suhu = t; lembap = h; }
}

// ================== LOGIKA GERAK ==================
void gerak(unsigned long now) {
  if (now < tAksi) return;
  if (ikutAktif && st != S_REKAM) { urusTangan(now); return; }   // fitur: mengikuti tangan
  switch (st) {
    case S_REKAM: {
      // fase 0: servo baru bergerak -> tunggu benar-benar diam
      if (rekFase == 0) { rekFase = 1; rekN = 0; tAksi = now + 70 + cfg.jd; break; }
      // fase 1: ambil sampel satu per satu (tidak memblokir web)
      int d = ukur(); jarak = d;
      rekBuf[rekN++] = d;
      if (rekN < constrain(cfg.rs, 3, 15)) { tAksi = now + 8; break; }
      uint8_t kuat; int v = nilaiStabil(rekBuf, rekN, kuat);
      int i = idx(ang);
      if (rekPass == 0) { rekA[i] = v; rekK[i] = kuat; bg[i] = v; } else gabungRekam(i, v, kuat);   // bg diisi sementara sebagai pratinjau
      int total = (cfg.sMax - cfg.sMin + 1) * constrain(cfg.rp, 1, 2);
      int sudah = rekPass == 0 ? (int)lround(ang) - cfg.sMin + 1 : (cfg.sMax - cfg.sMin + 1) + cfg.sMax - (int)lround(ang) + 1;
      rekPersen = constrain(sudah * 100 / max(1, total), 0, 100);
      bool ujung = rekPass == 0 ? ang >= cfg.sMax : ang <= cfg.sMin;
      if (!ujung) { ang += rekPass == 0 ? 1 : -1; tulisServo(ang); rekFase = 0; tAksi = now; break; }
      if (rekPass == 0 && cfg.rp >= 2) { rekPass = 1; rekFase = 0; tAksi = now + 300; break; }   // putaran balik
      if (cfg.rp < 2) for (int j = cfg.sMin; j <= cfg.sMax; j++) { bg[j] = rekA[j]; bgMiss[j] = 0; }
      for (int j = 0; j <= 180; j++) if (j < cfg.sMin || j > cfg.sMax) bg[j] = -2;
      rekPersen = -1;
      {
        bgSiap = true;
        simpanRefPintu();
        pintuBuka = false; pintuHit = pintuOk = 0;
        tambahLog("SYS", "Peta latar siap");
        { String p = jsonPeta(); ws.broadcastTXT(p); }
        st = dasar();
        if (st == S_DIAM) { keDiam(); return; }
        arah = rekPass ? 1 : -1;
      }
      tAksi = now + cfg.jd;
    } break;

    case S_SAPU: {
      langkah();
      int d = ukur(); jarak = d;
      cekPintu(ang, d, now);
      if (!(diZonaPintu(idx(ang)) && pintuBuka)) belajar(ang, d);
      if (cfg.ka && d > 0 && d <= cfg.jB && now >= abaikanSampai) {
        st = S_KUNCI; kunciMulai = now; tAng = ang; tJarak = d;
        jumlah++; catatKejadian(); alarm(); mainkan(MEL_KUNCI);
        tambahLog("LOCK", "Terkunci " + String(d) + "cm · " + String((int)ang) + "°");
      }
      tAksi = now + cfg.jd;
    } break;

    case S_KUNCI: {
      int d = ukur(); jarak = d;
      if (d > 0) tJarak = d;
      if (d < 0 || d > cfg.jB + 5 || now - kunciMulai > (unsigned long)cfg.lk * 100) {
        st = S_SAPU;
        abaikanSampai = now + max(1500UL, (unsigned long)cfg.ab * 1000);
      }
      tAksi = now + cfg.jd;
    } break;

    case S_CARI: {
      if (mode == M_JAGA && cfg.pa && now - cariMulai > (unsigned long)cfg.cm * 1000) {
        tambahLog("SCAN", "Pencarian selesai, tidak ada target");
        keDiam();
        return;
      }
      langkah();
      int d = ukur(); jarak = d;
      cekPintu(ang, d, now);
      int i = idx(ang);
      if (diZonaPintu(i) && pintuBuka) { tAksi = now + cfg.jd; break; }   // pintu terbuka: jangan dikira penyusup
      if (now >= abaikanSampai && beda(i, d)) {
        int d2 = ukur();
        if (beda(i, d2)) {
          if (++bgHit[i] > 4) { bg[i] = min(d, d2); bgHit[i] = 0; }   // objek diam baru -> jadi latar
          else { mulaiLacak(ang, min(d, d2)); tAksi = now + cfg.jd; return; }
        }
      } else {
        bgHit[i] = 0;
        belajar(ang, d);
      }
      tAksi = now + cfg.jd;
    } break;

    case S_LACAK: {
      int d = ukur(); jarak = d;
      int sisi = (fase == 1) ? 0 : (fase == 3) ? 2 : 1;
      bool h = d > 0 && d <= cfg.jM && (abs(d - tJarak) <= max(25, tJarak / 3) || beda(idx(ang), d));
      hit[sisi] = h;
      if (h) { terakhirLihat = now; if (sisi == 1 || !hit[1]) tJarak = d; }
      if (sisi != 1) {
        if (hit[0] && !hit[2]) tAng -= cfg.ki;
        else if (hit[2] && !hit[0]) tAng += cfg.ki;
        tAng = constrain(tAng, (float)cfg.sMin, (float)cfg.sMax);
      }
      if (now - terakhirLihat > (unsigned long)cfg.wh * 100) { selesaiLacak("Target hilang"); return; }
      if (cfg.bt && now - lacakMulai > (unsigned long)cfg.bt * 1000) { selesaiLacak("Batas waktu melacak"); return; }
      if (cfg.wd) {
        if (fabs(tAng - refA) > 4 || abs(tJarak - refJ) > 6) { refA = tAng; refJ = tJarak; refT = now; }
        else if (now - refT > (unsigned long)cfg.wd * 1000) { serap(tAng, tJarak); selesaiLacak("Target diam"); return; }
      }
      const float geser[4] = {0, -1, 0, 1};
      fase = (fase + 1) % 4;
      ang = constrain(tAng + geser[fase] * cfg.lg, (float)cfg.sMin, (float)cfg.sMax);
      tulisServo(ang);
      tAksi = now + cfg.jd + cfg.lg * 3 + 20;
    } break;

    case S_DIAM: {
      jarak = ukur();
      tAksi = now + 150;
    } break;

    case S_MANUAL: {
      ang = manAng;
      tulisServo(ang);
      jarak = ukur();
      cekPintu(ang, jarak, now);
      tAksi = now + cfg.jd;
    } break;
  }
}

// ================== LED, BUZZER, LASER ==================
void keluaran(unsigned long now) {
  bool aktifT = (st == S_LACAK || st == S_KUNCI);
  int dj = aktifT ? tJarak : jarak;
  bool dekat = dj > 0 && dj <= cfg.jB;
  bool wasp  = dj > 0 && dj <= cfg.jW;

  bool r = false, y = false, g = false;
  if (cfg.la) {
    if (st == S_REKAM) y = (now / 250) % 2;
    else { r = dekat || aktifT; y = wasp && !r; g = !r && !y; }
  }
  digitalWrite(PIN_MERAH, r);
  digitalWrite(PIN_KUNING, y);
  digitalWrite(PIN_HIJAU, g);

  bool b = false;
  if (bolehBunyi()) {
    if (now < alarmSampai) b = ((alarmSampai - now) / 100) % 2;
    else if (now < bipSampai) b = true;
    else if (cfg.bz == 1 && (dekat || aktifT)) {
      unsigned long per = aktifT ? 150 : map(constrain(dj, 1, cfg.jB), 1, cfg.jB, 90, 450);
      b = (now % per) < 35;
    }
  }
  int lf = laguFrek(now); laguFrekTerakhir = lf;
  if (lf >= 0 && bolehBunyi() && now >= alarmSampai) {          // lagu 8-bit sedang diputar
    if (cfg.bj) nada(lf); else { lepasNada(); bool on = lf > 0; digitalWrite(PIN_BUZZER, cfg.al ? !on : on); }
    if (cfg.la) {                                               // LED menari mengikuti nada
      digitalWrite(PIN_HIJAU, lf > 0 && lf < 700); digitalWrite(PIN_KUNING, lf >= 700 && lf < 1000); digitalWrite(PIN_MERAH, lf >= 1000);
    }
  }
  else if (cfg.bj) bunyiPasif(now, b, dj);
  else { lepasNada(); digitalWrite(PIN_BUZZER, cfg.al ? !b : b); }

  bool lz = laserPaksa || cfg.lz == 2 || (cfg.lz == 1 && aktifT);
  if (now < kilatLaser) lz = ((kilatLaser - now) / 80) % 2;
  laserNyala = lz;
  digitalWrite(PIN_LASER, lz);
}

const char* teksStatus() {
  switch (st) {
    case S_REKAM:  return "MEREKAM LATAR";
    case S_SAPU:   return "MENYAPU";
    case S_KUNCI:  return "TARGET TERKUNCI";
    case S_CARI:   return mode == M_JAGA ? "MENCARI TARGET" : "MEMINDAI GERAKAN";
    case S_LACAK:  return "MELACAK TARGET";
    case S_DIAM:   return pirStat == 2 ? "PIR BERSIAP" : "MENJAGA";
    case S_MANUAL: return "MANUAL";
  }
  return "";
}

void urusJadwal(unsigned long now) {
  static unsigned long t = 0, tH = 0;
  if (now - t < 1000) return;
  t = now;
  if (!jamTahu()) return;
  cekHari();
  if (!isnan(suhu)) {                     // suhu tertinggi tiap jam
    int16_t v = (int16_t)lround(suhu * 10); int j = jamKe();
    if (jamSuhu[j] == -999 || v > jamSuhu[j]) { jamSuhu[j] = v; riwayatBerubah = true; }
  }
  int m = menitHari();
  bool di = cfg.jo && (cfg.j1 <= cfg.j2 ? (m >= cfg.j1 && m < cfg.j2) : (m >= cfg.j1 || m < cfg.j2));
  if (di && !dalamJadwal) { tambahLog("SYS", "Jadwal jaga malam dimulai"); if (mode != M_JAGA || manual) setMode(M_JAGA); }
  if (!di && dalamJadwal) tambahLog("SYS", "Jadwal jaga malam selesai");
  dalamJadwal = di;
  if (riwayatBerubah && now - tH > 2000 && ws.connectedClients()) { tH = now; riwayatBerubah = false; String h = jsonRiwayat(); ws.broadcastTXT(h); }
}

void kirimStatus(unsigned long now) {
  if (now - tKirim < 70) return;
  tKirim = now;
  if (ws.connectedClients() == 0) return;
  bool aktifT = (st == S_LACAK || st == S_KUNCI);
  int du = st == S_LACAK ? (now - lacakMulai) / 1000 : st == S_KUNCI ? (now - kunciMulai) / 1000 : 0;
  char b[440];
  snprintf(b, sizeof(b),
    "{\"t\":\"s\",\"a\":%d,\"d\":%d,\"ta\":%d,\"td\":%d,\"m\":%d,\"mn\":%d,\"st\":\"%s\",\"lk\":%d,"
    "\"n\":%d,\"du\":%d,\"p\":%d,\"tc\":%d,\"hm\":%d,\"mu\":%d,\"lz\":%d,\"bg\":%d,\"dr\":%d,\"jd\":%d,\"ex\":%d,\"eg\":%d,\"rk\":%d,\"ik\":%d,\"lg\":%d,\"fx\":%d}",
    (int)lround(ang), jarak, (int)lround(tAng), tJarak, (int)mode, manual, teksStatus(), aktifT,
    jumlah, du, pirStat, isnan(suhu) ? -999 : (int)lround(suhu * 10), isnan(lembap) ? -1 : (int)lround(lembap),
    bisu, laserNyala, bgSiap, pintuBuka, dalamJadwal, (int)eksNow, (int)eksFlag, rekPersen, ikutAktif, laguMain, (int)fiturLayar);
  ws.broadcastTXT(b);
}

#include "oled.h"   // 2 layar OLED: mata & status

// ================== SETUP & LOOP ==================
void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_MERAH, OUTPUT);
  pinMode(PIN_KUNING, OUTPUT);
  pinMode(PIN_HIJAU, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LASER, OUTPUT);
  pinMode(PIN_PIR, INPUT);
  digitalWrite(PIN_LASER, LOW);

  for (int i = 0; i < 24; i++) { jamCnt[i] = 0; jamSuhu[i] = -999; }
  muat();
  runSsid = sSsid; runPass = sPass; runHost = sHost;
  digitalWrite(PIN_BUZZER, cfg.al ? HIGH : LOW);   // buzzer diam

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);   // timer kedua untuk nada buzzer pasif
  servo.setPeriodHertz(50);
  servo.attach(PIN_SERVO, 500, 2400);
  tulisServo(90);

  pinMode(PIN_DHT, INPUT_PULLUP);

  mulaiOled();          // layar mata & status (kalau terpasang)
  muatLaguku();         // lagu buatan sendiri yang tersimpan

  // tes lampu saat menyala
  digitalWrite(PIN_MERAH, HIGH);  delay(200);
  digitalWrite(PIN_KUNING, HIGH); delay(200);
  digitalWrite(PIN_HIJAU, HIGH);  delay(200);
  digitalWrite(PIN_MERAH, LOW); digitalWrite(PIN_KUNING, LOW); digitalWrite(PIN_HIJAU, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(IP_AP, IP_AP, IPAddress(255, 255, 255, 0));
  WiFi.softAP(runSsid.c_str(), runPass.length() >= 8 ? runPass.c_str() : NULL);
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", IP_AP);
  if (MDNS.begin(labelHost().c_str())) MDNS.addService("http", "tcp", 80);

  server.on("/", halaman);
  server.onNotFound(halaman);
  server.begin();
  ws.begin();
  ws.onEvent(wsEvent);
  ws.enableHeartbeat(3000, 2000, 2);   // buang koneksi HP yang sudah mati
  WiFi.onEvent([](arduino_event_id_t e) { hpPutus = true; }, ARDUINO_EVENT_WIFI_AP_STADISCONNECTED);
  IrReceiver.begin(PIN_IR, DISABLE_LED_FEEDBACK);
  IrReceiver.registerReceiveCompleteCallback(irSelesai);

  mulaiRekam();
  bip(150); mainkan(MEL_NYALA);
  {                                   // catat kenapa alat menyala ulang (untuk mencari masalah)
    esp_reset_reason_t r = esp_reset_reason();
    const char* why = r == ESP_RST_BROWNOUT ? "DAYA KURANG (brownout) - cek charger/kabel" :
                      r == ESP_RST_PANIC ? "program error (crash)" :
                      (r == ESP_RST_INT_WDT || r == ESP_RST_TASK_WDT || r == ESP_RST_WDT) ? "program macet (watchdog)" :
                      r == ESP_RST_SW ? "restart dari HP" : r == ESP_RST_POWERON ? "baru dicolok" : "lainnya";
    tambahLog("SYS", String("Menyala: ") + why);
    Serial.print("Alasan menyala: "); Serial.println(why);
  }

  Serial.println();
  Serial.println("=== RADAR FAIRUZ v" VERSI " SIAP ===");
  Serial.println("WiFi   : " + runSsid);
  Serial.println("Alamat : http://" + runHost + "  (cadangan: http://" + labelHost() + ".local / http://192.168.4.1)");
}

void loop() {
  dns.processNextRequest();
  server.handleClient();
  ws.loop();
  if (hpPutus) {          // HP keluar dari WiFi: tutup koneksinya agar alat tidak macet menunggu
    hpPutus = false;
    ws.disconnect();
    Serial.println("[WiFi] HP terputus, koneksi ditutup");
  }

  unsigned long now = millis();
  bacaIR();
  bacaPIR(now);
  bacaDHT(now);
  gerak(now);
  keluaran(now);
  kirimStatus(now);
  urusJadwal(now);
  if (simpanPada && now > simpanPada) { simpanPada = 0; simpan(); }

  if (restartPada && now > restartPada) ESP.restart();
  static unsigned long tCekServo = 0;     // jaga-jaga: pasang ulang servo kalau terlepas
  if (now - tCekServo > 3000) { tCekServo = now; if (!servo.attached()) { servo.setPeriodHertz(50); servo.attach(PIN_SERVO, 500, 2400); tulisServo(ang); tambahLog("SYS", "Servo dipasang ulang"); } }
}
