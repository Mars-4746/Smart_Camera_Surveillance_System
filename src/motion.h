#ifndef MOTION_H
#define MOTION_H

void motionInit(); // sets up the PIR pin as an input, 
bool motionTriggered(); //this is the function will call every loop to ask "did motion just happen?"

#endif