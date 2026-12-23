# Radar Fairuz v3.6 — Panduan Upload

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
  - `fitur.h` → 7 fitur tambahan, `lagu.h` → nada lagu 8-bit (jangan dihapus)
  - `halaman.h` → tampilan web liquid glass (sudah jadi, jangan diedit)
- `web/radar.html` → sumber tampilan web (cadangan, tidak perlu di-upload)
- `Pratinjau Radar Fairuz v3.6.html` → coba tampilannya di HP tanpa alat (mode demo)

## Cara upload
1. Buka `RadarFairuz/RadarFairuz.ino` di Arduino IDE. Keenam file harus ada di folder yang sama.
2. Library: **ESP32Servo**, **WebSockets** (Markus Sattler), **IRremote**, ditambah **Adafruit SSD1306**
   (saat instal, pilih *Install All* supaya **Adafruit GFX** ikut terpasang).
3. Board: **NodeMCU-32S** (atau ESP32 Dev Module), Upload Speed **115200** kalau sering gagal.
4. Tekan Upload. Kalau macet di "Connecting...", tahan tombol BOOT sebentar.
5. Sambungkan HP ke WiFi **RADAR-FAIRUZ** (sandi `fairuz123`), buka **radar.fairuz**.

## Yang baru di v3.6
- **PENTING — pilih file:** jendela **"Login ke RADAR-FAIRUZ"** bawaan Android tidak mengizinkan memilih file.
  Buka **Chrome** lalu ketik **192.168.4.1** (alamat angka; atau tekan BUKA DI CHROME di tab FITUR). Kalau masih gagal, matikan data seluler sebentar. Kalau Android bertanya
  "WiFi tanpa internet", pilih tetap sambungkan. Setelah itu tombol pilih video/musik/studio berfungsi.
- **🎧 Musik dari HP** (tab FITUR): pilih lagu (MP3/M4A/MP4) → **suara asli keluar dari HP**, layar mata jadi
  **MATA JOGET** / **EQUALIZER** / **GELOMBANG** mengikuti ketukan; kepala radar bisa ikut bergoyang.

## Yang baru di v3.5 (musik sendiri)
- Studio lagu → **🎧 Pilih musik dari HP** (MP3/M4A/WAV) → pilih **mulai dari detik** & **panjang** (10–45 dtk)
  → **AMBIL NADA DARI MUSIK**. HP "mendengarkan" musiknya dan mengambil **nada utamanya** jadi versi 8-bit.
- Coba **DENGAR DI HP**, rapikan kalau perlu (HAPUS / tambah nada), lalu **KIRIM KE ALAT**.
- Paling bagus untuk musik yang melodinya jelas (piano, suling, instrumental, lagu anak, musik game).
  Lagu dengan banyak alat musik & vokal ramai hasilnya bisa kurang mirip.
- Musik diproses di HP saja, tidak diunggah ke internet. Memori alat menampung ±400 nada.

## Yang baru di v3.4 (musik)
- **15 lagu 8-bit**: Twinkle Twinkle, Happy Birthday, Ode to Joy, Jingle Bells, Fur Elise, Mary Had a Little Lamb,
  Frere Jacques, London Bridge, Row Row Row Your Boat, When the Saints, We Wish You a Merry Christmas, Silent Night
  (semua domain publik) + karangan sendiri: Mars Robot, Patroli Malam, Radar Joget.
