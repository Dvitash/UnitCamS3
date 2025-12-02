/**
 * @file hal_fs.cpp
 * @author Forairaaaaa
 * @brief
 * @version 0.1
 * @date 2024-08-06
 *
 * @copyright Copyright (c) 2024
 *
 */
#include "../hal_unitcam_s3_5mp.h"
#include "../hal_config.h"
#include <mooncake.h>
#include <Arduino.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

static const char* _config_file_path = "/config.json";

void HAL_UnitCamS3_5MP::_fs_init()
{
    spdlog::info("fs init");

    if (!LittleFS.begin(true))
    {
        popFatalError("littlefs init failed");
    }

    loadSystemConfig();
    _log_out_system_config();
}

void HAL_UnitCamS3_5MP::loadSystemConfig()
{
    spdlog::info("load system config");

    // Check exist
    if (!LittleFS.exists(_config_file_path))
    {
        spdlog::warn("no config file, create default");
        saveSystemConfig();
        return;
    }

    // Try open
    File file = LittleFS.open(_config_file_path, "r");
    if (!file)
    {
        spdlog::error("open {} failed", _config_file_path);
        return;
    }

    // Parse json
    JsonDocument doc;
    deserializeJson(doc, file);

    // Copy into buffer while keeping backwards compatibility with legacy configs
    if (doc.containsKey("groveBaud"))
        _data.config.groveBaud = doc["groveBaud"];
    if (doc.containsKey("groveFrameIntervalMs"))
        _data.config.groveFrameIntervalMs = doc["groveFrameIntervalMs"];

    file.close();
}

void HAL_UnitCamS3_5MP::saveSystemConfig()
{
    spdlog::info("save system config");

    // Try open
    File file = LittleFS.open(_config_file_path, "w");
    if (!file)
    {
        spdlog::error("open {} failed", _config_file_path);
        return;
    }

    // Parse json
    JsonDocument doc;

    doc["groveBaud"] = _data.config.groveBaud;
    doc["groveFrameIntervalMs"] = _data.config.groveFrameIntervalMs;

    serializeJson(doc, file);

    file.close();
}

void HAL_UnitCamS3_5MP::_log_out_system_config()
{
    spdlog::info("system config:");
    printf("grove baud: %lu\nframe interval (ms): %lu\n",
           static_cast<unsigned long>(_data.config.groveBaud),
           static_cast<unsigned long>(_data.config.groveFrameIntervalMs));
}
