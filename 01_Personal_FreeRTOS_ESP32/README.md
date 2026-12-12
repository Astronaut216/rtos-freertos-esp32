# Project cá nhân (70%) – FreeRTOS trên ESP32

Sinh viên: **Đặng Đình Mạnh** – MSSV **24119055** · GVHD: Huỳnh Hoàng Hà
Báo cáo: [`../03_Reports/Report_PersonalProject_FreeRTOS_24119055_EN.pdf`](../03_Reports/Report_PersonalProject_FreeRTOS_24119055_EN.pdf) (bản chính), bản tiếng Việt `_VI.pdf`

![Kiến trúc phần mềm](docs/figures/f2_software.png)

## Phần cứng (kit chạy thật: ESP32 DevKit WROOM-32, env esp32dev, COM5)

| Linh kiện | Chân ESP32 |
|---|---|
| LED1 / LED2 / LED3 (+220 Ω) | GPIO19 / 18 / 23 |
| BTN1 / BTN2 (nối GND, pull-up trong) | GPIO4 / 13 |
| OLED SSD1306 I2C 0x3C | SDA 32, SCL 33 |
| Cảm biến ánh sáng BH1750 I2C 0x23 (ADDR nối GND), VCC 3V3 | SDA 32, SCL 33 (chung bus với OLED) |

Kit + testboard dùng chung với nhóm (GV cho phép). Đổi chân trong `include/config.h`.
Cảm biến ánh sáng: BH1750 (lux), đã thay cho quang trở dùng ở lần chạy 16/11. Báo tối dưới `DARK_ON_LUX` 20 lx, hết tối từ `DARK_OFF_LUX` 30 lx. Bus I2C dùng chung được bảo vệ bằng `g_i2cMutex` [K15]. Driver BH1750 tự viết ở `src/bh1750.cpp` (không cần thư viện).

## Task

| Task | Core | Prio | Chu kỳ / sự kiện | Kỹ thuật |
|---|---|---|---|---|
| T1 led1 | 1 | 2 | 100 ms (T = 200 ms) | vTaskDelayUntil, pvParameters |
| T2 sensor | 0 | 2 | 500 ms | BH1750 (I2C, lux), mutex, event group, xTaskNotify |
| T3 btn1 | 1 | 3 | quét 10 ms | chống dội, vTaskDelay |
| T4 btn2 | 1 | 3 | quét 10 ms | xSemaphoreGive (binary) |
| T5 led3 | 1 | 4 | chờ semaphore | xSemaphoreTake, critical section |
| T6 oled | 0 | 1 | 500 ms | mutex, mutex bus I2C, critical section, xEventGroupWaitBits |
| T7 control | 0 | 2 | chờ queue set | queue lệnh + queue set, suspend/resume/prio, stack monitor |
| T8 alarm | 0 | 3 | chờ notification | xTaskNotifyWait |
| timer | daemon | – | 2 s | software timer → give semaphore cho Task 7 |

Mọi task gọi `xEventGroupSync` ở đầu nên cùng xuất phát. Log: mỗi task tự in, Serial được bảo vệ bằng recursive mutex `g_serialMutex`. Mỗi kỹ thuật đánh dấu `[K1]`..`[K15]` trong code, bảng tra ở đầu `src/main.cpp`.

## Chạy

1. VS Code + PlatformIO, mở thư mục này, chọn env `esp32dev`. Build ✓ → Upload → → Serial Monitor 115200.
2. Gõ lệnh trong Serial Monitor: `help`, `stat`, `light`, `give`, `s 1` / `r 1` (dừng / chạy lại LED1), `p 6 2` (đổi priority Task 6).
3. Không có kit: F1 → *Wokwi: Start Simulator* (`diagram.json`). Wokwi không có BH1750 nên OLED hiện `Light: --`, phần còn lại chạy bình thường.

Ghi chú:
- Đường dẫn có dấu ("ĐỢT 2") làm ld trên Windows lỗi → `platformio.ini` build ra `C:\Users\<tên>\.pio_build\rtos_24119055`; `scripts/copy_fw.py` chép firmware về `.pio/wokwi/` cho Wokwi.
- Windows cần driver CP210x (Silicon Labs) để hiện cổng COM.
- Upload không vào: giữ BOOT, nhấn RST, thả BOOT rồi upload lại.

## Kiểm thử trên kit (29/11/2026, BH1750)

Nạp qua COM5 (CP2102), Serial Monitor 115200. Số trong `[...]` là thời điểm tick (ms). Chi tiết ở Bảng 7 của report.

| # | Thao tác | Mong đợi | Kết quả |
|---|---|---|---|
| 1 | Cấp điện, mở Serial Monitor | 8 task qua điểm hẹn; thấy OLED và BH1750; LED1 nháy 5 lần/s | Đạt: `[339] T6 OLED OK tai 0x3C`, `[340] T7 8 task da qua diem hen`, `[340] T2 BH1750 OK tai 0x23` |
| 2 | Nhấn BTN1 | LED2 đảo mỗi lần nhấn, OLED đổi ON/OFF | Đạt: `[14009] BTN1 nhan -> LED2 ON` |
| 3 | Nhấn BTN2 | LED3 sáng 3 s, OLED đếm ngược rồi OFF | Đạt: `[47669] T5 nhan sem -> LED3 ON 3s` in trước dòng BTN2 cùng tick (Task 5 prio 4 chiếm CPU ngay) |
| 4 | Nhấn BTN2 khi LED3 đang sáng | lần nhấn được giữ (1 token), LED3 sáng lại ngay sau | Đạt (lần chạy 16/11/2026, code Task 4/5 không đổi) |
| 5 | Che / mở BH1750 | dưới 20 lx Task 8 báo tối, OLED hiện [TOI]; từ 30 lx hết tối | Đạt: `[104339] T8 CANH BAO: TOI (7 lx)`, xuống 0,8 lx; lần chạy khác `[99839] T8 het toi, binh thuong (112 lx)` |
| 6 | Gõ `s 1` rồi `r 1` | LED1 dừng rồi nháy lại, task khác vẫn chạy | Đạt: `[121609] Da suspend T1_led1`, `[132411] Da resume T1_led1` |
| 7 | Gõ `stat` | bảng 8 task, stack còn dư, heap, log bỏ = 0 | Đạt: stack còn dư thấp nhất 1456 B, heap 237928 B (thấp nhất 228552 B), drop 0 |

Ảnh terminal và ảnh trích video ở `docs/evidence/`. `docs/qemu_log.txt` là log giả lập của bản quang trở cũ, chỉ còn dùng để vẽ hình dòng thời gian trong `docs/make_figures.py`.

Video chạy thực nghiệm mạch thật: `demo/Demo_ThucNghiem_FreeRTOS_ESP32_BH1750.mp4` (ở thư mục gốc repo).
