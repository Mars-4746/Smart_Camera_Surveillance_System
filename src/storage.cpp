#include "storage.h"
#include "FS.h"
#include "SD_MMC.h"

static int fileCounter = 0;

bool storageInit() 
{
    if (!SD_MMC.begin()) 
    {
        return false;
    }
    if (SD_MMC.cardType() == CARD_NONE) 
    {
        return false;
    }
    return true;
}

bool saveFrame(camera_fb_t* fb) 
{
    if (fb == nullptr) 
    {
        return false;
    }

    String path = "/img_" + String(fileCounter) + ".jpg";
    fileCounter++;

    File file = SD_MMC.open(path.c_str(), FILE_WRITE);
    if (!file) 
    {
        return false;
    }

    file.write(fb->buf, fb->len);
    file.close();
    return true;
}