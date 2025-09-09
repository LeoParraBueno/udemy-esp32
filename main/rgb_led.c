/**
 * @file rgb_led.c
 * @author Leonardo Parra Bueno (leonxhard24@gmail.com)
 * @brief Implementation file of the RGB LED module
 * @version 0.1
 * @date 2025-09-08
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include <stdbool.h>
#include "driver/ledc.h"
#include "rgb_led.h"

bool rgb_led_init_handle = false;
ledc_info_t ledc_ch[RGB_LED_CHANNEL_NUM];

/**
 * @brief Initializates the hardware needed to control the RGB LED
 * 
 */
static void rgb_led_pwm_init(void) {
    
    int rgb_ch;

    //RED LED configuration
    ledc_ch[0].channel = LEDC_CHANNEL_0;
    ledc_ch[0].gpio = RGB_LED_RED_GPIO;
    ledc_ch[0].mode = LEDC_HIGH_SPEED_MODE;
    ledc_ch[0].timer_index = LEDC_TIMER_0;

    //GREEN LED configuration
    ledc_ch[1].channel = LEDC_CHANNEL_1;
    ledc_ch[1].gpio = RGB_LED_GREEN_GPIO;
    ledc_ch[1].mode = LEDC_HIGH_SPEED_MODE;
    ledc_ch[1].timer_index = LEDC_TIMER_0;

    //BLUE LED configuration
    ledc_ch[2].channel = LEDC_CHANNEL_2;
    ledc_ch[2].gpio = RGB_LED_BLUE_GPIO;
    ledc_ch[2].mode = LEDC_HIGH_SPEED_MODE;
    ledc_ch[2].timer_index = LEDC_TIMER_0;

    //Configure TIMER
    ledc_timer_config_t timer_params = {
        .duty_resolution = LEDC_TIMER_8_BIT,
        .freq_hz = 100,
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .timer_num = LEDC_TIMER_0
    };

    ledc_timer_config(&timer_params);

    //Configure EACH CHANNEL
    for(rgb_ch = 0; rgb_ch < RGB_LED_CHANNEL_NUM; rgb_ch++){
        ledc_channel_config_t current_channel_params = {
            .channel = ledc_ch[rgb_ch].channel,
            .duty = 0,
            .hpoint = 0,
            .gpio_num = ledc_ch[rgb_ch].gpio,
            .intr_type = LEDC_INTR_DISABLE,
            .speed_mode = ledc_ch[rgb_ch].mode,
            .timer_sel = ledc_ch[rgb_ch].timer_index
        };
        ledc_channel_config(&current_channel_params);
    }

    rgb_led_init_handle = true;
}

/**
 * @brief Sets the RGB LED color manipulating the duty cycle of each LED
 * 
 * @param red_duty      Red component of the color
 * @param green_duty    Green component of the color
 * @param blue_duty     Blue component of the color
 */
static void rgb_led_set_color(uint8_t red_duty, uint8_t green_duty, uint8_t blue_duty) {

    //Setting the red LED PWM duty cycle
    ledc_set_duty(ledc_ch[0].mode, ledc_ch[0].channel, red_duty);
    ledc_update_duty(ledc_ch[0].mode, ledc_ch[0].channel);

    //Setting the green LED PWM duty cycle
    ledc_set_duty(ledc_ch[1].mode, ledc_ch[1].channel, green_duty);
    ledc_update_duty(ledc_ch[1].mode, ledc_ch[1].channel);

    //Setting the blue LED PWM duty cycle
    ledc_set_duty(ledc_ch[2].mode, ledc_ch[2].channel, blue_duty);
    ledc_update_duty(ledc_ch[2].mode, ledc_ch[2].channel);
}

void rgb_led_wifi_app_started(void){

    if(rgb_led_init_handle == false) rgb_led_pwm_init();

    rgb_led_set_color(255, 102, 255);
}


void rgb_led_http_server_started(void){
    
    if(rgb_led_init_handle == false) rgb_led_pwm_init();

    rgb_led_set_color(204, 255, 51);
}


void rgb_led_wifi_connected(void){
    
    if(rgb_led_init_handle == false) rgb_led_pwm_init();

    rgb_led_set_color(0, 255, 153);
}