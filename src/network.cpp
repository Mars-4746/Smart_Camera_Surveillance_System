#include "network.h"
#include "config.h"
#include <WiFi.h>
#include <HTTPClient.h>

#define SERVER_URL "http://192.168.0.166:5000/upload"

bool networkConnect() 
{
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) 
    {
        delay(500);
        attempts++;
    }

    return WiFi.status() == WL_CONNECTED;
}

bool sendFrame(camera_fb_t* fb) 
{
    if (fb == nullptr) 
    {
        return false;
    }
    if (WiFi.status() != WL_CONNECTED) 
    {
        return false;
    }

    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "image/jpeg");

    int responseCode = http.POST(fb->buf, fb->len);
    http.end();

    return responseCode == 200;
}