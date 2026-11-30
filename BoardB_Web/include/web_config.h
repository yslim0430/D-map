#pragma once

// Exhibition Wi-Fi. Password must contain 8..63 ASCII characters.
static const char AP_SSID[] = "Elevator_Demo";
static const char AP_PASSWORD[] = "elevator2026";
static const int AP_CHANNEL = 1;       // If congested, try 6 or 11, then re-upload.
static const int AP_MAX_CLIENTS = 4;   // Includes the display laptop.
static_assert(sizeof(AP_PASSWORD) - 1 >= 8 && sizeof(AP_PASSWORD) - 1 <= 63,
              "Wi-Fi password must have 8..63 characters");