- **🎹 Studio lagu** (FITUR → Bikin lagu sendiri → STUDIO):
  - Piano 2 oktaf (do re mi…), pilih panjang nada ¼ / ½ / 1 / 2 ketuk, JEDA, HAPUS, tempo 60–220.
  - Atau ketik **not angka**: `1 1 5 5 6 6 5 -` (' = oktaf atas, , = oktaf bawah, - = panjangkan, _ = setengah ketuk, 0 = jeda).
  - **DENGAR DI HP** untuk mencoba, **KIRIM KE ALAT** untuk menyimpan & memutar di buzzer (maks 128 nada).
  - Lagu tersimpan di alat (tetap ada walau dimatikan) dan muncul paling atas di daftar lagu dengan tanda ★.

## Yang baru di v3.3 (tab FITUR)
Tab baru **FITUR** di bawah layar web:
- **🎬 Video ke layar** dan **💻 Layar diretas** (hujan kode → SYSTEM HACKED → pulih, 6 detik).
- **🎆 Hitung mundur Tahun Baru**: sesekali tampil hitung mundur; 60 detik terakhir penuh, 10 detik terakhir
  angka besar + bip; jam 00:00 kembang api + lagu Auld Lang Syne (butuh jam dari HP, otomatis saat HP tersambung).
- **👋 Sapaan sesuai jam**: saat PIR melihat orang/pintu dibuka → "Pagi, Fairuz!", "Siang", "Sore! Udah makan?",
  "Udah malem, tidur!" (sekali tiap waktu).
- **👻 Mode horor**: mata kosong + glitch; ada gerakan → "di belakangmu…" + seringai berkedip + suara seram.
- **🏆 Mode pameran**: 8 slide fitur bergantian dengan mata.
- **✋ Mengikuti tanganmu**: kepala mengintip kiri-kanan & bergeser ke arah tangan (jarak < 80 cm);
  tangan < 12 cm → "dapat!". Mati otomatis saat mode lain dipilih.
- **🎵 Lagu 8-bit**: Twinkle Twinkle, Happy Birthday, Ode to Joy, Jingle Bells (domain publik) & Mars Robot.
  LED menari ikut nada. Buzzer PASIF = nada, AKTIF = irama saja.
- Mata kembaran di web menulis nama fitur yang sedang tampil.

## Perbaikan v3.2 (mencari penyebab servo diam)
- Setiap kali alat menyala, tab RIWAYAT mencatat **alasannya**: "baru dicolok", "restart dari HP",
  **"DAYA KURANG (brownout)"**, "program error (crash)", atau "program macet (watchdog)". Juga tampil di Serial Monitor.
- Kalau servo sempat terlepas, alat memasangnya ulang otomatis (tercatat "Servo dipasang ulang").

## Perbaikan v3.1 (servo manual)
- Geser servo di mode MANUAL sekarang selalu sampai: posisi **terakhir** jarimu pasti terkirim
  (dulu bisa tertinggal kalau jari berhenti tanpa dilepas).
- Servo langsung bergerak begitu perintah datang, tidak menunggu giliran pengukuran.
- Kalau servo masih kadang "ngadat", cek daya: pakai charger HP 5V 2A / power bank, jangan dari port laptop.

## Yang baru di v3.0 (video ke layar mata)
- Tab RADAR → kotak MATA OLED → tombol **🎬 VIDEO** → **Pilih video dari HP**.
- Video **diproses langsung di HP** (diperkecil ke 128×64, diubah jadi titik-titik hitam-putih)
  lalu tiap bingkai dikirim lewat WiFi dan langsung tampil di OLED mata. Tidak ada yang perlu diunggah ke internet.
- Pengaturan: ukuran (PENUH / PAS / POTONG), gaya titik (HALUS / KOTAK / TAJAM), 10–20 fps, kecerahan, kontras,
  balik warna, ulang terus, dan suara video diputar di HP.
- HP harus tetap tersambung & layar HP menyala selama video diputar. Tekan STOP atau tutup video → mata kembali.
- Kalau ada penyusup, wajah sangar tetap didahulukan.
- Format paling aman: MP4 (H.264). Video panjang tidak masalah (tidak disimpan di alat).

## Yang baru di v2.9 (rekam peta teliti)
- Saat **REKAM ULANG PETA**, setiap sudut (per 1°) diukur **9 kali**; alat memilih **jarak yang paling sering
  muncul** (paling stabil), bukan rata-rata, jadi pantulan nyasar terbuang.
- Rekam dilakukan **2 putaran (pergi & pulang)**; kalau kedua bacaan cocok dirata-rata, kalau beda dipilih yang lebih stabil.
- Lama rekam sekitar **2 menit** (sekitar 1 menit kalau 1 putaran). Kemajuan tampil di PETA & chip status (mis. "MEREKAM PETA 45%").
- Atur di ATUR → LANJUTAN → **REKAM PETA**: *Sampel per sudut* (3–15) dan *Putaran rekam* (1× / 2×).
- Peta yang sudah direkam tidak lagi "luntur" oleh bacaan sehari-hari yang melompat-lompat.
  Kalau perabot dipindah, cukup rekam ulang.
- Selama merekam, jangan lewat di depan radar.

## Yang baru di v2.8 (peta lebih rapi)
- **Tidak ada lagi "duri"**: bacaan yang melompat sendirian dibuang, lubang 1–2 sudut ditambal, garis dihaluskan.
- Titik yang lompatannya jauh tidak pernah disambung jadi garis (mode rapi maupun mentah).
- Saat **REKAM ULANG PETA**, alat menunggu servo diam dulu lalu mengukur 3× dan mengambil nilai tengah,
  jadi peta dasarnya sendiri lebih bersih (rekam jadi sedikit lebih lama).
- Setelah upload: atur **Jangkauan maksimal 400 cm**, lalu tekan **REKAM ULANG PETA**.

## Yang baru di v2.7 (radar dirapikan)
- Gambar peta di tab RADAR & PETA dirapikan: **benda kecil** (botol, kaki kursi) tampil sebagai **titik hijau**
  dengan perkiraan ukuran (mis. "±6 cm"), dinding tetap garis.
- Hanya tampilan: deteksi penyusup, alarm, dan mode tidak berubah.
- Bisa dimatikan: ATUR → **Rapikan gambar radar** (tersimpan di HP ini).
- Ukuran benda hanya perkiraan; potongan dinding yang pendek kadang ikut dianggap benda kecil.

## Yang baru di v2.6 (mata dinamis + pesan)
- **Mata lebih hidup**: gerak memantul seperti pegas, bernapas pelan, melirik ke segala arah, senang melompat,
  kaget membesar memantul, curiga mengamati kiri-kanan, mengantuk terkulai & menguap lalu terbangun,
  sangar gemetar menahan marah.
- **Pupil** ikut arah pandangan (mengecil saat kaget).
- **Kedipan realistis**: kelopak atas turun cepat, membuka lebih pelan, kadang berkedip dua kali.
  Kedipan sebelah mata hanya saat senang.
- **Pesan ke layar** (tab RADAR): tulis pesan (maks 60 huruf) atau pilih pesan cepat, tekan KIRIM.
  Mata mengecil ke atas, pesan berjalan 3 kali di bawahnya, lalu wajah kembali. Ada bunyi saat pesan masuk.
  Emoji & huruf khusus tidak bisa tampil di OLED (otomatis dibuang). Saat ada penyusup, wajah sangar didahulukan.

## Yang baru di v2.4–2.5 (buzzer pasif)
- Tab ATUR → LANJUTAN → LAMPU & SUARA → **Jenis buzzer: PASIF**.
- Sambungan buzzer pasif tetap di **GPIO 14**:
  - **Modul 3 pin** (VCC, GND, I/O): sambung seperti buzzer lama, biarkan "Buzzer aktif-LOW" **menyala**
    kalau modulnya *low level trigger*.
  - **Buzzer telanjang 2 pin**: kaki **+** ke GPIO 14 lewat resistor **100 Ω**, kaki **−** ke GND,
    lalu **matikan** "Buzzer aktif-LOW".
- Suara gaya robot (v2.5, nada meluncur naik-turun): "nguuung" + jingle saat menyala, "bi-bu-biip!" saat HP
  tersambung / SAPA, "hmm… hm?" saat curiga, "fwiip!" saat kaget, bel 3 nada saat pintu dibuka, "huaaam" saat
  mengantuk, geraman + sirene cepat saat penyusup, bip ganda saat target terkunci, bip makin cepat & makin
  tinggi saat objek mendekat.
- "Coba ekspresi" di web ikut membunyikan suara yang cocok.
- Kalau bunyinya pelan atau aneh, cek dulu pilihan Jenis buzzer dan Buzzer aktif-LOW.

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
