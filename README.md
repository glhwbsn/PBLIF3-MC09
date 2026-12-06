# 🛰️ Perangkat Portable Visualisasi Status Deteksi Jamming Spektrum Maritim Berbasis ESP32

[![PlatformIO](https://img.shields.io/badge/PlatformIO-Project-orange.svg?logo=platformio)](https://platformio.org/)
[![Framework](https://img.shields.io/badge/Framework-Arduino-blue.svg?logo=arduino)](https://www.arduino.cc/)
[![Hardware](https://img.shields.io/badge/Board-ESP32%20DevKit%20V1-red.svg?logo=espressif)](https://www.espressif.com/)
[![Display](https://img.shields.io/badge/OLED-SSD1306%20128x64%20I2C-lightblue.svg)](https://learn.adafruit.com/monochrome-oled-breakouts)
[![Safety](https://img.shields.io/badge/Reliability-Task%20Watchdog%20(TWDT)-brightgreen.svg)](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/wdts.html)
[![Institution](https://img.shields.io/badge/Institusi-Politeknik%20Negeri%20Batam-blue)](https://www.polibatam.ac.id/)
![PBL](https://img.shields.io/badge/PBL-PBLIF3--MC09-green.svg)

> **Proyek Berbasis Pembelajaran (Project-Based Learning - PBL)**  
> Mata Kuliah Terintegrasi:  
> - **IF316 - Mata Kuliah Pilihan 1 IoT** (Mata Kuliah Pengampu Utama)  
> - **IF314 - Proyek Inovasi Agile**  
> - **IF315 - Rekayasa Perangkat Lunak Lanjut**  
> - **IF318 - Statistika**  
> Kelas: **IF Malam C** | Semester: **III (Ganjil 2026/2027)**  

---

## 📌 Daftar Isi
- [🌊 Latar Belakang Proyek](#latar-belakang-proyek)
- [✨ Fitur Utama Sistem](#fitur-utama-sistem)
- [🛡️ Sistem Keamanan & Auto-Recovery (Watchdog Timer - WDT)](#sistem-keamanan--auto-recovery-watchdog-timer---wdt)
  - [1. Urgensi Watchdog pada Sistem Maritim 24/7](#1-urgensi-watchdog-pada-sistem-maritim-247)
  - [2. Mekanisme Kerja Task Watchdog Timer (TWDT)](#2-mekanisme-kerja-task-watchdog-timer-twdt)
  - [3. Diagram Alur Siklus Watchdog (ASCII Art)](#3-diagram-alur-siklus-watchdog-ascii-art)
  - [4. Implementasi Cuplikan Kode Firmware](#4-implementasi-cuplikan-kode-firmware)
- [📂 Struktur Folder Proyek IoT (Arsitektur OOP Modular)](#struktur-folder-proyek-iot-arsitektur-oop-modular)
  - [Penjelasan Arsitektur Class OOP](#penjelasan-arsitektur-class-oop)
- [🛠️ Spesifikasi Perangkat Keras & Wiring](#spesifikasi-perangkat-keras--wiring)
  - [1. Daftar Komponen](#1-daftar-komponen)
  - [2. Tabel Pinout Wiring](#2-tabel-pinout-wiring)
  - [3. Diagram Skematik Sirkuit (ASCII Art)](#3-diagram-skematik-sirkuit-ascii-art)
- [📊 Status Output & Logika Indikator (OLED & LED)](#status-output--logika-indikator-oled--led)
  - [1. Splash Screen & Self-Test (Pengetesan Awal OLED & LED)](#1-splash-screen--self-test-pengetesan-awal-oled--led)
  - [2. Status Normal (Aman)](#2-status-normal-aman)
  - [3. Status Constant Jamming (Bahaya)](#3-status-constant-jamming-bahaya)
  - [4. Status Periodic Jamming (Waspada)](#4-status-periodic-jamming-waspada)
  - [5. Status Standby / Menunggu Sinyal (Timeout Fail-Safe)](#5-status-standby--menunggu-sinyal-timeout-fail-safe)
- [📡 Protokol Komunikasi Data Serial](#protokol-komunikasi-data-serial)
  - [Tabel Daftar Perintah](#tabel-daftar-perintah)
- [🚀 Panduan Instalasi & Menjalankan](#panduan-instalasi--menjalankan)
  - [Opsi A: Menggunakan PlatformIO (VS Code) - Direkomendasikan](#opsi-a-menggunakan-platformio-vs-code---direkomendasikan)
  - [Opsi B: Menggunakan Arduino IDE](#opsi-b-menggunakan-arduino-ide)
- [🧪 Pengujian & Simulasi Serial](#pengujian--simulasi-serial)
  - [1. Uji Manual via Serial Monitor](#1-uji-manual-via-serial-monitor)
  - [2. Uji Otomatis via Skrip Python](#2-uji-otomatis-via-skrip-python)
  - [3. Uji Keandalan Watchdog Timer (Simulasi Freeze)](#3-uji-keandalan-watchdog-timer-simulasi-freeze)
  - [4. Uji Timeout Fail-Safe Ketiadaan Data Serial](#4-uji-timeout-fail-safe-ketiadaan-data-serial)
- [📄 Lisensi](#lisensi)

---

<a id="latar-belakang-proyek"></a>
## 🌊 Latar Belakang Proyek

Perairan Batam dan Kepulauan Riau berbatasan langsung dengan **Selat Malaka** dan **Selat Singapura**, yang merupakan salah satu koridor pelayaran internasional tersibuk dan paling bernilai strategis di dunia. Kelancaran dan keselamatan operasional navigasi armada kapal maritim sangat bergantung pada ketersediaan dan integritas frekuensi radio taktis:

1. **VHF Marine Channel 16 (156.8 MHz)**: Saluran marabahaya (*distress*), panggilan darurat (*Mayday, Pan-Pan, Securite*), koordinasi SAR maritim, serta layanan pemanduan lalu lintas kapal (*Vessel Traffic Service / VTS*).
2. **Automatic Identification System (AIS - 161.975 MHz & 162.025 MHz)**: Komunikasi data digital broadcast otomatis yang mentransmisikan koordinat posisi GPS, heading, kecepatan, MMSI, dan dimensi kapal guna mencegah insiden tabrakan di laut bebas.

Tantangan dan ancaman nyata dalam spektrum frekuensi radio maritim adalah **Radio Frequency (RF) Jamming**:
* **Constant Jamming**: Emisi gelombang pengacau kontinu bertenaga tinggi yang menyumbat seluruh bandwidth penerima, memicu *denial-of-service* total pada radar AIS dan radio VHF seketika.
* **Periodic Jamming**: Emisi sinyal derau pulsa bersiklus (*pulsed interference*), menyebabkan paket data AIS putus-nyambung, data jejak pelayaran hilang timbul, dan koordinat kapal membeku.

**Solusi Proyek:**  
Perangkat ini dirancang sebagai **unit visualizer portabel mandiri berbasis mikrokontroler ESP32**. Unit ini berfungsi sebagai antarmuka fisik pendamping komputer pemroses sinyal cerdas (*Raspberry Pi / Jetson / Mini PC*). Sistem ini mengonversi hasil inferensi klasifikasi spektrum RF menjadi notifikasi visual real-time melalui **Layar OLED 0.96" SSD1306** dan **3 LED Indikator multiwarna (Hijau, Kuning, Merah)**. Dengan perangkat visualizer ini, perwira anjungan dan operator navigasi dapat memantau kondisi keamanan spektrum seketika dari meja kontrol tanpa harus terus terpaku pada monitor komputer analisis laboratorium.

---

<a id="fitur-utama-sistem"></a>
## ✨ Fitur Utama Sistem

- 🔄 **Self-Test & Splash Screen Otomatis**: Inisialisasi awal layar OLED selama `3000 ms` (`SPLASH_DURATION_MS`) serta pengujian penyalaan serentak seluruh LED selama `1000 ms` (`LED_SELFTEST_DURATION_MS`) secara non-blocking saat awal booting untuk memastikan kesiapan layar dan indikator LED.
- 🚦 **Indikator Tri-Color LED Tegas**:
  - 🟢 **Hijau (Solid)**: Spektrum Maritim Normal / Kondisi Aman (`STATE_NORMAL`).
  - 🟡 **Kuning (Berkedip Ritmis 500 ms)**: Terdeteksi *Periodic Jamming* / Interferensi Berkala (`STATE_PERIODIC_JAMMING`).
  - 🔴 **Merah (Solid Bahaya)**: Terdeteksi *Constant Jamming* / Sinyal Terblokir Total (`STATE_CONSTANT_JAMMING`).
- 🖥️ **Antarmuka Grafis OLED 128x64 Piksel**: Menampilkan status kontras tinggi dengan hierarki 4 zona vertikal yang konsisten untuk keterbacaan jarak jauh.
- 🛡️ **Hardware Fail-Safe & Auto-Recovery (TWDT 5 Detik)**: Proteksi keandalan perangkat tingkat perangkat keras menggunakan **Task Watchdog Timer (TWDT)** bawaan ESP-IDF (`esp_task_wdt.h`, kompatibel dengan ESP-IDF v4 & v5+). Sistem otomatis melakukan *hardware reboot* jika loop program mengalami *deadlock* atau *freeze* tanpa memerlukan intervensi manusia.
- ⏱️ **Serial Timeout & Fail-Safe State (10 Detik)**: Sistem mendeteksi ketiadaan aliran data serial valid dari host komputer selama lebih dari 10 detik (`SERIAL_TIMEOUT_MS`), lalu secara otomatis berpindah ke `STATE_WAITING` (`STANDBY` — *"Menunggu Data Host"*) guna mencegah informasi basi (*stale data*).
- ⚡ **Non-Blocking Execution (`millis()`)**: Animasi kedip LED, durasi self-test & splash screen, penghitungan timeout serial, dan pembacaan stream serial menggunakan penjadwalan non-blocking `millis()` tanpa `delay()` di dalam `loop()`.
- 🔌 **Komunikasi Serial UART Standar (115200 bps)**: Format string data sederhana dan case-insensitive yang kompatibel secara *plug-and-play* dengan Raspberry Pi, mini PC, maupun skrip simulator Python (`tools/simulate_pi.py`).
- 🔋 **Daya Mandiri Portabel (USB 5V)**: Efisien dan stabil ditenagai langsung menggunakan *powerbank* DC 5V maupun port USB host.

---

<a id="sistem-keamanan--auto-recovery-watchdog-timer---wdt"></a>
## 🛡️ Sistem Keamanan & Auto-Recovery (Watchdog Timer - WDT)

<a id="1-urgensi-watchdog-pada-sistem-maritim-247"></a>
### 1. Urgensi Watchdog pada Sistem Maritim 24/7

Dalam skenario operasional anjungan kapal laut, perangkat visualizer maritim dituntut untuk bekerja **tanpa henti (24/7 non-stop)** dengan keandalan tinggi (*high availability*). Risiko yang kerap terjadi pada perangkat mikrokontroler di laut lepas meliputi:
- **Interferensi Gelombang Elektromagnetik (EMI/RFI)** dari radar navigasi berdaya tinggi atau pemancar radio bertenaga besar yang berpotensi mengunci bus komunikasi I2C pada layar OLED (*I2C bus lockup*).
- **Serial Buffer Overflow / Glitch** akibat lonjakan data serial tak terduga yang mengunci memori mikrokontroler.
- **Deadlock / Infinite Loop** akibat kegagalan eksekusi rutinitas program.

Tanpa mekanisme proteksi, mikrokontroler yang mengalami macet (*freeze*) akan menyebabkan indikator visual membeku pada status terakhir (*silent failure*). Hal ini sangat berbahaya karena kru kapal mengira kondisi spektrum sedang aman padahal navigasi sedang diserang jamming.

Fitur **Watchdog Timer (WDT)** hadir sebagai garis pertahanan terakhir (*fail-safe defense*) untuk menjamin perangkat **selalu pulih secara mandiri (*self-healing*)** dalam hitungan detik.

---

<a id="2-mekanisme-kerja-task-watchdog-timer-twdt"></a>
### 2. Mekanisme Kerja Task Watchdog Timer (TWDT)

Pada ESP32, pengamanan diimplementasikan menggunakan **Task Watchdog Timer (TWDT)** bawaan subsistem ESP-IDF (`esp_task_wdt.h`):
1. **Konfigurasi Timeout**: Watchdog diatur dengan batas waktu toleransi **5 detik** (`WDT_TIMEOUT_SECONDS = 5`).
2. **Pendaftaran Task**: Task utama Arduino (`loopTask`) didaftarkan ke pengawasan TWDT (`esp_task_wdt_add(NULL)`).
3. **Pemberian Makan Watchdog (*Feeding / Petting the Dog*)**: Setiap kali siklus `loop()` berhasil menyelesaikan satu putaran secara normal, fungsi `esp_task_wdt_reset()` dipanggil untuk mereset pewaktu mundur watchdog kembali ke 0.
4. **Pemicu Panic Reset**: Jika sistem mengalami macet (*hang/stuck*) di suatu proses selama lebih dari 5 detik, pewaktu watchdog mencapai batas waktu (*timeout expired*). Chip ESP32 secara instan memicu **Hardware System Reset**, me-reboot CPU, dan menjalankan ulang rutinitas inisialisasi hardware dari awal (*Splash Screen & Self-Test*).

---

<a id="3-diagram-alur-siklus-watchdog-ascii-art"></a>
### 3. Diagram Alur Siklus Watchdog (ASCII Art)

```text
           +---------------------------------------------------+
           |                 ESP32 Boot / Reset                |
           +---------------------------------------------------+
                                     |
                                     v
           +---------------------------------------------------+
           |            Inisialisasi Hardware & TWDT           |
           |               - initWatchdog()                    |
           |               - esp_task_wdt_add(NULL)            |
           +---------------------------------------------------+
                                     |
                                     v
           +---------------------------------------------------+
           |             Splash Screen & Self-Test             |
           +---------------------------------------------------+
                                     |
                                     v
        +------> +---------------------------------------------------+
        |        |               Eksekusi Rutinitas loop()           |
        |        |  - Parsing data serial dari Raspberry Pi / PC     |
        |        |  - Pembaruan status OLED & animasi LED millis()   |
        |        +---------------------------------------------------+
        |                                  |
   Loop Normal                             v
  (Waktu < 5 Detik) +---------------------------------------------------+
        |           |             "FEED / RESET WATCHDOG"               |
        |           |              esp_task_wdt_reset()                 |
        |           +---------------------------------------------------+
        |                                  |
        +----------------------------------+
                                           |
                                 Jika Terjadi Crash / Hang
                                  (Waktu >= 5 Detik)
                                           |
                                           v
                        [ 💥 WATCHDOG TIMEOUT EXPIRED! ]
                                           |
                                           v
                        [ 🔄 HARDWARE AUTO-REBOOT TRIGGERED ]
                                           |
                                           +----------------------------> (Kembali ke Boot)
```

---

<a id="4-implementasi-cuplikan-kode-firmware"></a>
### 4. Implementasi Cuplikan Kode Firmware

Konfigurasi parameter pada `include/config.h`:
```cpp
// ==========================================
// TASK WATCHDOG TIMER (TWDT)
// ==========================================
#define WDT_TIMEOUT_SECONDS  5  // Batas waktu watchdog sebelum panic reset (detik)
```

Integrasi pada `src/main.cpp` (mendukung ESP-IDF v5+ maupun versi sebelumnya via `initWatchdog()`):
```cpp
#include <Arduino.h>
#include <esp_task_wdt.h>
#include "config.h"

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    // Inisialisasi OLED, LED, dan Task Watchdog Timer (TWDT)
    initWatchdog();
    // Mulai Splash Screen & Self-Test LED secara non-blocking
    applyState(STATE_SPLASH, true);
}

void loop() {
    // Reset/Feed Watchdog di setiap siklus loop sehat
    esp_task_wdt_reset();

    // Proses komunikasi serial, timeout fail-safe, LED & splash screen (non-blocking)
    handleSerialInput();
    handleSerialTimeout();
    leds.update();
}
```

---

<a id="struktur-folder-proyek-iot-arsitektur-oop-modular"></a>
## 📂 Struktur Folder Proyek IoT (Arsitektur OOP Modular)

Struktur direktori firmware dan modul pendukung proyek:

```text
PBLIF3-MC09/
├── platformio.ini                 # Konfigurasi PlatformIO (board, framework, baudrate, lib_deps)
├── README.md                      # Dokumentasi utama proyek
│
├── include/                       # Header file (.h) - Deklarasi Class & Konfigurasi Sistem
│   ├── README                     # Informasi direktori include PlatformIO
│   ├── config.h                   # Single Source of Truth: Pin GPIO, baudrate, timing, WDT & enum state
│   ├── LedController.h            # Header Class Hardware: Pengendali fisik 3 LED (self-test, solid, blink)
│   ├── SplashScreen.h             # Header Class View: Tampilan boot splash screen & self-test LED
│   ├── NormalStatus.h             # Header Class View: Tampilan OLED status Normal ("Status: Sinyal Aman")
│   ├── ConstantJammingStatus.h    # Header Class View: Tampilan OLED status Constant Jamming ("BAHAYA!")
│   └── PeriodicJammingStatus.h    # Header Class View: Tampilan OLED status Periodic Jamming ("PERIODIK")
│
├── src/                           # Source code (.cpp) - Implementasi Logika Class & Main
│   ├── LedController.cpp          # Implementasi kontrol fisik LED, self-test & timer blink non-blocking
│   ├── SplashScreen.cpp           # Implementasi tata letak visual splash screen & self-test OLED
│   ├── NormalStatus.cpp           # Implementasi visualisasi kondisi spektrum normal pada OLED
│   ├── ConstantJammingStatus.cpp  # Implementasi visualisasi bahaya constant jamming pada OLED
│   ├── PeriodicJammingStatus.cpp  # Implementasi visualisasi waspada periodic jamming pada OLED
│   └── main.cpp                   # Orkestrator Sistem: Inisialisasi WDT, feeding loop, serial parser & state router
│
├── tools/                         # Skrip utilitas pengujian & simulasi serial UART
│   └── simulate_pi.py             # Simulator serial Python (pengirim label Raspberry Pi/PC -> ESP32)
│
├── lib/                           # Pustaka kustom tambahan (opsional)
│   └── README
│
└── test/                          # Unit testing PlatformIO
    └── README
```

<a id="penjelasan-arsitektur-class-oop"></a>
### Penjelasan Arsitektur Class OOP

| Modul / File | Tipe Komponen | Tanggung Jawab & Fungsi Utama |
| :--- | :---: | :--- |
| `config.h` | **Config (SSOT)** | Mendefinisikan seluruh nomor pin GPIO (LED Hijau 25, Merah 26, Kuning 27, OLED SDA 21 / SCL 22 / `0x3C`), baudrate serial (`115200`), durasi splash (`3000 ms`), durasi self-test LED (`1000 ms`), interval blink kuning (`500 ms`), timeout serial (`10000 ms`), timeout TWDT (`5 s`), dan enum `SystemState`. |
| `LedController` (`.h` / `.cpp`) | **Class (Hardware)** | Mengenkapsulasi kontrol fisik 3 LED: rutinitas self-test startup (`selfTest()` & `startSelfTest()` non-blocking), aktivasi LED Hijau solid (`setNormal()`), LED Merah solid (`setConstantJamming()`), kedip ritmis non-blocking LED Kuning via `millis()` (`setPeriodicJamming()`), dan `allOff()`. |
| `SplashScreen` (`.h` / `.cpp`) | **Class (View)** | Mengelola tampilan OLED saat sistem pertama kali menyala: header `[ PBLIF3 - MC09 ]`, judul `JAMMING`, subjudul `Visualizer Maritim`, serta footer status `Self-Test LED: AKTIF` → `Self-Test LED: OK` sambil memicu self-test LED non-blocking. |
| `NormalStatus` (`.h` / `.cpp`) | **Class (View)** | Mengelola visualisasi kondisi aman pada OLED: header `SPEKTRUM MARITIM`, status utama `NORMAL`, subteks `Status: Sinyal Aman`, footer `VHF Ch.16 & AIS: OK`, dan aktivasi LED Hijau solid. |
| `ConstantJammingStatus` (`.h` / `.cpp`) | **Class (View)** | Mengelola visualisasi bahaya pada OLED: inverted header `! PERINGATAN BAHAYA !`, status utama `BAHAYA!`, subteks `Sinyal Blokir Total`, footer `Noise: 100% Putus`, dan aktivasi LED Merah solid. |
| `PeriodicJammingStatus` (`.h` / `.cpp`) | **Class (View)** | Mengelola visualisasi waspada pada OLED: inverted header `PERINGATAN WASPADA`, status utama `PERIODIK`, subteks `Interferensi Berkala`, footer `Paket AIS Terganggu`, dan aktivasi kedip ritmis LED Kuning 500 ms. |
| `main.cpp` | **Controller** | Orkestrator utama: inisialisasi Task Watchdog Timer (`initWatchdog()`), feeding watchdog rutin di setiap putaran `loop()`, parser perintah serial non-blocking, deteksi timeout serial 10 detik (`STATE_WAITING` / `STANDBY`), skenario uji `FREEZE`, dan routing transisi state (`applyState()`). |

---

<a id="spesifikasi-perangkat-keras--wiring"></a>
## 🛠️ Spesifikasi Perangkat Keras & Wiring

<a id="1-daftar-komponen"></a>
### 1. Daftar Komponen

1. **ESP32 DOIT DevKit V1** (30 Pin / 38 Pin) — Mikrokontroler utama berbasis ESP-WROOM-32.
2. **Modul Layar OLED 0.96 Inch Monochrome** — Resolusi 128x64 Piksel, Driver IC SSD1306, Antarmuka I2C (Alamat `0x3C`).
3. **LED Indikator 5mm**:
   - 1x LED Hijau (Indikator Status Normal / Aman)
   - 1x LED Kuning / Oranye (Indikator Status Periodic Jamming / Waspada)
   - 1x LED Merah (Indikator Status Constant Jamming / Bahaya)
4. **3x Resistor 220Ω - 330Ω** (Resistor pembatas arus untuk proteksi LED).
5. **Breadboard & Kabel Jumper Dupont** (Male-to-Male & Male-to-Female).
6. **Kabel Micro-USB** (Penyalur daya 5V DC dan transmisi komunikasi serial UART).

<a id="2-tabel-pinout-wiring"></a>
### 2. Tabel Pinout Wiring

| Komponen | Pin Modul | Pin ESP32 DevKit V1 | Keterangan Sambungan |
| :--- | :--- | :--- | :--- |
| **OLED 0.96" SSD1306** | VCC | **3.3V** | Suplai tegangan daya 3.3V DC |
| | GND | **GND** | Ground bersama (*common ground*) |
| | SCL | **GPIO 22 (D22)** | Jalur bus I2C Clock (SCL) |
| | SDA | **GPIO 21 (D21)** | Jalur bus I2C Data (SDA) |
| **LED Hijau (Aman)** | Anoda (+) | **GPIO 25 (D25)** | Dihubungkan seri via resistor pembatas arus 220Ω - 330Ω |
| | Katoda (-) | **GND** | Ground |
| **LED Merah (Bahaya)** | Anoda (+) | **GPIO 26 (D26)** | Dihubungkan seri via resistor pembatas arus 220Ω - 330Ω |
| | Katoda (-) | **GND** | Ground |
| **LED Kuning (Waspada)** | Anoda (+) | **GPIO 27 (D27)** | Dihubungkan seri via resistor pembatas arus 220Ω - 330Ω |
| | Katoda (-) | **GND** | Ground |

<a id="3-diagram-skematik-sirkuit-ascii-art"></a>
### 3. Diagram Skematik Sirkuit (ASCII Art)

```text
       +-------------------------------------------------------------+
       |                      ESP32 DevKit V1                        |
       |                                                             |
       |  [3V3] -----------------------------------> VCC  (OLED I2C) |
       |  [GND] -----------------------------------> GND  (OLED I2C) |
       |  [D22] (SCL) -----------------------------> SCL  (OLED I2C) |
       |  [D21] (SDA) -----------------------------> SDA  (OLED I2C) |
       |                                                             |
       |  [D25] -----> [220R - 330R] -----> [Anoda (+) LED Hijau]    |
       |                                    [Katoda (-) LED Hijau] -> GND
       |                                                             |
       |  [D26] -----> [220R - 330R] -----> [Anoda (+) LED Merah]    |
       |                                    [Katoda (-) LED Merah] -> GND
       |                                                             |
       |  [D27] -----> [220R - 330R] -----> [Anoda (+) LED Kuning]   |
       |                                    [Katoda (-) LED Kuning] -> GND
       +-------------------------------------------------------------+
```

---

<a id="status-output--logika-indikator-oled--led"></a>
## 📊 Status Output & Logika Indikator (OLED & LED)

Sistem mengelola **5 kondisi (state)** operasional:

| No | State Sistem | Pemicu / Masukan Serial UART | Output Layar OLED | LED Hijau (D25) | LED Merah (D26) | LED Kuning (D27) |
| :---: | :--- | :--- | :--- | :---: | :---: | :---: |
| **1** | **Splash Screen & Self-Test** | *Saat Booting / Reset TWDT* | `[ PBLIF3 - MC09 ]` — `JAMMING` (`Self-Test LED: AKTIF` → `OK`) | 💡 **ON** (Tes 1s) | 💡 **ON** (Tes 1s) | 💡 **ON** (Tes 1s) |
| **2** | **Status Normal** | `NORMAL`, `STATUS:NORMAL`, atau `1` | `NORMAL` — `Status: Sinyal Aman` | 🟢 **ON (Solid)** | ⚪ OFF | ⚪ OFF |
| **3** | **Constant Jamming** | `CONSTANT`, `CONSTANT_JAMMING`, atau `2` | `! PERINGATAN BAHAYA !` — `BAHAYA!` (`Sinyal Blokir Total`) | ⚪ OFF | 🔴 **ON (Solid)** | ⚪ OFF |
| **4** | **Periodic Jamming** | `PERIODIC`, `PERIODIC_JAMMING`, atau `3` | `PERINGATAN WASPADA` — `PERIODIK` (`Interferensi Berkala`) | ⚪ OFF | ⚪ OFF | 🟡 **BLINK (500ms)** |
| **5** | **Standby (Menunggu Sinyal)** | *Setelah Splash / Timeout Serial > 10 Detik* | `STANDBY` — `Sinyal Belum Dipindai` (`Menunggu Data Host`) | ⚪ OFF | ⚪ OFF | ⚪ OFF |

---

<a id="1-splash-screen--self-test-pengetesan-awal-oled--led"></a>
### 1. Splash Screen & Self-Test (Pengetesan Awal OLED & LED)
* **Tujuan**: Memverifikasi kesiapan display grafis dan memastikan ketiga lampu indikator LED berfungsi sebelum menerima data dari host.
* **Perilaku LED & Transisi**:
  1. Seluruh LED (Hijau, Merah, Kuning) menyala serentak selama `1000 ms` (`LED_SELFTEST_DURATION_MS`) secara non-blocking.
  2. Setelah `1000 ms`, seluruh LED padam otomatis dan footer OLED berubah dari `Self-Test LED: AKTIF` menjadi `Self-Test LED: OK`.
  3. Setelah total durasi `3000 ms` (`SPLASH_DURATION_MS`) tercapai, sistem otomatis beralih ke status `STANDBY` (`STATE_WAITING`).
* **Tampilan OLED (Durasi 3000 ms)**:
```text
+------------------------------+
|      [ PBLIF3 - MC09 ]       |
|                              |
|           JAMMING            |
|      Visualizer Maritim      |
| ---------------------------- |
|     Self-Test LED: AKTIF     |
+------------------------------+
```

---

<a id="2-status-normal-aman"></a>
### 2. Status Normal (Aman)
* **Kondisi**: Sinyal maritim VHF Ch. 16 dan pelacak AIS beroperasi dalam kondisi spektrum bersih tanpa derau jamming.
* **Perilaku LED**: **LED Hijau ON (Solid)**, LED Merah OFF, LED Kuning OFF.
* **Tampilan OLED**:
```text
+------------------------------+
|       SPEKTRUM MARITIM       |
| ---------------------------- |
|                              |
|            NORMAL            |
|     Status: Sinyal Aman      |
| ---------------------------- |
|     VHF Ch.16 & AIS: OK      |
+------------------------------+
```

---

<a id="3-status-constant-jamming-bahaya"></a>
### 3. Status Constant Jamming (Bahaya)
* **Kondisi**: Terdeteksi gelombang interferensi konstan kontinu berdaya tinggi yang memblokir saluran komunikasi VHF dan AIS secara total.
* **Perilaku LED**: **LED Merah ON (Solid Bahaya)**, LED Hijau OFF, LED Kuning OFF.
* **Tampilan OLED**:
```text
+------------------------------+
|    ! PERINGATAN BAHAYA !     |
|                              |
|           BAHAYA!            |
|     Sinyal Blokir Total      |
| ---------------------------- |
|      Noise: 100% Putus       |
+------------------------------+
```

---

<a id="4-status-periodic-jamming-waspada"></a>
### 4. Status Periodic Jamming (Waspada)
* **Kondisi**: Terdeteksi gelombang pengacau pulsa periodik (*pulsed interference*) yang memutus transmisi paket data AIS secara berkala.
* **Perilaku LED**: **LED Kuning berkedip ritmis** setiap `500 ms` secara *non-blocking* (`PERIODIC_BLINK_INTERVAL`), LED Hijau OFF, LED Merah OFF.
* **Tampilan OLED**:
```text
+------------------------------+
|      PERINGATAN WASPADA      |
| ---------------------------- |
|           PERIODIK           |
|     Interferensi Berkala     |
| ---------------------------- |
|     Paket AIS Terganggu      |
+------------------------------+
```

---

<a id="5-status-standby--menunggu-sinyal-timeout-fail-safe"></a>
### 5. Status Standby / Menunggu Sinyal (Timeout Fail-Safe)
* **Kondisi**: Sistem baru selesai booting, host pemroses (Raspberry Pi/PC) belum mengirim data, atau tidak ada perintah valid selama lebih dari 10 detik (`SERIAL_TIMEOUT_MS`).
* **Tujuan**: Mencegah visualizer menampilkan status lama yang membingungkan (*stale data failure*).
* **Perilaku LED**: Seluruh LED (Hijau, Merah, Kuning) OFF dalam mode standby.
* **Tampilan OLED**:
```text
+------------------------------+
|       SPEKTRUM MARITIM       |
| ---------------------------- |
|                              |
|           STANDBY            |
|    Sinyal Belum Dipindai     |
| ---------------------------- |
|      Menunggu Data Host      |
+------------------------------+
```

---

<a id="protokol-komunikasi-data-serial"></a>
## 📡 Protokol Komunikasi Data Serial

Modul visualizer ESP32 berkomunikasi dengan komputer utama (*Raspberry Pi / PC*) melalui antarmuka serial UART via kabel USB:
* **Baud Rate**: `115200 bps`
* **Data Bits**: `8`
* **Parity**: `None`
* **Stop Bits**: `1`
* **Karakter Akhir Baris**: `\n` (*Newline*), `\r` (*CR*), atau `\r\n` (*CRLF*)
* **Pemrosesan String**: Case-insensitive (mendukung huruf besar maupun kecil) dengan pembersihan spasi (`.trim()`).

<a id="tabel-daftar-perintah"></a>
### Tabel Daftar Perintah

| Perintah String | Karakter Cepat | Efek pada Sistem Visualizer |
| :--- | :---: | :--- |
| `NORMAL` atau `STATUS:NORMAL` | `1` | Mengaktifkan Status Normal (LED Hijau ON solid, OLED: `NORMAL` / `Status: Sinyal Aman`) |
| `CONSTANT` atau `CONSTANT_JAMMING` | `2` | Mengaktifkan Status Constant Jamming (LED Merah ON solid, OLED: `BAHAYA!`) |
| `PERIODIC` atau `PERIODIC_JAMMING` | `3` | Mengaktifkan Status Periodic Jamming (LED Kuning kedip ritmis 500 ms, OLED: `PERIODIK`) |
| `FREEZE` | `9` | **Simulasi Crash/Hang**: Mengunci loop eksekusi secara sengaja untuk menguji auto-reboot Task Watchdog Timer (TWDT) dalam 5 detik |

---

<a id="panduan-instalasi--menjalankan"></a>
## 🚀 Panduan Instalasi & Menjalankan

<a id="opsi-a-menggunakan-platformio-vs-code---direkomendasikan"></a>
### Opsi A: Menggunakan PlatformIO (VS Code) - Direkomendasikan

1. **Buka Folder Proyek**:
   Buka VS Code, pilih **File -> Open Folder**, lalu arahkan ke folder root proyek `PBLIF3-MC09`.
2. **Kompilasi Firmware (Build)**:
   Klik ikon centang `✓` (**PlatformIO: Build**) pada status bar bawah VS Code, atau jalankan perintah CLI:
   ```bash
   pio run
   ```
3. **Unggah ke ESP32 (Upload)**:
   Hubungkan ESP32 DevKit V1 ke PC via kabel Micro-USB, lalu klik ikon panah `→` (**PlatformIO: Upload**), atau jalankan:
   ```bash
   pio run --target upload
   ```
4. **Pantau Serial Monitor**:
   Buka Serial Monitor PlatformIO pada baudrate `115200` via ikon colokan kabel, atau jalankan:
   ```bash
   pio device monitor -b 115200
   ```

---

<a id="opsi-b-menggunakan-arduino-ide"></a>
### Opsi B: Menggunakan Arduino IDE

1. Buka **Arduino IDE** (versi 2.x ke atas direkomendasikan).
2. Tambahkan URL Board ESP32 pada menu **File -> Preferences -> Additional Board Manager URLs**:
   ```text
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. Buka **Tools -> Board -> Boards Manager**, cari dan instal package `esp32` by Espressif Systems.
4. Pilih board: **DOIT ESP32 DEVKIT V1**.
5. Instal dependensi pustaka via **Sketch -> Include Library -> Manage Libraries**:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - `Adafruit BusIO`
6. Buka atau salin file `src/main.cpp` beserta seluruh file implementasi `.cpp` di folder `src/` dan header `.h` di folder `include/`.
7. Pilih nomor port COM yang sesuai, lalu klik **Upload**.

---

<a id="pengujian--simulasi-serial"></a>
## 🧪 Pengujian & Simulasi Serial

<a id="1-uji-manual-via-serial-monitor"></a>
### 1. Uji Manual via Serial Monitor
Buka Serial Monitor pada baudrate `115200 bps`, pastikan opsi line ending disetel ke `Newline` atau `Both NL & CR`, lalu kirimkan perintah uji:
- Kirim `1`, `NORMAL`, atau `STATUS:NORMAL` → LED Hijau ON Solid, OLED menampilkan status `NORMAL`.
- Kirim `2`, `CONSTANT`, atau `CONSTANT_JAMMING` → LED Merah ON Solid, OLED menampilkan peringatan `BAHAYA!`.
- Kirim `3`, `PERIODIC`, atau `PERIODIC_JAMMING` → LED Kuning berkedip ritmis 500 ms, OLED menampilkan status `PERIODIK`.
- Kirim `9` atau `FREEZE` → Menguji simulasi freeze untuk memicu auto-reboot Watchdog Timer (TWDT) dalam 5 detik.

<a id="2-uji-otomatis-via-skrip-python"></a>
### 2. Uji Otomatis via Skrip Python
Untuk menyimulasikan output model deteksi jamming dari komputer utama (Raspberry Pi/PC), gunakan skrip Python `tools/simulate_pi.py`:

```bash
# 1. Instalasi library serial
pip install pyserial

# 2. Jalankan skrip simulator (mode menu interaktif)
python tools/simulate_pi.py

# Opsional: mode one-shot langsung mengirim satu perintah
python tools/simulate_pi.py --cmd NORMAL
```
Skrip ini mendukung deteksi otomatis port serial USB ESP32 (`-p/--port`, `-b/--baud`, `-c/--cmd`), menampilkan log respon ESP32 secara real-time, serta menyediakan menu interaktif `[1]` `NORMAL`, `[2]` `CONSTANT JAMMING`, `[3]` `PERIODIC JAMMING`, `[4]` `SIMULASI FREEZE / UJI WATCHDOG`, dan `[0]` Keluar.

<a id="3-uji-keandalan-watchdog-timer-simulasi-freeze"></a>
### 3. Uji Keandalan Watchdog Timer (Simulasi Freeze)
Untuk memvalidasi keandalan mekanisme *hardware fail-safe*:
1. Hubungkan ESP32 dan buka Serial Monitor pada baudrate `115200` (atau pilih menu `[4]` pada `tools/simulate_pi.py`).
2. Kirim perintah `FREEZE` atau `9`.
3. Firmware akan dengan sengaja memasuki loop pengunci (*infinite blocking loop*) dan menghentikan rutinitas *feeding watchdog*.
4. **Hasil Verifikasi**: Tepat setelah **5 detik**, subsistem pengawas hardware ESP32 TWDT memicu interupsi panic:
   ```text
   E (XXXXX) task_wdt: Task watchdog got triggered. The following tasks did not reset the watchdog in time:
   E (XXXXX) task_wdt:  - loopTask (CPU 1)
   Rebooting...
   ```
5. Chip ESP32 seketika me-reboot CPU secara mandiri, mencetak `[RECOVERY] Sistem pulih otomatis dari Task Watchdog Reset!` di Serial Monitor, dan kembali ke status **Splash Screen & Self-Test** tanpa perlu tombol reset fisik ditekan oleh operator.

<a id="4-uji-timeout-fail-safe-ketiadaan-data-serial"></a>
### 4. Uji Timeout Fail-Safe Ketiadaan Data Serial
1. Kirimkan perintah status normal (`NORMAL`), amati LED Hijau menyala.
2. Hentikan pengiriman data serial dan tunggu selama **10 detik**.
3. **Hasil Verifikasi**: Sistem secara otomatis mendeteksi ketiadaan data valid (`SERIAL_TIMEOUT_MS`), mematikan semua LED, dan memperbarui layar OLED menjadi `STANDBY` (`Sinyal Belum Dipindai` / `Menunggu Data Host`).

---

<a id="lisensi"></a>
## 📄 Lisensi

Dokumentasi dan kode sumber proyek ini dikembangkan untuk pemenuhan tugas akademik Project-Based Learning (PBL) dan penelitian keselamatan navigasi spektrum maritim di lingkungan **Politeknik Negeri Batam**. Seluruh hak cipta dilindungi undang-undang.
