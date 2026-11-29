// Cấu hình phần cứng + Thông số các task //
#pragma once

// Chân kết nối //
// ESP32 DevKit (WROOM-32, USB-UART CP2102).
#define LED1       19
#define LED2       18
#define LED3       23
#define BTN1        4
#define BTN2       13
#define I2C_SDA    32
#define I2C_SCL    33

#define OLED_W        128
#define OLED_H         64
#define OLED_ADDR    0x3C

// Cảm biến ánh sáng số BH1750 (lux) (I2C, chung bus với OLED). ADDR, GND -> 0x23, 3V3 -> 0x5C.
#define BH1750_ADDR      0x23
#define BH1750_ADDR_du_phong  0x5C
#define BH1750_RETRY_MS  5000   // không thấy BH1750 -> thử lại sau 5s, hệ thống vẫn chạy
#define I2C_WAIT_MS        50   // chờ mutex bus I2C tối đa

// Time (ms) //
#define LED1_PERIOD_MS      200   // Task 1: chu kỳ đầy đủ (100 ms sáng + 100 ms tắt)
#define SENSOR_PERIOD_MS    500   // Task 2
#define BTN_SCAN_MS          10   // Task 3, 4: chu kỳ quét nút
#define BTN_STABLE_COUNT      3   // 3 mẫu liên tiếp giống nhau (30 ms) mới chấp nhận
#define LED3_ON_MS         3000   // Task 5
#define OLED_PERIOD_MS      500   // Task 6
#define STAT_TIMER_MS      2000   // software timer in thống kê hệ thống

// Ngưỡng báo tối (Task 8), có trễ (hysteresis) để không bật/tắt liên tục quanh ngưỡng
#define DARK_ON_LUX          20
#define DARK_OFF_LUX         30

// Priority (số lớn = ưu tiên cao) //
#define PRIO_T1_LED1      2
#define PRIO_T2_SENSOR    2
#define PRIO_T3_BTN1      3
#define PRIO_T4_BTN2      3
#define PRIO_T5_LED3      4   // phản hồi semaphore nhanh nhất
#define PRIO_T6_OLED      1
#define PRIO_T7_CONTROL   2   // lệnh người dùng: phản hồi nhanh hơn OLED
#define PRIO_T8_ALARM     3

// Stack (đơn vị BYTE trên ESP-IDF) //
#define STK_SMALL      3072   // 2048 chỉ còn ~650 byte dư ở T5/T8 (đo bằng lệnh stat) -> tăng lên
#define STK_SENSOR     3072
#define STK_OLED       4096
#define STK_CONTROL    4096

// Core (ESP32 2 lõi) //
#define CORE_IO           1   // LED, nút: cần đáp ứng nhanh
#define CORE_BACKGROUND   0   // cảm biến, OLED, điều khiển: tác vụ nền

// Log + lệnh //
#define LOG_TEXT_LENGTH     64   // độ dài tối đa 1 dòng log
#define LOG_WAIT_MS         10   // chờ mutex Serial tối đa; quá thì bỏ dòng log, task không bị treo
#define CMD_QUEUE_LENGTH     4   // số dòng lệnh chờ xử lý
#define CMD_LENGTH          32
