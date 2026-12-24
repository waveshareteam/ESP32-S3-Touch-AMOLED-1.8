#include <stdbool.h>
#include <stdint.h>

#include "amoled_io.h"
#include "driver/i2c_master.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pcf85063a.h"

#define RTC_READ_PERIOD_MS 1000
#define RTC_PROBE_TIMEOUT_MS 100
#define RTC_SET_SAMPLE_TIME_WHEN_UNSET 1

static const char *TAG = "pcf85063_rtc";

static const pcf85063a_datetime_t s_sample_time = {
    .year = 2026,
    .month = 1,
    .day = 1,
    .dotw = 4,
    .hour = 0,
    .min = 0,
    .sec = 0,
};

static bool rtc_datetime_is_reasonable(const pcf85063a_datetime_t *time)
{
    return time != NULL &&
           time->year >= 2024 && time->year <= 2069 &&
           time->month >= 1 && time->month <= 12 &&
           time->day >= 1 && time->day <= 31 &&
           time->dotw <= 6 &&
           time->hour <= 23 &&
           time->min <= 59 &&
           time->sec <= 59;
}

static void rtc_log_time(const char *label, const pcf85063a_datetime_t *time)
{
    ESP_LOGI(TAG, "%s: %04u-%02u-%02u %02u:%02u:%02u dotw=%u",
             label,
             (unsigned)time->year,
             (unsigned)time->month,
             (unsigned)time->day,
             (unsigned)time->hour,
             (unsigned)time->min,
             (unsigned)time->sec,
             (unsigned)time->dotw);
}

static esp_err_t rtc_seed_if_unset(pcf85063a_dev_t *rtc)
{
    pcf85063a_datetime_t current_time = {0};
    esp_err_t ret = pcf85063a_get_time_date(rtc, &current_time);
    if (ret != ESP_OK) {
        return ret;
    }

    if (rtc_datetime_is_reasonable(&current_time)) {
        rtc_log_time("Current RTC time", &current_time);
        return ESP_OK;
    }

    ESP_LOGW(TAG, "RTC time looks unset or invalid");

#if RTC_SET_SAMPLE_TIME_WHEN_UNSET
    rtc_log_time("Writing sample RTC time", &s_sample_time);
    ret = pcf85063a_set_time_date(rtc, s_sample_time);
    if (ret != ESP_OK) {
        return ret;
    }

    vTaskDelay(pdMS_TO_TICKS(10));
    return pcf85063a_get_time_date(rtc, &current_time);
#else
    return ESP_OK;
#endif
}

void app_main(void)
{
    ESP_ERROR_CHECK(amoled_diagnostic_bus());
    bool v2 = false;
    const bool detected = amoled_probe_revision(&v2) == ESP_OK;
    ESP_LOGI(TAG, "Running on %s", !detected ? "unknown" : v2 ? "CO5300 + CST820" : "SH8601 + FT3168");
    ESP_LOGI(TAG, "PCF85063A component version %s", PCF85063A_LIBRARY_VERSION);

    i2c_master_bus_handle_t bus_handle = NULL;
    esp_err_t ret = amoled_i2c_start(&bus_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "I2C bus init failed: %s", esp_err_to_name(ret));
        return;
    }

    ret = i2c_master_probe(bus_handle, PCF85063A_ADDRESS, RTC_PROBE_TIMEOUT_MS);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "PCF85063A not found at 0x%02x: %s",
                 PCF85063A_ADDRESS, esp_err_to_name(ret));
        return;
    }

    pcf85063a_dev_t rtc = {0};
    ret = pcf85063a_init(&rtc, bus_handle, PCF85063A_ADDRESS);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "PCF85063A init failed: %s", esp_err_to_name(ret));
        return;
    }

    ret = rtc_seed_if_unset(&rtc);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "RTC startup check failed: %s", esp_err_to_name(ret));
        return;
    }

    while (true) {
        pcf85063a_datetime_t current_time = {0};
        ret = pcf85063a_get_time_date(&rtc, &current_time);
        if (ret == ESP_OK) {
            rtc_log_time("RTC", &current_time);
        } else {
            ESP_LOGE(TAG, "Failed to read RTC time: %s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(RTC_READ_PERIOD_MS));
    }
}
