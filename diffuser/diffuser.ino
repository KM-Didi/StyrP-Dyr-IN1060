//Kode utviklet i lag med Gjermund Myrvang
//arduino.gjerdmundmyrvang.com 
#include <Servo.h>

Servo myservo; // servo-objekt for å kontrolle servoen

// setter pins
const int SERVO_PIN = 9;
const int TRIG_PIN = 5;
const int ECHO_PIN = 6;


enum State { // definerer to mulige states
  ON,
  OFF
};

State steamState = OFF; // starter av

int pos = 40; // servoens startposisjon, 40 grader
int cm = 0; // lagrer avstanden målt i cm
unsigned long lastUpdate = 0; // time riktig med millis()


void initServo() { // funksjon som initialiserer servoen
  myservo.attach(SERVO_PIN); // kobler servoen til pin 9
  myservo.write(pos); // flytter servo til startposisjon
  Serial.println("Servo er klar!"); // skriver meldinger til Serial Monitor
  Serial.print("Startposisjon: "); 
  Serial.println(pos);
}

void turnOnSteam(int steamDuration) { // funksjon som aktiverer diffuseren
  myservo.write(pos - 15); // flytter servo 15 grader bakover
  delay(steamDuration); // venter litt

  myservo.write(pos); // flytter servo tilbake til startposisjon 40 grader
  delay(steamDuration); // venter litt

  steamState = OFF; // setter tilstand tilbake til off
  Serial.print("Tilbake til startposisjon: "); 
  Serial.println(pos);
}

int microsecondsToCm(long microseconds) { // funksjon som konverterer mikrosekunder til cm
  return 0.01723 * microseconds; // ultralyd går fram og tilbake så vi bruker en konstant
}

int readUltrasonicDistance(int trigPin, int echoPin) { // funksjon som leser avstanden fra sensoren
  digitalWrite(trigPin, LOW); // seter trig lav
  delayMicroseconds(2); // venter litt

  digitalWrite(trigPin, HIGH); // sender HIGH-signal
  delayMicroseconds(10); // holder signalet høyt i 10 sek
  digitalWrite(trigPin, LOW); // stopper signalet, sensoren sender ultralyd

  long duration = pulseIn(echoPin, HIGH); // måler hvor lenge echo-signalet er HIGH => tiden lyden brukte frem og tilbake => målt avstand
  return microsecondsToCm(duration); 
}

void updateUltra() { // funksjon som oppdaterer sensor-logikken
  cm = readUltrasonicDistance(TRIG_PIN, ECHO_PIN); // leser avstand og lagrer i cm.

  switch (steamState) { // starter en switch
    case OFF: // når systemet er av
      if (cm <= 100) { // hvis noe er nærmerere sensoren enn 1 meter,
        steamState = ON; // skyller ut duft
        turnOnSteam(2000); // varer i 2 sek av gangen 
      } break;
    case ON: // når systemet er på
      if (cm > 100) { // hvis noe er lenger unna enn 1 meter,
        steamState = OFF; // slutter å skylle ut
      } break;
  }
}


void setup() {
  Serial.begin(9600); // starter Serial Monitor
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT);
  initServo(); // starter servo-oppsett
}

void loop() { // oppdaterer ultralydsensoren hver 
  unsigned long now = millis();
  if (now - lastUpdate >= 1000) {
    updateUltra();
    lastUpdate = now;
  }
}
