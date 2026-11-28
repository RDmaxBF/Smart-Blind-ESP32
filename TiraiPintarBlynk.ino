#include <BlynkRpcClient.h>

// Wajib diletakkan paling atas sebelum #include <BlynkSimpleEsp32.h>
#define BLYNK_TEMPLATE_ID "Isi_Disini"
#define BLYNK_TEMPLATE_NAME "Isi_Disini"
#define BLYNK_AUTH_TOKEN "Isi_disini"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// Kredensial Wi-Fi (ESP32 hanya mendukung Wi-Fi 2.4GHz)
char ssid[] = "Isi";
char pass[] = "Isi";

// Definisi Pin Hardware
#define DHTPIN 4
#define DHTTYPE DHT11   // Ubah ke DHT11 jika memakai sensor DHT11
#define RELAY_PIN 5

// Pengaturan Relay (Active LOW)
const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

// Pengaturan Ambang Suhu (Histeresis)
const float SUHU_NYALA = 31.0;
const float SUHU_MATI  = 30.0;

// Variabel Status Sistem
bool modeOtomatis = true;  // Default menyala dalam mode otomatis
bool statusPompa  = false; // false = MATI, true = NYALA

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Fungsi helper untuk mengontrol fisik relay dan sinkronisasi status ke HP
void aturPompa(bool nyalakan) {
  if (statusPompa != nyalakan) {
    statusPompa = nyalakan;
    digitalWrite(RELAY_PIN, statusPompa ? RELAY_ON : RELAY_OFF);
    
    // Perbarui posisi tombol Switch V2 di aplikasi HP agar selalu sinkron
    Blynk.virtualWrite(V2, statusPompa ? 1 : 0);
    Serial.println(statusPompa ? ">> POMPA: NYALA" : ">> POMPA: MATI");
  }
}

// V1: Menerima perintah Switch Mode (1 = Otomatis, 0 = Manual)
BLYNK_WRITE(V1) {
  modeOtomatis = (param.asInt() == 1);
  Serial.println(modeOtomatis ? "Mode diubah ke: OTOMATIS" : "Mode diubah ke: MANUAL");
}

// V2: Menerima perintah Switch Kontrol Pompa Manual (1 = ON, 0 = OFF)
BLYNK_WRITE(V2) {
  int perintah = param.asInt();
  if (!modeOtomatis) {
    aturPompa(perintah == 1);
  } else {
    // Jika masih dalam mode otomatis, kembalikan posisi switch V2 ke kondisi pompa aktual
    Blynk.virtualWrite(V2, statusPompa ? 1 : 0);
    Serial.println("Abaikan tombol manual: Sistem sedang dalam Mode Otomatis!");
  }
}

// Sinkronisasi status terakhir dari server Blynk saat ESP32 baru terhubung
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V1);
  if (!modeOtomatis) {
    Blynk.syncVirtual(V2);
  }
}

// Fungsi pembacaan sensor & logika otomatis (dijalankan tiap 2 detik oleh BlynkTimer)
void bacaSuhuDanKontrol() {
  float suhu = dht.readTemperature();

  if (isnan(suhu)) {
    Serial.println("Gagal membaca sensor DHT!");
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.println(" °C");

  // Kirim nilai suhu ke Virtual Pin V0 di aplikasi Blynk
  Blynk.virtualWrite(V0, suhu);

  // Jalankan logika suhu hanya jika Mode Otomatis aktif
  if (modeOtomatis) {
    if (suhu >= SUHU_NYALA) {
      aturPompa(true);
    } else if (suhu <= SUHU_MATI) {
      aturPompa(false);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Menggantikan delay(2000) agar koneksi Blynk tidak terputus (non-blocking)
  timer.setInterval(2000L, bacaSuhuDanKontrol);
}

void loop() {
  Blynk.run();
  timer.run();
}