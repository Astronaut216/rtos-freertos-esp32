/*
 * task_sensor.cpp - Task 2 (đọc cảm biến ánh sáng BH1750) + Task 8 (báo tối)
 */
#include "app.h"

// =====================================================================
// Task 2: đọc BH1750 (lux) 500 ms/lần, lưu vào biến toàn cục g_light
// =====================================================================
void task2_sensor(void *pv) {
  bool dark = false;          // trạng thái báo tối cục bộ (có hysteresis)
  [[maybe_unused]] bool bhOk = false;          // BH1750 đã khởi tạo được chưa
  [[maybe_unused]] uint32_t bhRetry = 0;       // đếm chu kỳ để thử lại BH1750

  app_sync_start(EV_T2);
  TickType_t wake = xTaskGetTickCount();
  for (;;) {
    float lux = 0;
    bool  luxOk = false;
#ifdef SIM_LUX
    // Chỉ dùng khi chạy giả lập QEMU (env qemu_esp32): QEMU không có BH1750.
    // Tạo tín hiệu "sáng dần - tối dần" 0..100 lx, chu kỳ 20 s để thử ngưỡng báo tối của Task 8.
    {
      uint32_t ph = (xTaskGetTickCount() * portTICK_PERIOD_MS / 500) % 40;   // 0..39
      lux   = (ph < 20 ? ph : 39 - ph) * 100.0f / 19;
      luxOk = true;
    }
#else
    // BH1750 (I2C): chỉ đụng bus khi đang giữ g_i2cMutex [K15] (Task 6 cũng dùng bus cho OLED)
    if (xSemaphoreTake(g_i2cMutex, pdMS_TO_TICKS(I2C_WAIT_MS)) == pdTRUE) {
      if (!bhOk && bhRetry == 0) {
        uint8_t addr = 0;
        bhOk = bh1750_begin(&addr);
        if (bhOk) app_log("T2 BH1750 OK tai 0x%02X", addr);
        else app_log("T2 khong thay BH1750 (SDA=%d SCL=%d), thu lai sau %ds",
                     I2C_SDA, I2C_SCL, BH1750_RETRY_MS / 1000);
      }
      if (bhOk) {
        luxOk = bh1750_read(&lux);
        if (!luxOk) { bhOk = false; app_log("T2 mat ket noi BH1750"); }
      }
      xSemaphoreGive(g_i2cMutex);
    }
    if (!bhOk && ++bhRetry >= BH1750_RETRY_MS / SENSOR_PERIOD_MS) bhRetry = 0;
#endif

    // Ghi biến toàn cục dưới mutex [K6]: Task 6 / Task 7 không bao giờ đọc được
    // bản ghi "nửa cũ nửa mới" (nhiều trường, không thể ghi nguyên tử).
    if (xSemaphoreTake(g_lightMutex, pdMS_TO_TICKS(20)) == pdTRUE) {
      g_light.lux  = lux;
      g_light.bhOk = luxOk;
      g_light.count++;
      g_light.tick = xTaskGetTickCount();
      xSemaphoreGive(g_lightMutex);
    } else {
      app_log("T2 khong lay duoc mutex, bo mau nay");
    }
    xEventGroupSetBits(g_events, EV_SENSOR_OK);    // [K9] báo Task 6: đã có dữ liệu thật

    // Báo tối có trễ: chỉ thông báo khi trạng thái ĐỔI -> Task 8 không bị đánh thức vô ích.
    // Không có dữ liệu BH1750 thì giữ nguyên trạng thái cũ.
    if (luxOk) {
      bool newDark = dark ? (lux < DARK_OFF_LUX) : (lux < DARK_ON_LUX);
      if (newDark != dark) {
        dark = newDark;
        // [K10] Task notification thay cho queue 1 phần tử: nhanh hơn, không cần tạo đối tượng.
        // Giá trị gửi kèm: bit 16 = trạng thái tối, bit 0..15 = lux (làm tròn).
        uint32_t luxInt = lux > 65535 ? 65535 : (uint32_t)(lux + 0.5f);
        xTaskNotify(g_task[ID_T8], ((uint32_t)dark << 16) | luxInt, eSetValueWithOverwrite);
      }
    }

    vTaskDelayUntil(&wake, pdMS_TO_TICKS(SENSOR_PERIOD_MS));   // [K3] đúng 500 ms/lần
  }
}

// =====================================================================
// Task 8: chờ thông báo từ Task 2, cập nhật cờ g_dark và ghi log [K10]
// =====================================================================
void task8_alarm(void *pv) {
  app_sync_start(EV_T8);
  for (;;) {
    uint32_t v = 0;
    // Blocked tới khi Task 2 notify. Xoá toàn bộ giá trị khi thoát (ULONG_MAX).
    xTaskNotifyWait(0, ULONG_MAX, &v, portMAX_DELAY);
    bool dark = (v >> 16) & 1;
    g_dark = dark;
    app_log("T8 %s (%lu lx)", dark ? "CANH BAO: TOI" : "het toi, binh thuong",
            (unsigned long)(v & 0xFFFF));
  }
}
