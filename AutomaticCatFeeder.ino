#include <Servo.h>
#include "RTClib.h"
Servo myServo;  // Membuat objek servo
RTC_DS3231 rtc;
char dataHari[7][12] = {"Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jum'at", "Sabtu"};
String hari;
int tanggal, bulan, tahun, jam, menit, detik;

void setup() {
  // Servo setup
  myServo.attach(10);  
  myServo.write(0);   
  // RTC setup
  Serial.begin(9600);
  if (!rtc.begin()) {
    Serial.println("RTC Tidak Ditemukan");
    Serial.flush();
    abort();
  }
  // Atur waktu RTC (gunakan salah satu sesuai kebutuhan)
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));  
  // rtc.adjust(DateTime(2024, 12, 4, 10, 0, 0));  
}

void loop() {
  // Membaca waktu dari RTC
  DateTime now = rtc.now();
  hari = dataHari[now.dayOfTheWeek()];
  tanggal = now.day();
  bulan = now.month();
  tahun = now.year();
  jam = now.hour();
  menit = now.minute();
  detik = now.second();
  // Menampilkan waktu di serial monitor
  Serial.println(String() + hari + ", " + tanggal + "-" + bulan + "-" + tahun);
  Serial.println(String() + jam + ":" + menit + ":" + detik);
  Serial.println();
  // Kondisi pemberian pakan
  if (jam == 15 && menit == 5 && detik == 1) {
    kasih_pakan();
  }
  if (jam == 15 && menit == 10 && detik == 1) {
    kasih_pakan();
  }
  delay(1000);  // Tunggu 1 detik sebelum iterasi berikutnya
}
// Fungsi untuk membuka servo (posisi 90°)
void openServo() {
  myServo.write(90);
  Serial.println("Servo Opened");
}
// Fungsi untuk menutup servo (posisi 0°)
void closeServo() {
  myServo.write(0);
  Serial.println("Servo Closed");
}

// Fungsi untuk memberikan pakan
void kasih_pakan() {
  Serial.println("Pakan diberikan");
  openServo();       // Buka servo
  delay(3000);       // Tunggu 3 detik
  closeServo();      // Tutup servo
}
