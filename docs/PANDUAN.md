# Radar Fairuz v2.3 — Panduan Upload

Rangkaian dan pin lama **tidak berubah sama sekali**. v2.3 menambah layar OLED mata (model Kotak Cowok), layar status, dan tampilan web liquid glass baru.

## Sambungan OLED (baru)
| OLED | Letak | SDA | SCL | VCC | GND |
|---|---|---|---|---|---|
| 1 · MATA | kepala, di atas sensor ultrasonik | GPIO 21 | GPIO 22 | 3V3 | GND |
| 2 · STATUS | depan badan | GPIO 18 | GPIO 23 | 3V3 | GND |

- Pasang **OLED mata dulu** juga boleh. OLED status yang belum dipasang otomatis dilewati.
- Buka Serial Monitor (115200): tertulis `OLED mata : terpasang` kalau kabelnya benar.
- Kalau layar tetap gelap: tukar kabel SDA dan SCL-nya, lalu cek VCC ke **3V3** (bukan VIN).

## Isi paket
- `RadarFairuz/` → folder sketch Arduino (buka `RadarFairuz.ino`)
  - `RadarFairuz.ino` → kode utama
  - `tipe.h` → tipe data (jangan dihapus)
  - `oled.h` → tampilan layar mata & status (jangan dihapus)
  - `halaman.h` → tampilan web liquid glass (sudah jadi, jangan diedit)
- `web/radar.html` → sumber tampilan web (cadangan, tidak perlu di-upload)
- `Pratinjau Radar Fairuz v2.3.html` → coba tampilannya di HP tanpa alat (mode demo)

## Cara upload
1. Buka `RadarFairuz/RadarFairuz.ino` di Arduino IDE. Keempat file harus ada di folder yang sama.
2. Library: **ESP32Servo**, **WebSockets** (Markus Sattler), **IRremote**, ditambah **Adafruit SSD1306**
   (saat instal, pilih *Install All* supaya **Adafruit GFX** ikut terpasang).
3. Board: **NodeMCU-32S** (atau ESP32 Dev Module), Upload Speed **115200** kalau sering gagal.
4. Tekan Upload. Kalau macet di "Connecting...", tahan tombol BOOT sebentar.
5. Sambungkan HP ke WiFi **RADAR-FAIRUZ** (sandi `fairuz123`), buka **radar.fairuz**.

## Yang baru di v2.3 (web)
- **Liquid glass baru**: kaca lebih bening, tepi berpendar pelangi, kilap di atas panel. Latar tetap diam supaya ringan.
- **Mata kembaran** di tab RADAR: ekspresinya sama dengan OLED saat itu, berubah merah saat sangar.
- Tombol **SAPA**: mata di alat langsung senang mengedip.
- Tab ATUR → **MATA OLED**: nyala/mati layar, kecerahan, waktu sebelum mengantuk, kedip saat mengunci,
  dan **Coba ekspresi** (tampil 5 detik di OLED, cocok untuk syuting video).
- Pengaturan lama otomatis dibawa ke v2.3.

## Mata OLED model Kotak Cowok
| Keadaan radar | Ekspresi mata |
|---|---|
| Baru menyala / HP tersambung | Senang: mengedip + nyengir |
| SAPU, MANUAL | Santai, ikut arah sapuan, sesekali melirik & berkedip |
| LACAK (mode Lacak) | Melirik ke arah target |
| Mencari target | Curiga (satu alis naik, "?") |
| Pintu dibuka | Kaget ("!", mulut "o") |
| JAGA diam lebih dari 30 detik | Mengantuk ("zZ") |
| Penyusup (JAGA melacak) | SANGAR: alis menukik, mata menyipit, menatap penyusup |
| Alarm berbunyi | Memuncak: wajah bergetar |
| Target terkunci | Mengunci: layar berkedip terbalik |

Perubahan antar ekspresi bergerak halus (sekitar 0,3–0,4 detik).
Layar status (kalau dipasang): radar mini & info bergantian tiap 5 detik, peringatan penyusup & pintu.
Layar digambar di inti ESP32 yang lain, jadi gerakan radar tidak melambat.

## Yang baru di v2.0
- Tampilan liquid glass gelap: navbar & pilihan mode berupa lensa cair, riak sentuhan, ikon beranimasi.
- 4 mode: SAPU, LACAK, JAGA, **MANUAL** (slider, tombol ±10°, atau sentuh layar radar).
- **Peta**: peta latar ruangan dari alat + titik pantulan terbaru. Tombol rekam ulang peta.
- **Zona pintu**: peringatan "Pintu dibuka" di HP kalau daun pintu masuk ke zona (bawaan 0°–25°).
- **Zona diabaikan**: gerakan di sudut tertentu (misalnya meja) tidak dikira penyusup.
- **Riwayat 24 jam**: jumlah kejadian per jam + suhu alat + daftar kejadian.
- **Jaga malam otomatis**, **buzzer senyap**, getar HP.
- Pengaturan **tersimpan otomatis** 3 detik setelah diubah (tidak perlu tekan Simpan).
- Pengaturan dari v1 **dibawa otomatis** saat pertama kali menyala.

## Catatan penting
- ESP32 tidak punya jam. Jam diambil dari HP setiap kali halaman radar dibuka.
  Setelah alat mati/restart, **buka radar.fairuz sekali** supaya riwayat & jadwal jaga malam aktif lagi.
- Deteksi pintu hanya bekerja saat servo menyapu zona pintu (mode SAPU, LACAK, MANUAL,
  dan JAGA saat sedang mencari). Saat JAGA diam, yang berjaga adalah PIR.
- Apa pun yang lebih dekat dari biasanya di zona pintu (termasuk orang yang berdiri di situ)
  akan dianggap "pintu dibuka". Atur "Perubahan jarak" di tab Peta kalau terlalu sensitif.
- Rekam ulang peta setiap kali tata letak kamar berubah, dan kosongkan ruangan saat merekam.
