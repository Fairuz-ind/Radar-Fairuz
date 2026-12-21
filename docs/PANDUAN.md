# RADAR FAIRUZ v1.0 — Panduan
Fairuz Enterprise · _fyruz1

Radar ultrasonik dengan mode **Sapu**, **Lacak**, dan **Jaga**. Semua dikendalikan dan diatur dari HP (alamat **radar.fairuz**) atau remot IR.

## 1. Isi folder
| File | Fungsi |
|---|---|
| `RadarFairuz/RadarFairuz.ino` | Kode utama ESP32 |
| `RadarFairuz/halaman.h` | Tampilan web (sudah jadi, jangan diedit manual) |
| `web/radar.html` | Sumber tampilan web (untuk dipelajari/diubah) |
| `Pratinjau Radar.html` | Buka di HP/laptop untuk melihat tampilan (mode demo) |

## 2. Rangkaian (pin ESP32)
| Komponen | Pin | Daya |
|---|---|---|
| Ultrasonik | Trig **D13**, Echo **D34** (lewat R1 1kΩ + R2 2kΩ) | 5V |
| Servo | **D12** | 5V |
| LED lalu lintas | R **D25**, Y **D26**, G **D27** | – |
| Buzzer (low level trigger) | **D14** | 3V3 |
| PIR | **D33** | 5V |
| Laser HW-493 | **D4** (pin S) | – |
| DHT11 | **D32** (pin out) | 3V3 |
| Penerima IR KY-022 | **D19** (pin S) | 3V3 |
Semua GND tersambung ke GND ESP32.

## 3. Library (Library Manager)
- **ESP32Servo** – Kevin Harrington
- **WebSockets** – Markus Sattler
- **IRremote** – Armin Joachimsmeyer (**versi 4.4 ke atas**)

DHT11 dibaca langsung oleh kode, **tidak perlu library DHT**.

## 4. Upload
1. Buka `RadarFairuz/RadarFairuz.ino` (file `halaman.h` harus satu folder).
2. Board: **ESP32 Dev Module**.
3. Upload. Kalau gagal, cabut sementara kabel servo dari D12, lalu upload lagi.
4. Kalau muncul *"Sketch too big"*: menu **Tools → Partition Scheme → Huge APP (3MB No OTA)**.

## 5. Cara pakai
1. Nyalakan ESP32. LED merah-kuning-hijau menyala bergantian, lalu servo menyapu sekali untuk **merekam peta latar** (LED kuning berkedip). Jangan berdiri di depan sensor saat itu.
2. Sambungkan HP ke WiFi **RADAR-FAIRUZ**, sandi **fairuz123**.
3. Halaman radar biasanya **muncul sendiri**. Kalau tidak, buka browser dan ketik **http://radar.fairuz**
   - Cadangan: **radar.local** atau **192.168.4.1**
   - Kalau HP bilang "tidak ada internet", pilih tetap tersambung (matikan data seluler sementara).
4. Ketuk layar sekali supaya suara di HP aktif.

### Mode
- **SAPU** – menyapu terus. Opsional: kunci target di jarak bahaya.
- **LACAK** – mencari objek yang **berbeda dari peta latar** (objek baru/bergerak), lalu mengikutinya dengan gerakan goyang kiri-kanan.
- **JAGA** – servo diam di posisi parkir. Saat PIR mendeteksi orang, alat mencari lalu melacak. PIR butuh ±1 menit pemanasan setelah menyala.
- **MANUAL** – aktif otomatis saat slider/arah remot dipakai. Pilih mode lain untuk keluar.

### Panel ⚙ PENGATURAN
Tab: Deteksi, Servo, Lacak, Jaga, Lampu & Suara, Remot, Sistem. Perubahan langsung berlaku; tekan **SIMPAN** agar tetap ada setelah ESP32 mati. **RESET** (tekan 2×) mengembalikan pengaturan awal (WiFi tidak ikut).

## 6. Tombol remot bawaan
| Tombol | Fungsi |
|---|---|
| CH− / CH / CH+ | Mode Sapu / Lacak / Jaga |
| ◀◀ / ▶▶ | Putar kiri / kanan (manual) |
| ▶‖ | Tandai |
| VOL− / VOL+ | Jarak bahaya −5 / +5 cm |
| EQ | Laser nyala/mati |
| 100+ | Rekam ulang peta latar |
| 200+ | Bisu |
| 0 – 9 | Langsung ke sudut tertentu |
Semua bisa diubah di tab **REMOT** → tekan **AJARI**, lalu tekan tombol remot.

## 7. Kalau ada masalah
| Masalah | Solusi |
|---|---|
| Halaman tidak muncul | Ketik **http://radar.fairuz** lengkap dengan `http://`, atau **192.168.4.1** |
| Status TERPUTUS | Pastikan HP masih tersambung ke WiFi RADAR-FAIRUZ |
| Mode Lacak mengejar benda diam | Tab Sistem → **Rekam ulang peta latar** (jangan ada orang di depan sensor) |
| Buzzer bunyi terus | Tab Lampu & Suara → ubah **Buzzer aktif-LOW** |
| Servo tidak lurus di 90° | Tab Servo → **Kalibrasi titik tengah** |
| Arah radar terbalik | Tab Servo → **Balik arah putar** |
| Suhu "--" | Cek kabel DHT11 (out → D32) |
| Remot tidak merespons | Lihat LED di modul IR berkedip; cek tab Remot apakah kode masuk |

⚠️ Jangan arahkan laser ke mata. Laser otomatis bawaan: **MATI**.
