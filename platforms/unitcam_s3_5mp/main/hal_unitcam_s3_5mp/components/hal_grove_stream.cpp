/**
 * @file hal_grove_stream.cpp
 * @brief Pushes captured frames over the Grove UART header.
 */
#include "../hal_unitcam_s3_5mp.h"
#include "../hal_config.h"
#include <Arduino.h>
#include <mooncake.h>
#include <esp_camera.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

namespace
{
constexpr uint32_t kFrameMagic = 0x5543414d; // "UCAM"

struct __attribute__((packed)) GroveFrameHeader
{
    uint32_t magic = kFrameMagic;
    uint16_t width = 0;
    uint16_t height = 0;
    uint32_t length = 0;
};

HardwareSerial g_grove_serial(1);
TaskHandle_t g_stream_task = nullptr;

void grove_stream_task(void* param)
{
    const uint32_t frameDelay = HAL::GetSystemConfig().groveFrameIntervalMs;
    bool led_on = false;

    while (true)
    {
        camera_fb_t* frame = esp_camera_fb_get();
        if (frame == nullptr)
        {
            spdlog::error("camera capture failed");
            HAL::Delay(10);
            continue;
        }

        GroveFrameHeader header;
        header.width = frame->width;
        header.height = frame->height;
        header.length = frame->len;
        g_grove_serial.write(reinterpret_cast<uint8_t*>(&header), sizeof(header));
        g_grove_serial.write(frame->buf, frame->len);

        esp_camera_fb_return(frame);

        led_on = !led_on;
        HAL::SetLedState(led_on);
        HAL::FeedTheDog();

        if (frameDelay > 0)
        {
            HAL::Delay(frameDelay);
        }
    }
}
} // namespace

void HAL_UnitCamS3_5MP::startGroveStream()
{
    if (g_stream_task != nullptr)
    {
        spdlog::warn("grove stream already running");
        return;
    }

    const uint32_t baud = HAL::GetSystemConfig().groveBaud > 0 ? HAL::GetSystemConfig().groveBaud : 2000000;
    g_grove_serial.begin(baud, SERIAL_8N1, HAL_PIN_GROVE_RX, HAL_PIN_GROVE_TX);
    spdlog::info("streaming frames over Grove at {} baud (RX=G{}, TX=G{})", baud, HAL_PIN_GROVE_RX, HAL_PIN_GROVE_TX);

    xTaskCreatePinnedToCore(grove_stream_task, "grove_stream", 4096, this, 5, &g_stream_task, 0);
}
