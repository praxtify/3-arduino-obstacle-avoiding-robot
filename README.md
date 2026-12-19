<a id="top"></a>

<div align="center">

<a href="https://youtu.be/aVRKdshWvJ8"><img src="docs/kapak.jpg" alt="Obstacle-avoiding robot — Praxtify · watch the video on YouTube" width="100%"></a>

### 🇬🇧 [English](#en) &nbsp;·&nbsp; 🇹🇷 [Türkçe](#tr) &nbsp;·&nbsp; 🇩🇪 [Deutsch](#de)

</div>

---

<a id="en"></a>

<div align="center">

🇬🇧 **English** &nbsp;·&nbsp; 🇹🇷 [Türkçe](#tr) &nbsp;·&nbsp; 🇩🇪 [Deutsch](#de)

# Obstacle-Avoiding Robot with Arduino · UNO R4 WiFi + L298N + HC-SR04

[![Watch the video tutorial on YouTube](https://img.shields.io/badge/Video_Tutorial-Watch_on_YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://youtu.be/aVRKdshWvJ8)
[![Website: praxtify.com](https://img.shields.io/badge/praxtify.com-Website-111111?style=for-the-badge)](https://praxtify.com)

**We put the sensor from our radar project on wheels.** The robot drives forward while the HC-SR04 measures the way ahead.
When an obstacle comes closer than 25 cm, it stops, backs up a little, turns the sensor right and left with the SG90 servo,
and turns toward the side with more free space.

[![Arduino](https://img.shields.io/badge/Arduino-UNO%20R4%20WiFi-00878F?logo=arduino&logoColor=white)](https://docs.arduino.cc/hardware/uno-r4-wifi/)
[![License: PolyForm Noncommercial](https://img.shields.io/badge/License-PolyForm%20Noncommercial-orange.svg)](LICENSE)
[![YouTube](https://img.shields.io/badge/YouTube-@praxtify-FF0000?logo=youtube&logoColor=white)](https://www.youtube.com/@praxtify)

</div>

<p align="center">
  <img src="docs/surus.gif" alt="The robot stops in front of the flowerpot, looks right and left, and turns toward the open side" width="720">
</p>

---

## Contents

- [What you'll learn](#what-youll-learn)
- [Hardware](#hardware)
- [Wiring](#wiring)
- [Upload the code](#upload-the-code)
- [Serial Monitor](#serial-monitor)
- [Project structure](#project-structure)
- [How it works](#how-it-works)
- [Try it yourself](#try-it-yourself)
- [Credits and licenses](#credits-and-licenses)
- [Praxtify](#praxtify)

## What you'll learn

| Topic | In this project |
|---|---|
| Motor driver | Speed (PWM on ENA/ENB) and direction (IN1–IN4) of two DC motors with the L298N |
| Ultrasonic measurement | A 10 µs trigger pulse, echo time with `pulseIn`, centimetres from the speed of sound |
| Decision logic | Stop → back up → look both ways → turn toward the open side |
| Servo control | Turning the sensor to 30° (right) and 150° (left) with the `Servo` library |

The whole Arduino code is **a single file, 86 lines**: [`engel_robot/engel_robot.ino`](engel_robot/engel_robot.ino). It is identical to the code explained in the [video](https://youtu.be/aVRKdshWvJ8) (audio in English, Turkish and German).

## Hardware

| Part | Role |
|---|---|
| **2WD robot chassis kit** | Acrylic plate, 2 × TT gear motors, 2 × wheels, caster wheel |
| **L298N motor driver** | Drives both motors: speed with PWM, direction with two pins per motor |
| **Arduino UNO R4 WiFi** | Measures, decides and drives the motors and the servo |
| **2 × 18650 battery holder** + 2 cells | Powers the motors (L298N 12V input) and the Arduino (VIN) |
| **SG90 micro servo** | Turns the sensor right and left |
| **HC-SR04 ultrasonic sensor** + acrylic holder | Measures the distance ahead (about 2–400 cm) |
| **Mini breadboard** | Distributes the 5 V and GND rails |
| Jumper wires + 3-pin header | Connections |

The servo, sensor and pins are the same as in [2-arduino-radar](https://github.com/praxtify/2-arduino-radar): if you built the radar,
you can move that part straight onto the robot.

## Wiring

<p align="center"><img src="docs/baglanti.jpg" alt="Speed and direction pins: ENA→D5 · ENB→D6, IN1→D7 · IN2→D8, IN3→D12 · IN4→D13" width="720"></p>

| From | To | Note |
|---|---|---|
| Left motor (2 wires) | L298N **OUT1 · OUT2** | |
| Right motor (2 wires) | L298N **OUT3 · OUT4** | |
| Battery red (+) | L298N **12V** | |
| Battery black (−) | L298N **GND** | |
| L298N **GND** | Arduino **GND** | common ground |
| L298N **12V** | Arduino **VIN** | the Arduino runs on the batteries |
| L298N **ENA** · **ENB** | Arduino **D5** · **D6** | remove the ENA/ENB jumpers first (speed = PWM) |
| L298N **IN1** · **IN2** | Arduino **D7** · **D8** | left motor direction |
| L298N **IN3** · **IN4** | Arduino **D12** · **D13** | right motor direction |
| Arduino **5V** | Breadboard **+** rail | red |
| Arduino **GND** | Breadboard **−** rail | black |
| SG90 brown · red · orange | **−** rail · **+** rail · Arduino **D11** | via the 3-pin header |
| HC-SR04 **VCC** · **GND** | **+** rail · **−** rail | |
| HC-SR04 **Trig** · **Echo** | Arduino **D9** · **D10** | same as the radar |

<p align="center"><img src="docs/robot-hazir.jpg" alt="The finished robot: batteries in, the Arduino's ON light is on" width="720"></p>

> [!TIP]
> - If a motor turns the wrong way, swap its two wires on the OUT terminals.
> - `DONUS_MS` (450 ms ≈ 90°) depends on the batteries and the floor: if the robot turns too much or too little, adjust it.
> - Upload the code with the robot lifted off the table (or the batteries removed): the wheels start turning right away.

## Upload the code

With the Arduino IDE: install *Arduino UNO R4 Boards* from the **Boards Manager** (the `Servo` library ships with the IDE; if it is missing,
install it from the **Library Manager**), open `engel_robot/engel_robot.ino`, select *Arduino UNO R4 WiFi* as the board and upload.

From the command line ([arduino-cli](https://arduino.github.io/arduino-cli/)):

```bash
git clone https://github.com/praxtify/3-arduino-obstacle-avoiding-robot.git
cd 3-arduino-obstacle-avoiding-robot

arduino-cli core install arduino:renesas_uno
arduino-cli lib install Servo

arduino-cli compile -b arduino:renesas_uno:unor4wifi engel_robot
arduino-cli upload  -b arduino:renesas_uno:unor4wifi -p <PORT> engel_robot   # Windows: COM3 · Linux: /dev/ttyACM0
```

Build output: **21%** of program storage (56,300 / 262,144 bytes).

Tested with: arduino-cli 1.5 · Arduino UNO R4 Boards 1.6.0 · Servo 1.3.0.

## Serial Monitor

With the USB cable connected, open the Serial Monitor at **115200 baud**. Each forward measurement is an `on,<cm>` line
(*ön* = front); at every obstacle the two side measurements follow as `sag,<cm>,sol,<cm>` (*sağ* = right, *sol* = left):

```text
on,29
on,27
on,25
sag,51,sol,72
on,101
```

Here the robot stops at 25 cm in front of the flowerpot, measures 51 cm on the right and 72 cm on the left, and turns left.
[`ornek-seri.txt`](ornek-seri.txt) is the full serial output of the drive in the video (202 lines, 7 obstacles).

<p align="center"><img src="docs/karar.jpg" alt="Decision: right 51 cm, left 72 cm → turn left" width="720"></p>

> [!NOTE]
> Code comments and identifiers are in Turkish: `mesafeOlc` = measure distance, `motorlar` = motors, `bak` = look,
> `sol` / `sag` / `on` = left / right / front, `ESIK` = threshold, `HIZ` = speed, `GERI_MS` = back-up time, `DONUS_MS` = turn time.

## Project structure

```text
3-arduino-obstacle-avoiding-robot/
├── engel_robot/
│   └── engel_robot.ino     # Arduino code (as in the video)
├── ornek-seri.txt          # serial output of the drive in the video
├── docs/                   # README images
└── LICENSE                 # PolyForm Noncommercial (project code)
```

## How it works

### 1 · Pins and settings

```cpp
const int ENA = 5;                          // sol motor hızı (PWM)
const int IN1 = 7;                          // sol motor yönü
const int IN2 = 8;
const int ENB = 6;                          // sağ motor hızı (PWM)
const int IN3 = 12;                         // sağ motor yönü
const int IN4 = 13;

const int HIZ = 170;                        // ileri hız (0-255)
const int DONUS_HIZ = 180;                  // yerinde dönüş hızı
const int ESIK = 25;                        // bu mesafeden yakın engel varsa dur (cm)
const int GERI_MS = 300;                    // durunca biraz geri
const int DONUS_MS = 450;                   // ~90° dönüş süresi
```

ENA and ENB set the motors' speed (PWM), IN1–IN4 their direction. The robot drives forward at 170/255, stops for obstacles closer than
25 cm, backs up for 300 ms and turns on the spot for 450 ms (about 90°).

### 2 · `mesafeOlc()`: the same measurement as the radar

```cpp
  long sure = pulseIn(ECHO, HIGH, 30000);   // yankı süresi (µs), 30 ms'de vazgeç
  if (sure == 0) return 400;                // yankı yok: önü açık say
  return sure * 0.0343 / 2;                 // ses 0,0343 cm/µs; yol iki kat → cm
```

A 10 µs pulse on Trig, the echo time from `pulseIn`, divided by two for the round trip:

$$d\,[\text{cm}] = \frac{t\,[\mu s] \times 0.0343}{2}$$

One difference from the radar: if no echo arrives within 30 ms, the function returns **400** instead of 0. For the robot, "no echo" means "the way is clear".

### 3 · `motorlar(sol, sag)`: sign = direction, size = speed

```cpp
void motorlar(int sol, int sag) {           // -255 … 255: eksi = geri
  digitalWrite(IN1, sol > 0);  digitalWrite(IN2, sol < 0);
  digitalWrite(IN3, sag > 0);  digitalWrite(IN4, sag < 0);
  analogWrite(ENA, abs(sol));
  analogWrite(ENB, abs(sag));
}
```

Each motor gets a value from −255 to +255. The sign sets the IN pins (forward / backward), the absolute value is the PWM on ENA/ENB.
`motorlar(170, 170)` drives forward, `motorlar(-180, 180)` turns left on the spot, `motorlar(0, 0)` stops.

### 4 · `bak(aci)`: turn, settle, measure

```cpp
int bak(int aci) {                          // sensörü çevir, otur, ölç
  servo.write(aci);
  delay(350);
  return mesafeOlc();
}
```

### 5 · Loop: the decision

```cpp
  int on = mesafeOlc();
  if (on > ESIK) {                          // yol açık: ileri
    motorlar(HIZ, HIZ);
    delay(60);
    return;
  }
  motorlar(0, 0);                           // engel: dur
  ...
  int sag = bak(30);                        // sağa bak
  int sol = bak(150);                       // sola bak
  if (sol > sag) motorlar(-DONUS_HIZ, DONUS_HIZ);   // sola dön
  else           motorlar(DONUS_HIZ, -DONUS_HIZ);   // sağa dön
```

While the way is clear, the loop measures more than 15 times a second and keeps driving. At an obstacle it stops, backs up, looks right (30°)
and left (150°), and turns toward the larger distance. The whole manoeuvre takes about 1.7 seconds; then the loop starts over.

## Try it yourself

- Set `ESIK` to 15 and 40: how does the robot's path through the room change?
- Instead of a fixed `DONUS_MS`, keep turning until the front distance is greater than `ESIK`.
- If both sides are below `ESIK`, turn 180° (a dead end).
- Slow down as the obstacle gets closer: make the speed proportional to the front distance.

## Credits and licenses

> **Noncommercial use only.** You may use, study and modify this project for personal, educational and research purposes. Commercial use (selling it, or using it in paid products, courses or services) is not permitted without our written permission. Contact us via [praxtify.com](https://praxtify.com).

The **project code** in this repo ([`engel_robot.ino`](engel_robot/engel_robot.ino)) is released under the [PolyForm Noncommercial 1.0.0 license](LICENSE).
The libraries used come with their own licenses and are not included in the repo:

| Component | Source | License | Installation |
|---|---|---|---|
| **Servo** Arduino library | [arduino-libraries/Servo](https://github.com/arduino-libraries/Servo) | LGPL-2.1 | ships with the IDE / Library Manager |
| **Arduino UNO R4 Boards** core | [arduino/ArduinoCore-renesas](https://github.com/arduino/ArduinoCore-renesas) | MIT | Boards Manager |

The 3D models in the images are for illustration only and are not part of the repo. The cables, the room and the objects were modelled
in Blender by Praxtify; the Arduino UNO R4 WiFi, the 18650 battery holder and the HC-SR04 acrylic holder come from the
[GrabCAD](https://grabcad.com/library) community. The following models are used under the [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/)
license (placed in the scene, scaled and rendered):

| Model | Author | Source |
|---|---|---|
| Kit Chassi 2WD | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/kit-chassi-2wd-13f86020ae754a48ab2567138b8d31cb) |
| Driver Ponte H L298N | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/driver-ponte-h-l298n-d0855802156c46539d7c2eaf96600c16) |
| Servomotor SG90 | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/servomotor-sg90-863b04f543a94b82ad5f660aafd997de) |
| HC-SR04 | [peddintiudaykiran176](https://sketchfab.com/peddintiudaykiran176) | [Sketchfab](https://sketchfab.com/3d-models/hc-sr04-e8a6adcef8fd4f45bf27b8d7718ed489) |

## Praxtify

**Turning theory into practice.** We teach robotics, embedded systems and AI step by step, with working code.
For this project's video and new projects:

<p align="center">
  <a href="https://praxtify.com"><img src="https://img.shields.io/badge/praxtify.com-Web-111111?style=for-the-badge" alt="praxtify.com"></a>
  <a href="https://www.youtube.com/@praxtify"><img src="https://img.shields.io/badge/YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white" alt="YouTube"></a>
  <a href="https://www.instagram.com/praxtify"><img src="https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white" alt="Instagram"></a>
  <a href="https://www.tiktok.com/@praxtify"><img src="https://img.shields.io/badge/TikTok-000000?style=for-the-badge&logo=tiktok&logoColor=white" alt="TikTok"></a>
  <a href="https://x.com/praxtify"><img src="https://img.shields.io/badge/X-000000?style=for-the-badge&logo=x&logoColor=white" alt="X"></a>
  <a href="https://www.threads.net/@praxtify"><img src="https://img.shields.io/badge/Threads-000000?style=for-the-badge&logo=threads&logoColor=white" alt="Threads"></a>
  <a href="https://www.linkedin.com/company/praxtify"><img src="https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn"></a>
  <a href="https://www.facebook.com/praxtify"><img src="https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook"></a>
  <a href="https://www.pinterest.com/praxtify"><img src="https://img.shields.io/badge/Pinterest-BD081C?style=for-the-badge&logo=pinterest&logoColor=white" alt="Pinterest"></a>
</p>

For questions, bugs or suggestions, open an [issue](../../issues). If you like the project, don't forget to give it a ⭐!

**Previous project in the series:** [2-arduino-radar](https://github.com/praxtify/2-arduino-radar): mapping the desk with a servo and an ultrasonic sensor.

**Next project in the series:** a line-following robot that follows a black line with infrared sensors. Coming very soon.

<p align="right"><a href="#top">↑ Back to top</a></p>

---

<a id="tr"></a>

<div align="center">

🇬🇧 [English](#en) &nbsp;·&nbsp; 🇹🇷 **Türkçe** &nbsp;·&nbsp; 🇩🇪 [Deutsch](#de)

# Arduino ile Engelden Kaçan Robot · UNO R4 WiFi + L298N + HC-SR04

[![Video anlatımı YouTube'da izle](https://img.shields.io/badge/Video_Anlat%C4%B1m-YouTube%27da_%C4%B0zle-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://youtu.be/aVRKdshWvJ8)
[![Web sitesi: praxtify.com](https://img.shields.io/badge/praxtify.com-Web_Sitesi-111111?style=for-the-badge)](https://praxtify.com)

**Radar projemizdeki sensörü tekerleklere bindirdik.** Robot ileri giderken HC-SR04 önünü ölçer. Engel 25 cm'den yakına gelince
durur, biraz geri çekilir, SG90 servoyla sensörü sağa ve sola çevirir ve hangi taraf daha boşsa o yöne döner.

[![Arduino](https://img.shields.io/badge/Arduino-UNO%20R4%20WiFi-00878F?logo=arduino&logoColor=white)](https://docs.arduino.cc/hardware/uno-r4-wifi/)
[![Lisans: PolyForm Noncommercial](https://img.shields.io/badge/Lisans-PolyForm%20Noncommercial-orange.svg)](LICENSE)
[![YouTube](https://img.shields.io/badge/YouTube-@praxtify-FF0000?logo=youtube&logoColor=white)](https://www.youtube.com/@praxtify)

</div>

<p align="center">
  <img src="docs/surus.gif" alt="Robot saksının önünde duruyor, sağa ve sola bakıyor, boş tarafa dönüyor" width="720">
</p>

---

## İçindekiler

- [Neler öğreneceksin](#neler-öğreneceksin)
- [Donanım](#donanım)
- [Bağlantı](#bağlantı)
- [Kodu yükle](#kodu-yükle)
- [Seri Monitör](#seri-monitör)
- [Proje yapısı](#proje-yapısı)
- [Nasıl çalışıyor](#nasıl-çalışıyor)
- [Kendin dene](#kendin-dene)
- [Teşekkür ve lisanslar](#teşekkür-ve-lisanslar)
- [Praxtify](#praxtify-1)

## Neler öğreneceksin

| Konu | Bu projede |
|---|---|
| Motor sürücü | L298N ile iki DC motorun hızı (ENA/ENB'de PWM) ve yönü (IN1–IN4) |
| Ultrasonik ölçüm | 10 µs tetik darbesi, `pulseIn` ile yankı süresi, ses hızından santimetre |
| Karar mantığı | Dur → geri çekil → iki yana bak → boş tarafa dön |
| Servo kontrolü | `Servo` kütüphanesiyle sensörü 30°'ye (sağ) ve 150°'ye (sol) çevirmek |

Arduino kodunun tamamı **tek dosya, 86 satır**: [`engel_robot/engel_robot.ino`](engel_robot/engel_robot.ino). [Videoda](https://youtu.be/aVRKdshWvJ8) anlatılan kodla birebir aynıdır (Türkçe, İngilizce ve Almanca ses).

## Donanım

| Parça | Görevi |
|---|---|
| **2WD robot şase kiti** | Akrilik plaka, 2 × TT redüktörlü motor, 2 × teker, sarhoş teker |
| **L298N motor sürücü** | İki motoru sürer: hız PWM ile, yön motor başına iki pinle |
| **Arduino UNO R4 WiFi** | Ölçer, karar verir, motorları ve servoyu yönetir |
| **2 × 18650 pil yuvası** + 2 pil | Motorları (L298N 12V girişi) ve Arduino'yu (VIN) besler |
| **SG90 mikro servo** | Sensörü sağa ve sola çevirir |
| **HC-SR04 ultrasonik sensör** + akrilik tutucu | Önündeki mesafeyi ölçer (yaklaşık 2–400 cm) |
| **Mini breadboard** | 5 V ve GND hatlarını dağıtır |
| Jumper kablolar + 3'lü pin başlığı | Bağlantılar |

Servo, sensör ve pinler [2-arduino-radar](https://github.com/praxtify/2-arduino-radar) ile aynı: radarı kurduysan o kısmı doğrudan robota taşıyabilirsin.

## Bağlantı

<p align="center"><img src="docs/baglanti.jpg" alt="Hız ve yön pinleri: ENA→D5 · ENB→D6, IN1→D7 · IN2→D8, IN3→D12 · IN4→D13" width="720"></p>

| Nereden | Nereye | Not |
|---|---|---|
| Sol motor (2 kablo) | L298N **OUT1 · OUT2** | |
| Sağ motor (2 kablo) | L298N **OUT3 · OUT4** | |
| Pil kırmızı (+) | L298N **12V** | |
| Pil siyah (−) | L298N **GND** | |
| L298N **GND** | Arduino **GND** | ortak toprak |
| L298N **12V** | Arduino **VIN** | Arduino pilden beslenir |
| L298N **ENA** · **ENB** | Arduino **D5** · **D6** | önce ENA/ENB köprülerini çıkar (hız = PWM) |
| L298N **IN1** · **IN2** | Arduino **D7** · **D8** | sol motorun yönü |
| L298N **IN3** · **IN4** | Arduino **D12** · **D13** | sağ motorun yönü |
| Arduino **5V** | Breadboard **+** hat | kırmızı |
| Arduino **GND** | Breadboard **−** hat | siyah |
| SG90 kahverengi · kırmızı · turuncu | **−** hat · **+** hat · Arduino **D11** | 3'lü pin başlığı üzerinden |
| HC-SR04 **VCC** · **GND** | **+** hat · **−** hat | |
| HC-SR04 **Trig** · **Echo** | Arduino **D9** · **D10** | radardakiyle aynı |

<p align="center"><img src="docs/robot-hazir.jpg" alt="Robot hazır: piller takıldı, Arduino'nun ON ışığı yandı" width="720"></p>

> [!TIP]
> - Bir motor ters dönüyorsa OUT klemensindeki iki kablosunun yerini değiştir.
> - `DONUS_MS` (450 ms ≈ 90°) pile ve zemine göre değişir: robot fazla ya da az dönüyorsa ayarla.
> - Kodu yüklerken robotu masadan kaldır (ya da pilleri çıkar): tekerlekler hemen dönmeye başlar.

## Kodu yükle

Arduino IDE ile: **Kart Yöneticisi**'nden *Arduino UNO R4 Boards* paketini kur (`Servo` kütüphanesi IDE ile gelir; yoksa
**Kütüphane Yöneticisi**'nden kur), `engel_robot/engel_robot.ino` dosyasını aç, kart olarak *Arduino UNO R4 WiFi* seç ve yükle.

Komut satırından ([arduino-cli](https://arduino.github.io/arduino-cli/)):

```bash
git clone https://github.com/praxtify/3-arduino-obstacle-avoiding-robot.git
cd 3-arduino-obstacle-avoiding-robot

arduino-cli core install arduino:renesas_uno
arduino-cli lib install Servo

arduino-cli compile -b arduino:renesas_uno:unor4wifi engel_robot
arduino-cli upload  -b arduino:renesas_uno:unor4wifi -p <PORT> engel_robot   # Windows: COM3 · Linux: /dev/ttyACM0
```

Derleme çıktısı: program alanının **%21**'i (56.300 / 262.144 bayt).

Test edilen sürümler: arduino-cli 1.5 · Arduino UNO R4 Boards 1.6.0 · Servo 1.3.0.

## Seri Monitör

USB kablosu takılıyken Seri Monitör'ü **115200 baud** ile aç. Her ileri ölçüm bir `on,<cm>` satırıdır; her engelde iki yan ölçüm
`sag,<cm>,sol,<cm>` olarak gelir:

```text
on,29
on,27
on,25
sag,51,sol,72
on,101
```

Burada robot saksıya 25 cm kala duruyor, sağda 51 cm, solda 72 cm ölçüyor ve sola dönüyor.
[`ornek-seri.txt`](ornek-seri.txt), videodaki sürüşün tam seri port çıktısıdır (202 satır, 7 engel).

<p align="center"><img src="docs/karar.jpg" alt="Karar: sağ 51 cm, sol 72 cm → sola dön" width="720"></p>

## Proje yapısı

```text
3-arduino-obstacle-avoiding-robot/
├── engel_robot/
│   └── engel_robot.ino     # Arduino kodu (videodaki gibi)
├── ornek-seri.txt          # videodaki sürüşün seri port çıktısı
├── docs/                   # README görselleri
└── LICENSE                 # PolyForm Noncommercial (proje kodu)
```

## Nasıl çalışıyor

### 1 · Pinler ve ayarlar

```cpp
const int ENA = 5;                          // sol motor hızı (PWM)
const int IN1 = 7;                          // sol motor yönü
const int IN2 = 8;
const int ENB = 6;                          // sağ motor hızı (PWM)
const int IN3 = 12;                         // sağ motor yönü
const int IN4 = 13;

const int HIZ = 170;                        // ileri hız (0-255)
const int DONUS_HIZ = 180;                  // yerinde dönüş hızı
const int ESIK = 25;                        // bu mesafeden yakın engel varsa dur (cm)
const int GERI_MS = 300;                    // durunca biraz geri
const int DONUS_MS = 450;                   // ~90° dönüş süresi
```

ENA ve ENB motorların hızını (PWM), IN1–IN4 yönünü belirler. Robot 170/255 hızla ileri gider, 25 cm'den yakın engelde durur,
300 ms geri gider ve 450 ms yerinde döner (yaklaşık 90°).

### 2 · `mesafeOlc()`: radardakiyle aynı ölçüm

```cpp
  long sure = pulseIn(ECHO, HIGH, 30000);   // yankı süresi (µs), 30 ms'de vazgeç
  if (sure == 0) return 400;                // yankı yok: önü açık say
  return sure * 0.0343 / 2;                 // ses 0,0343 cm/µs; yol iki kat → cm
```

Trig'e 10 µs darbe, `pulseIn` ile yankı süresi, gidiş-dönüş için ikiye bölme:

$$d\,[\text{cm}] = \frac{t\,[\mu s] \times 0.0343}{2}$$

Radardan tek farkı: 30 ms içinde yankı gelmezse fonksiyon 0 yerine **400** döndürür. Robot için "yankı yok", "yol açık" demektir.

### 3 · `motorlar(sol, sag)`: işaret = yön, büyüklük = hız

```cpp
void motorlar(int sol, int sag) {           // -255 … 255: eksi = geri
  digitalWrite(IN1, sol > 0);  digitalWrite(IN2, sol < 0);
  digitalWrite(IN3, sag > 0);  digitalWrite(IN4, sag < 0);
  analogWrite(ENA, abs(sol));
  analogWrite(ENB, abs(sag));
}
```

Her motor −255 ile +255 arasında bir değer alır. İşaret IN pinlerini (ileri / geri), mutlak değer ENA/ENB'deki PWM'i belirler.
`motorlar(170, 170)` ileri gider, `motorlar(-180, 180)` yerinde sola döner, `motorlar(0, 0)` durur.

### 4 · `bak(aci)`: çevir, otur, ölç

```cpp
int bak(int aci) {                          // sensörü çevir, otur, ölç
  servo.write(aci);
  delay(350);
  return mesafeOlc();
}
```

### 5 · Döngü: karar

```cpp
  int on = mesafeOlc();
  if (on > ESIK) {                          // yol açık: ileri
    motorlar(HIZ, HIZ);
    delay(60);
    return;
  }
  motorlar(0, 0);                           // engel: dur
  ...
  int sag = bak(30);                        // sağa bak
  int sol = bak(150);                       // sola bak
  if (sol > sag) motorlar(-DONUS_HIZ, DONUS_HIZ);   // sola dön
  else           motorlar(DONUS_HIZ, -DONUS_HIZ);   // sağa dön
```

Yol açıkken döngü saniyede 15'ten fazla ölçer ve ilerler. Engelde durur, geri çekilir, sağa (30°) ve sola (150°) bakar,
mesafesi büyük olan tarafa döner. Bu manevranın tamamı yaklaşık 1,7 saniye sürer; sonra döngü baştan başlar.

## Kendin dene

- `ESIK`'i 15 ve 40 yap: robotun odadaki yolu nasıl değişiyor?
- Sabit `DONUS_MS` yerine, ön mesafe `ESIK`'ten büyük olana kadar dönmeye devam et.
- İki taraf da `ESIK`'ten küçükse 180° dön (çıkmaz sokak).
- Engel yaklaştıkça yavaşla: hızı ön mesafeyle orantılı yap.

## Teşekkür ve lisanslar

> **Yalnızca ticari olmayan kullanım.** Bu projeyi kişisel, eğitim ve araştırma amaçlarıyla kullanabilir, inceleyebilir ve değiştirebilirsiniz. Ticari kullanım (satış ya da ücretli ürün, kurs veya hizmetlerde kullanım) yazılı iznimiz olmadan yasaktır. İzin için [praxtify.com](https://praxtify.com) üzerinden bize ulaşın.

Bu repodaki **proje kodu** ([`engel_robot.ino`](engel_robot/engel_robot.ino)) [PolyForm Noncommercial 1.0.0 lisansı](LICENSE) ile yayımlanır.
Kullanılan kütüphaneler kendi lisanslarıyla gelir ve repoya dahil değildir:

| Bileşen | Kaynak | Lisans | Kurulum |
|---|---|---|---|
| **Servo** Arduino kütüphanesi | [arduino-libraries/Servo](https://github.com/arduino-libraries/Servo) | LGPL-2.1 | IDE ile gelir / Kütüphane Yöneticisi |
| **Arduino UNO R4 Boards** çekirdeği | [arduino/ArduinoCore-renesas](https://github.com/arduino/ArduinoCore-renesas) | MIT | Kart Yöneticisi |

Görsellerdeki 3B modeller yalnız anlatım içindir, repoya dahil değildir. Kablolar, oda ve eşyalar Praxtify tarafından Blender'da
modellendi; Arduino UNO R4 WiFi, 18650 pil yuvası ve HC-SR04 akrilik tutucu [GrabCAD](https://grabcad.com/library) topluluğundan.
Şu modeller [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) lisansıyla kullanıldı (sahneye yerleştirildi, ölçeklendi ve render edildi):

| Model | Yazar | Kaynak |
|---|---|---|
| Kit Chassi 2WD | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/kit-chassi-2wd-13f86020ae754a48ab2567138b8d31cb) |
| Driver Ponte H L298N | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/driver-ponte-h-l298n-d0855802156c46539d7c2eaf96600c16) |
| Servomotor SG90 | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/servomotor-sg90-863b04f543a94b82ad5f660aafd997de) |
| HC-SR04 | [peddintiudaykiran176](https://sketchfab.com/peddintiudaykiran176) | [Sketchfab](https://sketchfab.com/3d-models/hc-sr04-e8a6adcef8fd4f45bf27b8d7718ed489) |

## Praxtify

**Teoriyi Pratiğe Dönüştürüyoruz.** Robotik, gömülü sistemler ve yapay zekâyı, çalışan kodla adım adım öğretiyoruz.
Bu projenin videosu ve yeni projeler için:

<p align="center">
  <a href="https://praxtify.com"><img src="https://img.shields.io/badge/praxtify.com-Web-111111?style=for-the-badge" alt="praxtify.com"></a>
  <a href="https://www.youtube.com/@praxtify"><img src="https://img.shields.io/badge/YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white" alt="YouTube"></a>
  <a href="https://www.instagram.com/praxtify"><img src="https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white" alt="Instagram"></a>
  <a href="https://www.tiktok.com/@praxtify"><img src="https://img.shields.io/badge/TikTok-000000?style=for-the-badge&logo=tiktok&logoColor=white" alt="TikTok"></a>
  <a href="https://x.com/praxtify"><img src="https://img.shields.io/badge/X-000000?style=for-the-badge&logo=x&logoColor=white" alt="X"></a>
  <a href="https://www.threads.net/@praxtify"><img src="https://img.shields.io/badge/Threads-000000?style=for-the-badge&logo=threads&logoColor=white" alt="Threads"></a>
  <a href="https://www.linkedin.com/company/praxtify"><img src="https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn"></a>
  <a href="https://www.facebook.com/praxtify"><img src="https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook"></a>
  <a href="https://www.pinterest.com/praxtify"><img src="https://img.shields.io/badge/Pinterest-BD081C?style=for-the-badge&logo=pinterest&logoColor=white" alt="Pinterest"></a>
</p>

Soru, hata ya da öneri için bir [issue](../../issues) aç. Projeyi beğendiysen ⭐ vermeyi unutma!

**Serinin önceki projesi:** [2-arduino-radar](https://github.com/praxtify/2-arduino-radar): servo ve ultrasonik sensörle masanın radarı.

**Serinin sıradaki projesi:** çizgi izleyen robot: kızılötesi sensörlerle siyah çizgiyi takip ediyor. Çok yakında.

<p align="right"><a href="#top">↑ Başa dön</a></p>

---

<a id="de"></a>

<div align="center">

🇬🇧 [English](#en) &nbsp;·&nbsp; 🇹🇷 [Türkçe](#tr) &nbsp;·&nbsp; 🇩🇪 **Deutsch**

# Hindernisvermeidender Roboter mit Arduino · UNO R4 WiFi + L298N + HC-SR04

[![Video-Tutorial auf YouTube ansehen](https://img.shields.io/badge/Video--Tutorial-Auf_YouTube_ansehen-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://youtu.be/aVRKdshWvJ8)
[![Website: praxtify.com](https://img.shields.io/badge/praxtify.com-Website-111111?style=for-the-badge)](https://praxtify.com)

**Wir haben den Sensor aus unserem Radarprojekt auf Räder gesetzt.** Der Roboter fährt vorwärts, während der HC-SR04 nach vorne misst.
Kommt ein Hindernis näher als 25 cm, hält er an, setzt ein Stück zurück, dreht den Sensor mit dem SG90-Servo nach rechts und links
und biegt zu der Seite ab, auf der mehr Platz ist.

[![Arduino](https://img.shields.io/badge/Arduino-UNO%20R4%20WiFi-00878F?logo=arduino&logoColor=white)](https://docs.arduino.cc/hardware/uno-r4-wifi/)
[![Lizenz: PolyForm Noncommercial](https://img.shields.io/badge/Lizenz-PolyForm%20Noncommercial-orange.svg)](LICENSE)
[![YouTube](https://img.shields.io/badge/YouTube-@praxtify-FF0000?logo=youtube&logoColor=white)](https://www.youtube.com/@praxtify)

</div>

<p align="center">
  <img src="docs/surus.gif" alt="Der Roboter hält vor dem Blumentopf, schaut nach rechts und links und biegt zur freien Seite ab" width="720">
</p>

---

## Inhalt

- [Was du lernst](#was-du-lernst)
- [Hardware](#hardware-1)
- [Verkabelung](#verkabelung)
- [Code hochladen](#code-hochladen)
- [Serieller Monitor](#serieller-monitor)
- [Projektstruktur](#projektstruktur)
- [So funktioniert es](#so-funktioniert-es)
- [Probier es selbst](#probier-es-selbst)
- [Danksagung und Lizenzen](#danksagung-und-lizenzen)
- [Praxtify](#praxtify-2)

## Was du lernst

| Thema | In diesem Projekt |
|---|---|
| Motortreiber | Geschwindigkeit (PWM an ENA/ENB) und Richtung (IN1–IN4) zweier DC-Motoren mit dem L298N |
| Ultraschallmessung | 10-µs-Triggerimpuls, Echozeit mit `pulseIn`, Zentimeter aus der Schallgeschwindigkeit |
| Entscheidungslogik | Anhalten → zurücksetzen → in beide Richtungen schauen → zur freien Seite abbiegen |
| Servosteuerung | Den Sensor mit der `Servo`-Bibliothek auf 30° (rechts) und 150° (links) drehen |

Der gesamte Arduino-Code ist **eine einzige Datei mit 86 Zeilen**: [`engel_robot/engel_robot.ino`](engel_robot/engel_robot.ino). Er ist identisch mit dem Code aus dem [Video](https://youtu.be/aVRKdshWvJ8) (Ton auf Deutsch, Englisch und Türkisch).

## Hardware

| Bauteil | Aufgabe |
|---|---|
| **2WD-Roboter-Chassis-Kit** | Acrylplatte, 2 × TT-Getriebemotoren, 2 × Räder, Lenkrolle |
| **L298N-Motortreiber** | Treibt beide Motoren: Geschwindigkeit per PWM, Richtung mit zwei Pins pro Motor |
| **Arduino UNO R4 WiFi** | Misst, entscheidet und steuert Motoren und Servo |
| **2 × 18650-Batteriehalter** + 2 Zellen | Versorgt die Motoren (L298N-12V-Eingang) und den Arduino (VIN) |
| **SG90-Mikroservo** | Dreht den Sensor nach rechts und links |
| **HC-SR04-Ultraschallsensor** + Acrylhalter | Misst den Abstand nach vorne (etwa 2–400 cm) |
| **Mini-Breadboard** | Verteilt die 5-V- und GND-Schienen |
| Jumperkabel + 3-polige Stiftleiste | Verbindungen |

Servo, Sensor und Pins sind dieselben wie bei [2-arduino-radar](https://github.com/praxtify/2-arduino-radar): Wenn du das Radar gebaut hast,
kannst du diesen Teil direkt auf den Roboter übernehmen.

## Verkabelung

<p align="center"><img src="docs/baglanti.jpg" alt="Geschwindigkeits- und Richtungspins: ENA→D5 · ENB→D6, IN1→D7 · IN2→D8, IN3→D12 · IN4→D13" width="720"></p>

| Von | Nach | Hinweis |
|---|---|---|
| Linker Motor (2 Kabel) | L298N **OUT1 · OUT2** | |
| Rechter Motor (2 Kabel) | L298N **OUT3 · OUT4** | |
| Batterie rot (+) | L298N **12V** | |
| Batterie schwarz (−) | L298N **GND** | |
| L298N **GND** | Arduino **GND** | gemeinsame Masse |
| L298N **12V** | Arduino **VIN** | der Arduino läuft über die Batterien |
| L298N **ENA** · **ENB** | Arduino **D5** · **D6** | vorher die ENA/ENB-Jumper entfernen (Geschwindigkeit = PWM) |
| L298N **IN1** · **IN2** | Arduino **D7** · **D8** | Richtung linker Motor |
| L298N **IN3** · **IN4** | Arduino **D12** · **D13** | Richtung rechter Motor |
| Arduino **5V** | Breadboard **+**-Schiene | rot |
| Arduino **GND** | Breadboard **−**-Schiene | schwarz |
| SG90 braun · rot · orange | **−**-Schiene · **+**-Schiene · Arduino **D11** | über die 3-polige Stiftleiste |
| HC-SR04 **VCC** · **GND** | **+**-Schiene · **−**-Schiene | |
| HC-SR04 **Trig** · **Echo** | Arduino **D9** · **D10** | wie beim Radar |

<p align="center"><img src="docs/robot-hazir.jpg" alt="Der fertige Roboter: Batterien eingesetzt, die ON-LED des Arduino leuchtet" width="720"></p>

> [!TIP]
> - Dreht sich ein Motor falsch herum, tausche seine beiden Kabel an den OUT-Klemmen.
> - `DONUS_MS` (450 ms ≈ 90°) hängt von Batterien und Boden ab: Dreht der Roboter zu viel oder zu wenig, passe den Wert an.
> - Lade den Code mit angehobenem Roboter hoch (oder ohne Batterien): Die Räder drehen sich sofort.

## Code hochladen

Mit der Arduino IDE: Installiere *Arduino UNO R4 Boards* über den **Boardverwalter** (die `Servo`-Bibliothek ist in der IDE enthalten; falls sie fehlt,
installiere sie über den **Bibliotheksverwalter**), öffne `engel_robot/engel_robot.ino`, wähle *Arduino UNO R4 WiFi* als Board und lade hoch.

Über die Kommandozeile ([arduino-cli](https://arduino.github.io/arduino-cli/)):

```bash
git clone https://github.com/praxtify/3-arduino-obstacle-avoiding-robot.git
cd 3-arduino-obstacle-avoiding-robot

arduino-cli core install arduino:renesas_uno
arduino-cli lib install Servo

arduino-cli compile -b arduino:renesas_uno:unor4wifi engel_robot
arduino-cli upload  -b arduino:renesas_uno:unor4wifi -p <PORT> engel_robot   # Windows: COM3 · Linux: /dev/ttyACM0
```

Build-Ausgabe: **21 %** des Programmspeichers (56.300 / 262.144 Bytes).

Getestet mit: arduino-cli 1.5 · Arduino UNO R4 Boards 1.6.0 · Servo 1.3.0.

## Serieller Monitor

Öffne bei angeschlossenem USB-Kabel den seriellen Monitor mit **115200 Baud**. Jede Messung nach vorne ist eine Zeile `on,<cm>`
(*ön* = vorne); bei jedem Hindernis folgen die beiden Seitenmessungen als `sag,<cm>,sol,<cm>` (*sağ* = rechts, *sol* = links):

```text
on,29
on,27
on,25
sag,51,sol,72
on,101
```

Hier hält der Roboter 25 cm vor dem Blumentopf, misst rechts 51 cm und links 72 cm und biegt nach links ab.
[`ornek-seri.txt`](ornek-seri.txt) ist die vollständige serielle Ausgabe der Fahrt aus dem Video (202 Zeilen, 7 Hindernisse).

<p align="center"><img src="docs/karar.jpg" alt="Entscheidung: rechts 51 cm, links 72 cm → links abbiegen" width="720"></p>

> [!NOTE]
> Kommentare und Bezeichner im Code sind auf Türkisch: `mesafeOlc` = Abstand messen, `motorlar` = Motoren, `bak` = schauen,
> `sol` / `sag` / `on` = links / rechts / vorne, `ESIK` = Schwelle, `HIZ` = Geschwindigkeit, `GERI_MS` = Rückfahrzeit, `DONUS_MS` = Drehzeit.

## Projektstruktur

```text
3-arduino-obstacle-avoiding-robot/
├── engel_robot/
│   └── engel_robot.ino     # Arduino-Code (wie im Video)
├── ornek-seri.txt          # serielle Ausgabe der Fahrt aus dem Video
├── docs/                   # Bilder für die README
└── LICENSE                 # PolyForm Noncommercial (Projektcode)
```

## So funktioniert es

### 1 · Pins und Einstellungen

```cpp
const int ENA = 5;                          // sol motor hızı (PWM)
const int IN1 = 7;                          // sol motor yönü
const int IN2 = 8;
const int ENB = 6;                          // sağ motor hızı (PWM)
const int IN3 = 12;                         // sağ motor yönü
const int IN4 = 13;

const int HIZ = 170;                        // ileri hız (0-255)
const int DONUS_HIZ = 180;                  // yerinde dönüş hızı
const int ESIK = 25;                        // bu mesafeden yakın engel varsa dur (cm)
const int GERI_MS = 300;                    // durunca biraz geri
const int DONUS_MS = 450;                   // ~90° dönüş süresi
```

ENA und ENB bestimmen die Geschwindigkeit der Motoren (PWM), IN1–IN4 die Richtung. Der Roboter fährt mit 170/255 vorwärts, hält bei Hindernissen
näher als 25 cm an, setzt 300 ms zurück und dreht sich 450 ms auf der Stelle (etwa 90°).

### 2 · `mesafeOlc()`: dieselbe Messung wie beim Radar

```cpp
  long sure = pulseIn(ECHO, HIGH, 30000);   // yankı süresi (µs), 30 ms'de vazgeç
  if (sure == 0) return 400;                // yankı yok: önü açık say
  return sure * 0.0343 / 2;                 // ses 0,0343 cm/µs; yol iki kat → cm
```

Ein 10-µs-Impuls an Trig, die Echozeit aus `pulseIn`, durch zwei geteilt für Hin- und Rückweg:

$$d\,[\text{cm}] = \frac{t\,[\mu s] \times 0.0343}{2}$$

Ein Unterschied zum Radar: Kommt innerhalb von 30 ms kein Echo, gibt die Funktion **400** statt 0 zurück. Für den Roboter heißt „kein Echo“: „der Weg ist frei“.

### 3 · `motorlar(sol, sag)`: Vorzeichen = Richtung, Betrag = Geschwindigkeit

```cpp
void motorlar(int sol, int sag) {           // -255 … 255: eksi = geri
  digitalWrite(IN1, sol > 0);  digitalWrite(IN2, sol < 0);
  digitalWrite(IN3, sag > 0);  digitalWrite(IN4, sag < 0);
  analogWrite(ENA, abs(sol));
  analogWrite(ENB, abs(sag));
}
```

Jeder Motor bekommt einen Wert von −255 bis +255. Das Vorzeichen setzt die IN-Pins (vorwärts / rückwärts), der Betrag ist die PWM an ENA/ENB.
`motorlar(170, 170)` fährt vorwärts, `motorlar(-180, 180)` dreht auf der Stelle nach links, `motorlar(0, 0)` hält an.

### 4 · `bak(aci)`: drehen, einschwingen, messen

```cpp
int bak(int aci) {                          // sensörü çevir, otur, ölç
  servo.write(aci);
  delay(350);
  return mesafeOlc();
}
```

### 5 · Schleife: die Entscheidung

```cpp
  int on = mesafeOlc();
  if (on > ESIK) {                          // yol açık: ileri
    motorlar(HIZ, HIZ);
    delay(60);
    return;
  }
  motorlar(0, 0);                           // engel: dur
  ...
  int sag = bak(30);                        // sağa bak
  int sol = bak(150);                       // sola bak
  if (sol > sag) motorlar(-DONUS_HIZ, DONUS_HIZ);   // sola dön
  else           motorlar(DONUS_HIZ, -DONUS_HIZ);   // sağa dön
```

Solange der Weg frei ist, misst die Schleife mehr als 15-mal pro Sekunde und fährt weiter. Bei einem Hindernis hält sie an, setzt zurück,
schaut nach rechts (30°) und links (150°) und biegt zur größeren Entfernung ab. Das ganze Manöver dauert etwa 1,7 Sekunden; dann beginnt die Schleife von vorn.

## Probier es selbst

- Setze `ESIK` auf 15 und 40: Wie verändert sich der Weg des Roboters durch den Raum?
- Statt eines festen `DONUS_MS`: Dreh weiter, bis der Abstand nach vorne größer als `ESIK` ist.
- Sind beide Seiten kleiner als `ESIK`, dreh um 180° (Sackgasse).
- Werde langsamer, je näher das Hindernis kommt: Mach die Geschwindigkeit proportional zum Abstand nach vorne.

## Danksagung und Lizenzen

> **Nur nichtkommerzielle Nutzung.** Sie dürfen dieses Projekt für private Zwecke, Bildung und Forschung nutzen, untersuchen und verändern. Kommerzielle Nutzung (Verkauf oder Einsatz in kostenpflichtigen Produkten, Kursen oder Dienstleistungen) ist ohne unsere schriftliche Genehmigung nicht gestattet. Kontaktieren Sie uns über [praxtify.com](https://praxtify.com).

Der **Projektcode** in diesem Repo ([`engel_robot.ino`](engel_robot/engel_robot.ino)) steht unter der [PolyForm-Noncommercial-1.0.0-Lizenz](LICENSE).
Die verwendeten Bibliotheken haben eigene Lizenzen und sind nicht im Repo enthalten:

| Komponente | Quelle | Lizenz | Installation |
|---|---|---|---|
| **Servo**-Arduino-Bibliothek | [arduino-libraries/Servo](https://github.com/arduino-libraries/Servo) | LGPL-2.1 | in der IDE enthalten / Bibliotheksverwalter |
| **Arduino UNO R4 Boards**-Core | [arduino/ArduinoCore-renesas](https://github.com/arduino/ArduinoCore-renesas) | MIT | Boardverwalter |

Die 3D-Modelle in den Bildern dienen nur der Veranschaulichung und sind nicht Teil des Repos. Kabel, Raum und Gegenstände wurden von Praxtify
in Blender modelliert; Arduino UNO R4 WiFi, 18650-Batteriehalter und HC-SR04-Acrylhalter stammen aus der [GrabCAD](https://grabcad.com/library)-Community.
Folgende Modelle werden unter der Lizenz [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) verwendet (in die Szene gesetzt, skaliert und gerendert):

| Modell | Autor | Quelle |
|---|---|---|
| Kit Chassi 2WD | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/kit-chassi-2wd-13f86020ae754a48ab2567138b8d31cb) |
| Driver Ponte H L298N | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/driver-ponte-h-l298n-d0855802156c46539d7c2eaf96600c16) |
| Servomotor SG90 | [Robótica Paraná](https://sketchfab.com/roboticaparana) | [Sketchfab](https://sketchfab.com/3d-models/servomotor-sg90-863b04f543a94b82ad5f660aafd997de) |
| HC-SR04 | [peddintiudaykiran176](https://sketchfab.com/peddintiudaykiran176) | [Sketchfab](https://sketchfab.com/3d-models/hc-sr04-e8a6adcef8fd4f45bf27b8d7718ed489) |

## Praxtify

**Wir machen aus Theorie Praxis.** Wir erklären Robotik, eingebettete Systeme und KI Schritt für Schritt mit funktionierendem Code.
Für das Video zu diesem Projekt und neue Projekte:

<p align="center">
  <a href="https://praxtify.com"><img src="https://img.shields.io/badge/praxtify.com-Web-111111?style=for-the-badge" alt="praxtify.com"></a>
  <a href="https://www.youtube.com/@praxtify"><img src="https://img.shields.io/badge/YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white" alt="YouTube"></a>
  <a href="https://www.instagram.com/praxtify"><img src="https://img.shields.io/badge/Instagram-E4405F?style=for-the-badge&logo=instagram&logoColor=white" alt="Instagram"></a>
  <a href="https://www.tiktok.com/@praxtify"><img src="https://img.shields.io/badge/TikTok-000000?style=for-the-badge&logo=tiktok&logoColor=white" alt="TikTok"></a>
  <a href="https://x.com/praxtify"><img src="https://img.shields.io/badge/X-000000?style=for-the-badge&logo=x&logoColor=white" alt="X"></a>
  <a href="https://www.threads.net/@praxtify"><img src="https://img.shields.io/badge/Threads-000000?style=for-the-badge&logo=threads&logoColor=white" alt="Threads"></a>
  <a href="https://www.linkedin.com/company/praxtify"><img src="https://img.shields.io/badge/LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn"></a>
  <a href="https://www.facebook.com/praxtify"><img src="https://img.shields.io/badge/Facebook-1877F2?style=for-the-badge&logo=facebook&logoColor=white" alt="Facebook"></a>
  <a href="https://www.pinterest.com/praxtify"><img src="https://img.shields.io/badge/Pinterest-BD081C?style=for-the-badge&logo=pinterest&logoColor=white" alt="Pinterest"></a>
</p>

Für Fragen, Fehler oder Vorschläge öffne ein [Issue](../../issues). Wenn dir das Projekt gefällt, vergiss nicht, einen ⭐ zu vergeben!

**Vorheriges Projekt der Serie:** [2-arduino-radar](https://github.com/praxtify/2-arduino-radar): den Schreibtisch mit Servo und Ultraschallsensor kartieren.

**Nächstes Projekt der Serie:** ein Linienfolger, der mit Infrarotsensoren einer schwarzen Linie folgt. Schon sehr bald.

<p align="right"><a href="#top">↑ Nach oben</a></p>
