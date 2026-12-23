# Radar Fairuz v2.1 — Panduan Upload

Rangkaian dan pin lama **tidak berubah sama sekali**. v2.1 hanya menambah 2 layar OLED.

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
- `Pratinjau Radar Fairuz v2.html` → coba tampilannya di HP tanpa alat (mode demo)

## Cara upload
1. Buka `RadarFairuz/RadarFairuz.ino` di Arduino IDE. Keempat file harus ada di folder yang sama.
2. Library: **ESP32Servo**, **WebSockets** (Markus Sattler), **IRremote**, ditambah **Adafruit SSD1306**
   (saat instal, pilih *Install All* supaya **Adafruit GFX** ikut terpasang).
3. Board: **NodeMCU-32S** (atau ESP32 Dev Module), Upload Speed **115200** kalau sering gagal.
4. Tekan Upload. Kalau macet di "Connecting...", tahan tombol BOOT sebentar.
5. Sambungkan HP ke WiFi **RADAR-FAIRUZ** (sandi `fairuz123`), buka **radar.fairuz**.

## Yang baru di v2.1 (layar OLED)
- **Mata** di kepala: berkedip sendiri, melirik ke arah target, ikut arah sapuan, setengah tertutup
  saat JAGA, marah saat ada penyusup, kaget saat pintu dibuka, senang saat baru menyala.
- **Status** di badan: radar mini dan info (suhu, lembap, PIR, deteksi, pintu) bergantian tiap 5 detik,
  peringatan PENYUSUP berkedip, dan gambar pintu saat pintu dibuka.
- Layar digambar di inti ESP32 yang lain, jadi gerakan radar tidak melambat.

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
