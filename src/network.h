#ifndef NETWORK_H
#define NETWORK_H

#include "esp_camera.h"

bool networkConnect();
bool sendFrame(camera_fb_t* fb);

#endif