# Đồ án RTOS – HK1 2026-2027, đợt 2 (GVHD: Huỳnh Hoàng Hà)

**Sinh viên:** Đặng Đình Mạnh – MSSV 24119055

| Project | Tỷ trọng | Thư mục |
|---|---|---|
| Cá nhân: FreeRTOS trên ESP32 | 70% | [`01_Personal_FreeRTOS_ESP32/`](01_Personal_FreeRTOS_ESP32/) |
| Nhóm: kiến trúc HW cho model AI nhẹ trên kit SoC (NPU DM-SA) | 30% | [`02_Group_HW_AI_Accelerator/`](02_Group_HW_AI_Accelerator/) |
| Báo cáo + slide tiến độ | – | [`03_Reports/`](03_Reports/) |

**Thành viên nhóm (project 30%):** Lê Ngọc Hoàn (24119038), Đặng Đình Mạnh (24119055). Thư mục `02_Group_HW_AI_Accelerator/` là bài chung của nhóm, giống nhau giữa các thành viên.

```
RTOS_Project/
├── 01_Personal_FreeRTOS_ESP32/   PlatformIO: 8 task + 1 software timer, 16 kỹ thuật FreeRTOS
│   ├── src/                      main.cpp, task_io.cpp, task_sensor.cpp, task_display.cpp, task_control.cpp
│   ├── include/                  config.h (chân, chu kỳ, priority, stack), app.h (đối tượng dùng chung)
│   ├── docs/                     hình cho report, log chạy QEMU, script vẽ hình
│   └── diagram.json, wokwi.toml  mô phỏng Wokwi
├── 02_Group_HW_AI_Accelerator/   (nhóm) literature → model Python QAT → golden C → spec → RTL → PetaLinux
└── 03_Reports/
    ├── Report_PersonalProject_FreeRTOS_24119055_EN.pdf   báo cáo chính (nộp)
    ├── Report_PersonalProject_FreeRTOS_24119055_VI.pdf   bản tiếng Việt
    └── Slide_Project_NPU_DMSA.pptx      slide project nhóm
```

## Trạng thái kiểm chứng (project cá nhân)

| Hạng mục | Trạng thái | Cách kiểm tra |
|---|---|---|
| Build ESP32 | OK, không cảnh báo (`-Wall`). RAM 6,9 %, Flash 29,1 % | `pio run -e esp32dev` |
| Chạy giả lập QEMU (ESP32) | OK: 8 task qua điểm hẹn, LED3 sáng đúng 3000 ms, semaphore gộp lần nhấn, báo tối 25/35 %, queue set (lệnh + timer), suspend/resume/prio, log bỏ = 0 | `docs/qemu_log.txt` |
| Chạy trên kit thật (29/11/2026, BH1750) | 7/7 kịch bản đạt: 8 task, OLED, BH1750, BTN1/LED2, BTN2/LED3 3 s, báo tối 20/30 lx, `s 1`/`r 1`, `stat`, drop 0 | Bảng 8 report, `docs/evidence/`, `demo/Demo_ThucNghiem_FreeRTOS_ESP32_BH1750.mp4` |
