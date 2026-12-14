// 1. Data dari Blynk Console (ganti dengan milik Anda)
#define BLYNK_TEMPLATE_ID "TMPL6YnqbxyGn"
#define BLYNK_TEMPLATE_NAME "Dual Sensor Magnet"
#define BLYNK_AUTH_TOKEN "4-WopHQVvHIcrZ1X2huKHTRL2KEJQ8Y1"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// 2. Nama dan password WiFi (harus 2.4 GHz)
char ssid[] = "kusuma";
char pass[] = "12345678910";

// 3. Nomor Pin ESP32
int pinReed       = 19; // Sensor KY-021 (Reed Switch)
int pinHall       = 21; // Sensor KY-003 (Hall Effect)
int ledEksternal  = 5;  // LED Eksternal
int ledInternal   = 2;  // LED Internal ESP32
int pinBuzzer     = 14; // Buzzer

// 4. Variabel sederhana (semua pakai int: 0 = mati/tidak, 1 = nyala/ada)
int tombolLed     = 0;  // Status tombol LED dari Blynk
int tombolBuzzer  = 0;  // Status tombol Buzzer dari Blynk
int totalDeteksi  = 0;  // Jumlah magnet terdeteksi
int statusMagnetSebelumnya = 0; // Menyimpan status magnet sebelumnya

BlynkTimer timer;

// --- TERIMA PERINTAH DARI APLIKASI BLYNK ---

// V3: Tombol manual LED Eksternal
BLYNK_WRITE(V3) {
  tombolLed = param.asInt();
}

// V4: Tombol manual Buzzer
BLYNK_WRITE(V4) {
  tombolBuzzer = param.asInt();
}

// V5: Tombol Reset hitungan deteksi
BLYNK_WRITE(V5) {
  int tombolReset = param.asInt();
  if (tombolReset == 1) {
    totalDeteksi = 0;
    Blynk.virtualWrite(V2, totalDeteksi);
  }
}

// --- BACA SENSOR & KIRIM KE BLYNK (setiap 0.5 detik) ---
void bacaDanKirimData() {
  // Baca sensor (LOW artinya terdeteksi, diubah jadi 1 = terdeteksi, 0 = tidak)
  int statusReed = 0;
  int statusHall = 0;

  if (digitalRead(pinReed) == LOW) {
    statusReed = 1;
  }
  if (digitalRead(pinHall) == LOW) {
    statusHall = 1;
  }

  // Cek apakah salah satu sensor mendeteksi magnet
  int statusMagnet = 0;
  if (statusReed == 1 || statusHall == 1) {
    statusMagnet = 1;
  }

  // Hitung total deteksi (bertambah 1 saat magnet baru mendekat)
  if (statusMagnet == 1 && statusMagnetSebelumnya == 0) {
    totalDeteksi = totalDeteksi + 1;
  }
  statusMagnetSebelumnya = statusMagnet;

  // Nyalakan LED Eksternal jika sensor Reed aktif ATAU tombol Blynk ON
  if (statusReed == 1 || tombolLed == 1) {
    digitalWrite(ledEksternal, HIGH);
  } else {
    digitalWrite(ledEksternal, LOW);
  }

  // Nyalakan LED Internal jika sensor Hall aktif
  if (statusHall == 1) {
    digitalWrite(ledInternal, HIGH);
  } else {
    digitalWrite(ledInternal, LOW);
  }

  // Nyalakan Buzzer jika magnet terdeteksi ATAU tombol Buzzer Blynk ON
  if (statusMagnet == 1 || tombolBuzzer == 1) {
    digitalWrite(pinBuzzer, HIGH);
  } else {
    digitalWrite(pinBuzzer, LOW);
  }

  // Kirim data ke aplikasi Blynk
  Blynk.virtualWrite(V0, statusReed);
  Blynk.virtualWrite(V1, statusHall);
  Blynk.virtualWrite(V2, totalDeteksi);

  // Tampilkan di Serial Monitor
  Serial.print("Reed: ");
  Serial.print(statusReed);
  Serial.print(" | Hall: ");
  Serial.print(statusHall);
  Serial.print(" | Total: ");
  Serial.println(totalDeteksi);
}

void setup() {
  Serial.begin(115200);

  // Atur pin sebagai INPUT atau OUTPUT
  pinMode(pinReed, INPUT_PULLUP);
  pinMode(pinHall, INPUT_PULLUP);
  pinMode(ledEksternal, OUTPUT);
  pinMode(ledInternal, OUTPUT);
  pinMode(pinBuzzer, OUTPUT);

  // Matikan semua output di awal
  digitalWrite(ledEksternal, LOW);
  digitalWrite(ledInternal, LOW);
  digitalWrite(pinBuzzer, LOW);

  // Hubungkan ESP32 ke WiFi dan Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Jalankan fungsi bacaDanKirimData setiap 500 ms (0.5 detik)
  timer.setInterval(500L, bacaDanKirimData);
}

void loop() {
  Blynk.run();
  timer.run();
}
