#ifndef CONFIG_H
#define CONFIG_H

// ---- Wi-Fi credentials ----
#define WIFI_SSID     "WIFI_SSID "
#define WIFI_PASSWORD "WIFI_PASSWORD"

// ---- Pin definitions ----
#define PIR_PIN       13   // PIR sensor output pin 
#define FLASH_LED_PIN 4    // Onboard flash LED,  ESP32-CAM

// ---- Timing ----
#define MOTION_DEBOUNCE_MS 2000   // This constant will let our motion code say 
                                  //"ignore anything for 2 seconds after a trigger" 
                                  //so one wave of a hand doesn't count as 20 separate motion events.

#endif