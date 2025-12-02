# UnitCAMS3-5MP UserDemo

## Build

### Fetch Dependencies

```bash
python ./fetch_repos.py
```

## Desktop Build

#### Tool Chains

```bash
sudo apt install build-essential cmake
```

#### Build

```bash
mkdir build && cd build
```

```bash
cmake .. && make -j8
```

#### Run

```bash
cd desktop && ./app_desktop_build
```

## IDF Build

#### Tool Chains

[ESP-IDF v5.1.4](https://docs.espressif.com/projects/esp-idf/en/v5.1.4/esp32s3/index.html)

#### Build

cd C:\Users\dvita\esp\v5.1\esp-idf
export.ps1

```bash
cd platforms/unitcam_s3_5mp
```

```bash
idf.py build
```

#### Flash

```bash
idf.py -p <YourPort> flash -b 1500000
```

##### Flash AssetPool

```bash
parttool.py --port <YourPort> write_partition --partition-name=assetpool --input "path/to/AssetPool.bin"
```

If you run desktop build before, you can found `AssetPool.bin` at

`../../build/desktop/AssetPool.bin`.

## UnitCam S3 GROVE Stream

- WiFi access point and web streaming have been removed for the UnitCam S3 target. Frames are now pushed out of the GROVE connector so you can treat the camera as a high-speed UART image source.
- Yellow (G20) is UART TX/D+ and carries the JPEG bitstream, white (G19) is UART RX/D- (unused by default). The default baud rate is 2 Mbps and can be changed by editing `/config.json` (keys `groveBaud` and `groveFrameIntervalMs`) inside the LittleFS partition.
- Every frame is preceded by a 12-byte header: 4-byte magic `0x5543414D` (`"UCAM"`), 16-bit width, 16-bit height, and a 32-bit payload length followed by the raw JPEG buffer from `esp_camera`.
- Toggle the GROVE LED to confirm activity; if you do not read data fast enough you will simply lose frames—there is no WiFi fallback anymore.
# UnitCamS3
