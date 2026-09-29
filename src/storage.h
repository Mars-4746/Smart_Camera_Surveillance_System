#ifndef STORAGE_H
#define STORAGE_H

#include "esp_camera.h"

bool storageInit();
bool saveFrame(camera_fb_t* fb);

#endif