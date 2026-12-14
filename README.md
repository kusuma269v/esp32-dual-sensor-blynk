# Sistem Monitoring & Kontrol Dual Sensor Magnetik (KY-003 & KY-021) Berbasis ESP32 dan Blynk IoT

Proyek ini dibuat untuk membandingkan cara kerja serta respon dua jenis sensor magnetik yang berbeda, yaitu **KY-003 (Sensor Efek Hall IC A3144)** dan **KY-021 (Mini Reed Switch)** menggunakan mikrokontroler **ESP32 DevKit V1**. Selain pembacaan data secara lokal, sistem ini terhubung dengan platform **Blynk IoT** (Web & Aplikasi Seluler) agar status sensor, jumlah deteksi, serta kendali indikator LED dan buzzer dapat dipantau maupun dioperasikan dari jarak jauh.

## Fitur Utama
- **Pembacaan Dua Sensor Sekaligus:** Membaca status kedua sensor secara bersamaan menggunakan mode `INPUT_PULLUP` dan fungsi `digitalRead()`. Sinyal bawaan sensor yang bersifat *active-LOW* diubah di dalam program menjadi nilai `1` (magnet terdeteksi) dan `0` (tidak ada magnet) agar lebih mudah dibaca.
- **Penghitung Deteksi (*Counter*) Anti-Ganda:** Menghitung jumlah total kejadian deteksi magnet secara akurat tanpa terpengaruh pantulan kontak mekanik (*contact bounce*). Hal ini diterapkan melalui pengecekan perubahan status (`statusMagnet == 1 && statusMagnetSebelumnya == 0`) serta jeda pembacaan `500 ms` menggunakan `BlynkTimer`.
- **Kontrol Output Otomatis dan Manual:**
  - **LED Eksternal (`GPIO 5`):** Menyala secara otomatis apabila sensor **KY-021 (Reed Switch)** mendeteksi magnet, atau dapat dinyalakan secara manual melalui tombol *switch* `V3` pada dashboard Blynk.
  - **LED Internal ESP32 (`GPIO 2`):** Menyala secara otomatis sebagai indikator khusus apabila sensor **KY-003 (Hall Effect)** mendeteksi magnet.
  - **Buzzer Aktif (`GPIO 14`):** Berbunyi secara otomatis apabila salah satu sensor mendeteksi magnet, atau dapat diaktifkan secara manual melalui *switch* `V4` pada dashboard Blynk.
- **Pengaturan Ulang (*Reset*) Counter Jarak Jauh:** Dilengkapi tombol *push* (`V5`) pada dashboard Blynk untuk mengembalikan nilai hitungan total deteksi ke angka `0` kapan saja.

---

## Perbandingan Spesifikasi Kedua Sensor

| Aspek | KY-003 (Hall Effect Sensor) | KY-021 (Mini Reed Switch) |
| :--- | :--- | :--- |
| **Prinsip Kerja** | Efek Hall (komponen semikonduktor) | Kontak mekanik dua bilah logam di dalam tabung kaca |
| **Komponen Utama** | IC Hall Switch **A3144** | Tabung kaca *reed switch* + Resistor 10 kΩ (`103`) |
| **Sensitivitas Kutub** | **Unipolar** (hanya merespon kutub Selatan magnet) | **Non-polar** (merespon kutub Utara maupun Selatan) |
| **Karakteristik Respon** | Respon cepat dan tahan lama karena tanpa kontak fisik | Terdapat sedikit *contact bounce* saat bilah logam menutup |
| **Urutan Pin pada Modul** | `-` (GND) \| `+` (VCC) \| `S` (Signal) | `S` (Signal) \| `+` (VCC) \| `-` (GND) |
| **Indikator Lokal** | LED Internal ESP32 (`GPIO 2`) | LED Eksternal 5 mm (`GPIO 5`) |

> **Catatan Teknis:** Meskipun KY-003 sering dianggap sebagai sensor analog, modul yang menggunakan IC A3144 ini bekerja sebagai *digital switch* (keluaran *open-collector* dengan resistor *pull-up* bawaan). Oleh karena itu, penggunaan `digitalRead()` jauh lebih efisien dibandingkan `analogRead()` yang hanya menghasilkan nilai ekstrem `4095` atau `0`.

