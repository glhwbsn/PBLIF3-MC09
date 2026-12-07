#ifndef PERIODIC_JAMMING_STATUS_H
#define PERIODIC_JAMMING_STATUS_H

#include <Adafruit_SSD1306.h>
#include "LedController.h"

class PeriodicJammingStatus {
public:
    /**
     * @brief Constructor — menerima referensi display OLED dan controller LED.
     * @param display  Referensi objek Adafruit_SSD1306 (diinisialisasi di main.cpp)
     * @param leds     Referensi objek LedController (diinisialisasi di main.cpp)
     */
    PeriodicJammingStatus(Adafruit_SSD1306 &display, LedController &leds);

    /**
     * @brief Render tampilan peringatan Periodic Jamming pada OLED dan aktifkan kedip LED Kuning.
     *
     * Dipanggil setiap siklus loop() saat state aktif = STATE_PERIODIC_JAMMING.
     */
    void show();

private:
    Adafruit_SSD1306 &_display;  // Referensi OLED (shared, bukan milik class ini)
    LedController    &_leds;     // Referensi controller LED (shared)
};

#endif // PERIODIC_JAMMING_STATUS_H
