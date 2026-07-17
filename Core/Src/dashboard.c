#include "dashboard.h"
#include <stdio.h>
#include <string.h>

// Save previous values to only update when changed to avoid flickering
static float prev_x = -999.0;
static float prev_y = -999.0;
static float prev_z = -999.0;
static int prev_feed = -1;
static int prev_spindle = -1;
static char prev_status[32] = "";

void Dashboard_Init(void)
{
    // Clear whole screen
    ILI9488_FillScreen(TFT_BLACK);

    // 1. Top Bar (Header) - Height 40
    ILI9488_FillRect(0, 0, 480, 40, TFT_BLUE);
    ILI9488_DrawScaledString(10, 12, "Dtech CNC DASHBOARD", TFT_WHITE, TFT_BLUE, 2);

    // 2. Main Axis Box (Left side) - Width 260, Height 220
    ILI9488_FillRect(10, 50, 260, 210, TFT_DARKGREY);
    ILI9488_DrawRect(10, 50, 260, 210, TFT_WHITE);
    // Draw Axis Labels
    ILI9488_DrawScaledString(20, 70,  "X:", TFT_ORANGE, TFT_DARKGREY, 3);
    ILI9488_DrawScaledString(20, 130, "Y:", TFT_ORANGE, TFT_DARKGREY, 3);
    ILI9488_DrawScaledString(20, 190, "Z:", TFT_ORANGE, TFT_DARKGREY, 3);

    // 3. Parameters Box (Right side) - Width 190, Height 220
    ILI9488_FillRect(280, 50, 190, 210, TFT_LIGHTGREY);
    ILI9488_DrawRect(280, 50, 190, 210, TFT_WHITE);
    // Draw Param Labels
    ILI9488_DrawScaledString(290, 60, "FEED:", TFT_BLACK, TFT_LIGHTGREY, 2);
    ILI9488_DrawScaledString(290, 130,"SPINDLE:", TFT_BLACK, TFT_LIGHTGREY, 2);
    
    // Draw static tool number
    ILI9488_DrawScaledString(290, 200, "TOOL: T1", TFT_BLACK, TFT_LIGHTGREY, 2);

    // 4. Bottom Buttons (Height 40)
    int btn_w = 110;
    int btn_y = 270;
    
    // HOME Button
    ILI9488_FillRect(10, btn_y, btn_w, 40, TFT_BLUE);
    ILI9488_DrawScaledString(30, btn_y + 12, "HOME", TFT_WHITE, TFT_BLUE, 2);
    
    // ZERO Button
    ILI9488_FillRect(130, btn_y, btn_w, 40, TFT_YELLOW);
    ILI9488_DrawScaledString(150, btn_y + 12, "ZERO", TFT_BLACK, TFT_YELLOW, 2);
    
    // START Button
    ILI9488_FillRect(250, btn_y, btn_w, 40, TFT_GREEN);
    ILI9488_DrawScaledString(265, btn_y + 12, "START", TFT_BLACK, TFT_GREEN, 2);
    
    // STOP Button
    ILI9488_FillRect(370, btn_y, 100, 40, TFT_RED);
    ILI9488_DrawScaledString(390, btn_y + 12, "STOP", TFT_WHITE, TFT_RED, 2);

    // Reset tracking variables
    prev_x = -999.0;
    prev_y = -999.0;
    prev_z = -999.0;
    prev_feed = -1;
    prev_spindle = -1;
    memset(prev_status, 0, sizeof(prev_status));
}

void Dashboard_Update(float x, float y, float z, int feed, int spindle, const char* status)
{
    char buf[32];

    // Update Status if changed
    if (strcmp(status, prev_status) != 0) {
        // Clear old status area
        ILI9488_FillRect(300, 12, 170, 16, TFT_BLUE);
        ILI9488_DrawScaledString(300, 12, status, TFT_YELLOW, TFT_BLUE, 2);
        strcpy(prev_status, status);
    }

    // Update X
    if (x != prev_x) {
        snprintf(buf, sizeof(buf), "%7.3f", x);
        ILI9488_DrawScaledString(70, 70, buf, TFT_WHITE, TFT_DARKGREY, 3);
        prev_x = x;
    }

    // Update Y
    if (y != prev_y) {
        snprintf(buf, sizeof(buf), "%7.3f", y);
        ILI9488_DrawScaledString(70, 130, buf, TFT_WHITE, TFT_DARKGREY, 3);
        prev_y = y;
    }

    // Update Z
    if (z != prev_z) {
        snprintf(buf, sizeof(buf), "%7.3f", z);
        ILI9488_DrawScaledString(70, 190, buf, TFT_WHITE, TFT_DARKGREY, 3);
        prev_z = z;
    }

    // Update Feed
    if (feed != prev_feed) {
        snprintf(buf, sizeof(buf), "%5d", feed);
        ILI9488_DrawScaledString(290, 85, buf, TFT_BLACK, TFT_LIGHTGREY, 3);
        prev_feed = feed;
    }

    // Update Spindle
    if (spindle != prev_spindle) {
        snprintf(buf, sizeof(buf), "%5d", spindle);
        ILI9488_DrawScaledString(290, 155, buf, TFT_BLACK, TFT_LIGHTGREY, 3);
        prev_spindle = spindle;
    }
}
