#pragma once
/* Typen und Konstanten aus ESP-IDF/FreeRTOS, soweit oxo_ui.c sie am PC braucht */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#define CONFIG_ESP_SDR_OXOCARD 1
#define CONFIG_IDF_TARGET_ESP32 1
typedef void *QueueHandle_t; typedef void *SemaphoreHandle_t; typedef void *TaskHandle_t;
typedef uint32_t nvs_handle_t; typedef int esp_err_t; typedef int BaseType_t; typedef uint32_t TickType_t;
#define portMAX_DELAY 0xffffffffu
#define pdTRUE 1
#define pdFALSE 0
#define pdMS_TO_TICKS(x) (x)
#define ESP_OK 0
#define NVS_READWRITE 1
#define NVS_READONLY 0
#define MALLOC_CAP_SPIRAM 1
#define MALLOC_CAP_INTERNAL 2
#define MALLOC_CAP_8BIT 4
#define GPIO_MODE_INPUT 1
#define GPIO_PULLUP_ENABLE 1
#define GPIO_PULLUP_DISABLE 0
#define GPIO_PULLDOWN_DISABLE 0
#define GPIO_INTR_DISABLE 0
typedef struct { uint64_t pin_bit_mask; int mode, pull_up_en, pull_down_en, intr_type; } gpio_config_t;
extern int16_t dsps_fft_w_table_sc16[];
