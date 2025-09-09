/**
 * @file rgb_led.h
 * @author Leonardo Parra Bueno (leonxhard24@gmail.com)
 * @brief Status RGB LED component header file
 * @version 0.1
 * @date 2025-09-03
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#ifndef RGB_LED_H
#define RGB_LED_H

// RGB LED GPIOs DEFINITIONS
#define RGB_LED_RED_GPIO    21
#define RGB_LED_GREEN_GPIO  22
#define RGB_LED_BLUE_GPIO   23

//RGB LED NUMBER OF CHANNELS DEFINITION
#define RGB_LED_CHANNEL_NUM 3

// RGB LED CONFIGURATION TYPE STRUCT
typedef struct {
    int channel;
    int gpio;
    int mode;
    int timer_index;
} ledc_info_t;

/**
 * @brief Color to indicate the Wifi application has sterted
 * 
 */
void rgb_led_wifi_app_started(void);

/**
 * @brief Color to indicate the HTTP server has started
 * 
 */
void rgb_led_http_server_started(void);

/**
 * @brief Color to indicate the ESP32 is connected to an access point
 * 
 */
void rgb_led_wifi_connected(void);

#endif // RGB_LED_H