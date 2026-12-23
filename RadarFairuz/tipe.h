// Tipe data Radar Fairuz.
// Sengaja dipisah ke file ini agar Arduino IDE mengenalnya sebelum fungsi-fungsi dibuat.
#pragma once

enum Mode { M_SAPU = 0, M_LACAK = 1, M_JAGA = 2 };
enum St { S_REKAM, S_SAPU, S_KUNCI, S_CARI, S_LACAK, S_DIAM, S_MANUAL };
struct Log { unsigned long t; char k[6]; char m[48]; };
struct Nada { uint16_t f1, f2, ms; };   // satu nada buzzer pasif: meluncur dari f1 ke f2 selama ms