---

## Komponen Perangkat Keras
- 1x **ESP32 DevKit V1** (30 Pin)
- 1x Modul Sensor **KY-003** (Hall Effect IC A3144)
- 1x Modul Sensor **KY-021** (Mini Magnetic Reed Switch)
- 1x **LED Merah 5 mm** beserta Resistor **220 Ω**
- 1x **Buzzer Aktif 5V** (*Active-HIGH*)
- Breadboard dan kabel jumper secukupnya

---

## Rangkaian & Pemetaan Pin (Wiring)

| Komponen | Pin pada Modul | Pin pada ESP32 | Mode Pin | Keterangan |
| :--- | :--- | :--- | :--- | :--- |
| **KY-021 (Reed Switch)** | `S` / `+` / `-` | `GPIO 19` / `3V3` / `GND` | `INPUT_PULLUP` | Sensor magnetik kontak mekanik |
| **KY-003 (Hall Sensor)** | `-` / `+` / `S` | `GND` / `3V3` / `GPIO 21` | `INPUT_PULLUP` | Sensor efek Hall satu kutub |
| **LED Eksternal** | Anoda (+) / Katoda (-) | `GPIO 5` / `GND` | `OUTPUT` | Dipasang seri dengan resistor 220 Ω |
| **LED Internal** | Bawaan papan | `GPIO 2` | `OUTPUT` | Indikator deteksi sensor Hall |
| **Buzzer Aktif** | `+` / `-` | `GPIO 14` / `GND` | `OUTPUT` | Alarm peringatan suara |

> ⚠️ **Perhatian Pemasangan Kabel:** Urutan pin sinyal (`S`) dan ground (`-`) pada modul **KY-021** dan **KY-003** memiliki posisi yang saling berkebalikan. Mohon periksa kembali label pada masing-masing papan PCB sebelum menghubungkannya ke sumber daya `3V3`.

---

## Pengaturan Dashboard & Virtual Pin Blynk

Seluruh *datastream* diatur menggunakan tipe data **Integer** dengan interval pengiriman data setiap **500 ms**:

| Virtual Pin | Nama Datastream | Arah Data | Widget di Blynk | Rentang Nilai | Fungsi |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **`V0`** | Sensor Reed | `ESP32 → Blynk` | LED | `0 – 1` | Indikator status sensor KY-021 |
| **`V1`** | Sensor Hall | `ESP32 → Blynk` | LED | `0 – 1` | Indikator status sensor KY-003 |
| **`V2`** | Total Deteksi | `ESP32 → Blynk` | Label / Gauge | `0 – 9999` | Total hitungan magnet terdeteksi |
| **`V3`** | Manual LED | `Blynk → ESP32` | Switch | `0 – 1` | Tombol kendali LED Eksternal (`GPIO 5`) |
| **`V4`** | Manual Buzzer | `Blynk → ESP32` | Switch | `0 – 1` | Tombol kendali Buzzer Aktif (`GPIO 14`) |
| **`V5`** | Reset Counter | `Blynk → ESP32` | Button (Push) | `0 – 1` | Mengatur ulang nilai `totalDeteksi` ke `0` |

---

## Petunjuk Penggunaan Program
1. Buka file `ESP32_DualSensor_Blynk_new_1.ino` menggunakan aplikasi **Arduino IDE** (pastikan paket board **ESP32** serta pustaka **Blynk** sudah terpasang).
2. Sesuaikan Template ID, Auth Token Blynk, serta nama dan kata sandi jaringan Wi-Fi 2.4 GHz pada bagian awal kode:
   ```cpp
   #define BLYNK_TEMPLATE_ID "TEMPLATE_ID_ANDA"
   #define BLYNK_TEMPLATE_NAME "Dual Sensor Magnet"
   #define BLYNK_AUTH_TOKEN "AUTH_TOKEN_ANDA"

   char ssid[] = "NAMA_WIFI_ANDA";
   char pass[] = "PASSWORD_WIFI_ANDA";
