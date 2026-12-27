#pragma once
#include <ETH.h>
#include <SPI.h>

// Waveshare ESP32-S3-POE-ETH, SKU 28771, without camera.
inline bool beginWaveshareEthernet() {
  constexpr int sck=13, miso=12, mosi=11, cs=14, irq=10, rst=9;
  return ETH.begin(ETH_PHY_W5500, 1, cs, irq, rst, SPI2_HOST, sck, miso, mosi, 20);
}
