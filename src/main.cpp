#include <Arduino.h>
#include "config.h"
#include "motion.h"
#include "camera.h"
#include "storage.h"
#include "network.h"

enum SystemState 
{
    STATE_IDLE,
    STATE_CAPTURE,
    STATE_SAVE_AND_SEND
};

static SystemState currentState = STATE_IDLE;

void setup() 
{
    Serial.begin(115200);

    motionInit();

    if (!cameraInit()) 
    {
        Serial.println("Camera init failed");
    }

    if (!storageInit()) 
    {
        Serial.println("SD card init failed");
    }

    if (!networkConnect()) 
    {
        Serial.println("Wi-Fi connect failed");
    }

    Serial.println("System ready. Watching for motion...");
}

void loop() 
{
    switch (currentState) 
    {

        case STATE_IDLE:
            if (motionTriggered()) 
            {
                Serial.println("Motion detected");
                currentState = STATE_CAPTURE;
            }
            break;

        case STATE_CAPTURE: 
        {
            camera_fb_t* fb = captureFrame();
            if (fb == nullptr) 
            {
                Serial.println("Capture failed");
                currentState = STATE_IDLE;
                break;
            }

            bool saved = saveFrame(fb);
            bool sent = sendFrame(fb);

            releaseFrame(fb);

            Serial.printf("Saved: %s, Sent: %s\n",
                          saved ? "yes" : "no",
                          sent ? "yes" : "no");

            currentState = STATE_SAVE_AND_SEND;
            break;
        }

            case STATE_SAVE_AND_SEND:
            currentState = STATE_IDLE;
            break;
    }
}