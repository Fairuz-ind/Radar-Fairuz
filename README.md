# 📡 Radar Fairuz

Robot radar ultrasonik berbasis **ESP32** dengan "mata" OLED yang punya ekspresi, dikendalikan sepenuhnya dari HP lewat web bertema **liquid glass**. Dibuat oleh **Fairuz** · Fairuz Enterprise · TikTok [@_fyruz1](https://www.tiktok.com/@_fyruz1).

![Radar Fairuz](docs/gambar/alat-asli.png)

## Apa yang bisa dilakukan

- **Radar 180°**: servo memutar sensor HC-SR04, lalu hasilnya digambar langsung di HP.
- **4 mode**:
  - **Sapu**: menyapu terus.
  - **Lacak**: mengikuti benda yang bergerak.
  - **Jaga**: diam, lalu bangun saat PIR melihat gerakan.
  - **Manual**: arah kepala diatur dari HP.
- **Peta ruangan**: merekam denah kamar dari atas, sehingga radar bisa membedakan dinding dengan orang.
- **Mata OLED berekspresi**: santai, curiga, kaget, ngantuk, senang, dan marah. Ada pupil yang mengikuti arah pandang dan kedipan yang realistis.
- **Pesan, video & musik ke layar**: menulis pesan berjalan, memutar video dari HP ke OLED, atau menampilkan visualizer musik.
- **Lagu 8-bit**: 15 lagu bawaan dan studio untuk membuat lagu sendiri. Studio juga bisa mengambil nada dari file musik di HP.
- **Fitur seru**: hitung mundur Tahun Baru, sapaan sesuai jam, mode horor, layar diretas, mengikuti tangan, dan mode pameran.
- **Pengaturan lengkap dari HP**: semua tersimpan otomatis di ESP32, tanpa perlu mengubah kode.
- **Remot IR**, zona pintu, zona yang diabaikan, jadwal jaga malam, dan riwayat kejadian.

## Komponen

| Komponen | Pin ESP32 |
|---|---|
| HC-SR04 (TRIG / ECHO lewat pembagi tegangan) | 13 / 34 |
| Servo | 12 |
| LED merah / kuning / hijau | 25 / 26 / 27 |
| Buzzer pasif | 14 |
| Sensor PIR | 33 |
| Laser HW-493 | 4 |
| DHT11 | 32 |
| Penerima IR KY-022 | 19 |
| OLED mata (I2C) | SDA 21 / SCL 22 |
| OLED status (opsional) | SDA 18 / SCL 23 |

![Cetak biru](docs/gambar/cetak-biru.png)

## Cara pakai

1. Buka `RadarFairuz/RadarFairuz.ino` di Arduino IDE.
2. Pasang library **ESP32Servo**, **WebSockets** (Markus Sattler), **IRremote**, dan **Adafruit SSD1306** (beserta Adafruit GFX).
3. Pilih board **ESP32 Dev Module**, lalu upload.
4. Sambungkan HP ke WiFi **RADAR-FAIRUZ** (sandi `fairuz123`), lalu buka salah satu alamat ini:
   - **radar.fairuz**
   - **radar.local**
   - **192.168.4.1**

Panduan lengkap ada di [docs/PANDUAN.md](docs/PANDUAN.md).

## Coba tampilan webnya

Buka `docs/index.html` di browser. Halaman ini otomatis masuk **mode demo** dengan data simulasi, jadi tidak perlu ESP32.

![Tampilan web](docs/gambar/tampilan-web.png)

## Struktur

```
RadarFairuz/   firmware ESP32 (halaman.h = web yang sudah dipadatkan)
web/           sumber tampilan web (HTML, CSS, JS, font)
docs/          panduan, demo web, gambar
build.py       membangun web → docs/index.html + RadarFairuz/halaman.h
```

Untuk mengubah tampilan web: edit isi `web/`, jalankan `npm install` sekali, lalu `python3 build.py`.

## Rencana berikutnya

- Sensor jarak laser **VL53L1X** dengan mode Laser / Ultrasonik / Gabungan
- Daya baterai 2×18650 + BMS 2S + step-down XL4015
- Badan alat versi final

![Render 3D](docs/gambar/render-3d.png)

---
© 2026 Fairuz · Fairuz Enterprise
