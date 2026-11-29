/*
 * bh1750.cpp - Driver tối giản cho cảm biến ánh sáng số BH1750 (I2C), không cần thư viện ngoài.
 * Bus I2C dùng chung với OLED -> người gọi PHẢI đang giữ g_i2cMutex.
 *
 * Datasheet BH1750FVI: 0x01 Power On, 0x10 Continuously H-Resolution Mode (1 lx, ~120 ms/lần đo).
 * Kết quả 16 bit: lux = raw / 1.2
 */
#include "app.h"
#include <Wire.h>

static uint8_t s_addr = 0;

static bool bh_cmd(uint8_t addr, uint8_t cmd) {
  Wire.beginTransmission(addr);
  Wire.write(cmd);
  return Wire.endTransmission() == 0;
}

bool bh1750_begin(uint8_t *addrOut) {
  static const uint8_t cand[] = {BH1750_ADDR, BH1750_ADDR_du_phong};
  s_addr = 0;
  for (uint8_t a : cand) {
    if (bh_cmd(a, 0x01)) { s_addr = a; break; }   // Power On
  }
  if (s_addr == 0) return false;
  if (!bh_cmd(s_addr, 0x10)) { s_addr = 0; return false; }   // đo liên tục, độ phân giải 1 lx
  if (addrOut) *addrOut = s_addr;
  return true;
}

bool bh1750_read(float *lux) {
  if (s_addr == 0) return false;
  if (Wire.requestFrom(s_addr, (uint8_t)2) != 2) return false;
  uint16_t raw = ((uint16_t)Wire.read() << 8) | Wire.read();
  *lux = raw / 1.2f;
  return true;
}
