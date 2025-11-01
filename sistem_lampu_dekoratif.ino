// --- Sistem Lampu Dekoratif ---
// Fitur: Button1 = pola bergantian, Button2 = 2 led nyala + 2 led berkedip

// Deklarasi pin led
int led1 = 2;
int led2 = 3;
int led3 = 4;
int led4 = 5;

// Deklarasi pin button dan potensiometer
int button1 = 8;   // button untuk pola bergantian
int button2 = 9;   // button untuk pola 2 LED nyala + 2 berkedip
int pot     = A5;  // potensiometer untuk kecepatan nyala

// Variabel kontrol
int mode = 0;       // 0 = awal, 1 = bergantian, 2 = kombinasi
int nilaiPot;
int delayTime;

void setup() {
  // Set pin led sebagai output
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);

  // Set button sebagai input
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  // Matikan semua led di awal
  matikanSemualed();
}

void loop() {
  // Baca nilai potensiometer (atur kecepatan)
  nilaiPot = analogRead(pot);
  delayTime = map(nilaiPot, 0, 1023, 800, 200);

  // Jika button 1 ditekan → mode bergantian
  if (digitalRead(button1) == LOW) {
    mode = 1;
    delay(250); 
  }

  // Jika button 2 ditekan → mode 2 led nyala + 2 led berkedip
  if (digitalRead(button2) == LOW) {
    mode = 2;
    delay(50);
  }

  // === mode 1: led menyala bergantian ===
  if (mode == 1) {
    digitalWrite(led1, HIGH); delay(250); digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH); delay(250); digitalWrite(led2, LOW);
    digitalWrite(led3, HIGH); delay(250); digitalWrite(led3, LOW);
    digitalWrite(led4, HIGH); delay(250); digitalWrite(led4, LOW);
  }

  // === mode 2: led1 & led2 nyala terus, led3 & led4 berkedip ===
  else if (mode == 2) {
    // led1 dan led2 tetap ON
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);

    // led3 dan led4 berkedip sesuai potensiometer
    digitalWrite(led3, HIGH);
    digitalWrite(led4, HIGH);
    delay(250);

    digitalWrite(led3, LOW);
    digitalWrite(led4, LOW);
    delay(250);
  }

  // Mode default: semua led mati
  else {
    matikanSemualed();
  }
}

// Fungsi untuk mematikan semua led
void matikanSemualed() {
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  digitalWrite(led4, LOW);
}
