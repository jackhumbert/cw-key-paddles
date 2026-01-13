#include <Arduino.h>
#include <driver/ledc.h>

#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

static const char build_time[] = __TIMESTAMP__;

#define SETUP_STACKSIZE 0x1200
SET_LOOP_TASK_STACK_SIZE(SETUP_STACKSIZE);

int left = 0;
int right = 0;

void setup() {
    // Serial.begin(115200);
    // vTaskDelay(1000);
    // Serial.printf("Built at: %s\n", build_time);

    gpio_config_t io_conf_analog = {
        .pin_bit_mask = (1ULL << GPIO_NUM_5) | (1ULL << GPIO_NUM_16),
        .mode = GPIO_MODE_INPUT,            
        .pull_up_en = GPIO_PULLUP_ENABLE,  
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&io_conf_analog);

    left = gpio_get_level(GPIO_NUM_16);
    right = gpio_get_level(GPIO_NUM_5);

    Keyboard.begin();
    USB.begin();


}

void loop() {       
    auto new_left = gpio_get_level(GPIO_NUM_16);
    auto new_right = gpio_get_level(GPIO_NUM_5);
    auto left_changed = new_left != left;
    auto right_changed = new_right != right;
    
    for (int i = 0; i < 10; i++) {
        left_changed &= gpio_get_level(GPIO_NUM_16) != left;
        right_changed &= gpio_get_level(GPIO_NUM_5) != right;
    }

    if (left_changed) {
        if (new_left)           
            Keyboard.release('1');
        else
            Keyboard.press('1');
        left = new_left;
    }   
    if (right_changed) {
        if (new_right) 
            Keyboard.release('3');
        else
            Keyboard.press('3');
        right = new_right;
    }
    vTaskDelay(1);
}   