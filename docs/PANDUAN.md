# Radar Fairuz v2.0 — Panduan Upload

Rangkaian dan pin **tidak berubah sama sekali**. Cukup upload kode baru ini.

## Isi paket
- `RadarFairuz/` → folder sketch Arduino (buka `RadarFairuz.ino`)
  - `RadarFairuz.ino` → kode utama
  - `tipe.h` → tipe data (jangan dihapus)
  - `halaman.h` → tampilan web liquid glass (sudah jadi, jangan diedit)
- `web/radar.html` → sumber tampilan web (cadangan, tidak perlu di-upload)
- `Pratinjau Radar Fairuz v2.html` → coba tampilannya di HP tanpa alat (mode demo)

## Cara upload
1. Buka `RadarFairuz/RadarFairuz.ino` di Arduino IDE. Ketiga file harus ada di folder yang sama.
2. Library sama seperti v1: **ESP32Servo**, **WebSockets** (Markus Sattler), **IRremote**.
3. Board: pilih board **ESP32** yang kamu pakai sebelumnya (di menu namanya "NodeMCU-32S" atau "ESP32 Dev Module"; ini ESP32, bukan NodeMCU ESP8266). Upload Speed **115200** kalau sering gagal.
4. Tekan Upload. Kalau macet di "Connecting...", tahan tombol BOOT sebentar.
5. Sambungkan HP ke WiFi **RADAR-FAIRUZ** (sandi `fairuz123`), buka **radar.fairuz**.

## Yang baru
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
