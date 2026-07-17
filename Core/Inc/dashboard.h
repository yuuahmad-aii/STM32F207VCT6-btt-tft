#ifndef __DASHBOARD_H
#define __DASHBOARD_H

#include "ili9488.h"

// Initialize the static UI elements of the dashboard
void Dashboard_Init(void);

// Update the dynamic values (coordinates, feed, spindle, status)
void Dashboard_Update(float x, float y, float z, int feed, int spindle, const char* status);

#endif /* __DASHBOARD_H */
