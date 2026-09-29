#ifndef CAMERA_H
#define CAMERA_H

#include "esp_camera.h"

bool cameraInit();
camera_fb_t* captureFrame(); // returns a pointer (camera_fb_t*) to the captured image data, not the image itself
void releaseFrame(camera_fb_t* fb); // releases the memory used by the captured image data, freeing it for future captures

#endif