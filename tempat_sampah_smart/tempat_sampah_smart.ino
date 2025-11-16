#include <Servo.h>

//pin definisi
#define TRIG_PIN 9
#define ECHO_PIN 8
#define SERVO_PIN 10

//objek servo
Servo myServo;

//konstanta jarak
const int distanceThreshold = 20;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  myServo.attach(SERVO_PIN);
  myServo.write(0);
}

void loop(){
  int distance = getDistance();

  if (distance > 0 && distance < distanceThreshold) {
    //jika jarak lebih kecil dari threshold,  buka tutup
    Serial.println("Objek terdeteksi. membuka tutupp");
    myServo.write(90);//buka tutup
    delay(3000);// tunggu 5 detik
    myServo.write(0);// tutup kembali
  }

  delay(100); //tunggu sebentar sebelum membaca lagi
}


//fungsi untuk menghitung jarak
int getDistance() {
  //kirim sinyal TRIG
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);


  //baca sinyal ECHO
  long duration = pulseIn(ECHO_PIN, HIGH);

  //hitung jarak (kecepatan suara = 34300 cm/s)
  int distance = duration * 0.034 / 2;

  return distance;
}

