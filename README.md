# BTL CO3009 – Hệ thống đèn giao thông 2 tuyến

**Môn:** Vi xử lý – Vi điều khiển (CO3009) – Trường Đại học Bách khoa, ĐHQG-HCM
**Giảng viên:** TS. Lê Trọng Nhân – **Lớp:** L01 – **Nhóm:** Banana Pi

| Thành viên | MSSV | Phụ trách |
|---|---|---|
| Đoàn Nguyễn Phương Duy | 2410490 | button, traffic_light, global, fsm_automatic, fsm_tuning |
| Đỗ Đăng Khôi | 2411681 | lcd, dht20, lcd_screen |
| Bùi Quang Duy | 2410482 | scheduler, software_timer, fsm_manual, main, cấu hình phần cứng (.ioc) |

---

## Giới thiệu

Hệ thống điều khiển đèn giao thông cho một ngã tư hai tuyến, chạy trên kit **XNUCLEO-F103RB** (STM32F103RB, Cortex-M3, 8 MHz), lập trình bằng C với thư viện HAL trên **STM32CubeIDE**.

Toàn bộ chương trình chạy trên một **scheduler cộng tác** (`SCH_Update` O(1)) với tick 10 ms từ ngắt TIM2. Chương trình không dùng `HAL_Delay` trong vòng lặp chính, và các máy trạng thái (FSM) không gọi trực tiếp hàm HAL.

## Chức năng

- **Chế độ tự động:** hai tuyến luân phiên đỏ, xanh, vàng. Mặc định xanh 3 s, vàng 2 s, đỏ 5 s (đỏ = xanh + vàng).
- **Chế độ bằng tay:** chọn tuyến được đi bằng nút nhấn, kèm trạng thái cả hai tuyến chớp vàng.
- **Chế độ chỉnh thời gian:** chỉnh thời gian đỏ, xanh, vàng trong khoảng 1 s đến 99 s, mỗi lần tăng 1 s. Giá trị chỉ được lưu khi hợp lệ.
- **Chuyển chế độ an toàn:** mỗi lần đổi chế độ, cả hai tuyến sáng đỏ 1 s.
- **Màn hình LCD 16×2 (I2C):** dòng 1 hiển thị chế độ và số giây còn lại, dòng 2 hiển thị nhiệt độ và độ ẩm từ cảm biến DHT20 (đọc mỗi 1 s).

## Phần cứng

| Thiết bị | Chân Arduino | Chân STM32 |
|---|---|---|
| Đèn giao thông 1 | D3, D4 | PB3, PB5 |
| Đèn giao thông 2 | D5, D6 | PB4, PB10 |
| Nút nhấn 1, 2 | D7, D8 | PA8, PA9 |
| Nút nhấn 3, 4 | D9, D10 | PC7, PB6 |
| DHT20 (0x38), LCD (0x21) | D15 (SCL), D14 (SDA) | PB8, PB9 |
| LED heartbeat (LD2) | – | PA5 |

Mã màu của module đèn (tín hiệu 1, tín hiệu 2): `00` tắt, `01` vàng, `10` xanh, `11` đỏ.

## Cách vận hành

Sau khi cấp nguồn hoặc reset, hệ thống vào chế độ tự động. Các nút dùng như sau:

| Nút (chân) | Chế độ tự động | Chế độ bằng tay | Chế độ chỉnh thời gian |
|---|---|---|---|
| Nút 1 (D7) | `BUTTON_CHANGE_MODE`: sang chế độ bằng tay | `BUTTON_CHANGE_MODE`: sang chế độ chỉnh | `BTN_CHANGE_MODE`: về chế độ tự động |
| Nút 2 (D8) | – | `BUTTON_TOGGLE_LINE`: đổi trạng thái đèn | `BTN_SELECT`: chọn đèn (đỏ, xanh, vàng) |
| Nút 3 (D9) | – | – | `BTN_INCREASE`: tăng 1 s (vượt 99 s về 1 s) |
| Nút 4 (D10) | – | – | `BTN_CONFIRM`: kiểm tra và lưu |

Vòng chuyển chế độ: **tự động → bằng tay → chỉnh thời gian → tự động**.

## Kiến trúc phần mềm

- **Scheduler:** mảng tĩnh tối đa 15 task, sắp theo `Delay` tương đối. Hỗ trợ task chu kỳ và task one-shot (`Period = 0`).
- **Task trong hệ thống:** `timer_run`, `button_read`, `fsm_automatic_run`, `fsm_manual_run`, `fsm_tuning_run` (mỗi 10 ms), `task_lcd_update` (10 ms), `task_dht20_request` (1 s), `task_led_pa5` (500 ms), và task one-shot đọc kết quả DHT20.
- **Software timer:** `TIMER_AUTO`, `TIMER_MANUAL`, `TIMER_TUNING`.
- **Máy trạng thái:** dùng chung biến `status` trong `global`; chuyển chế độ đi qua trạng thái `SWITCH_ALL_RED`.

## Cấu trúc thư mục

```
Den-Giao-Thong_BananaPie/
├── README.md
└── DenGiaoThong/
    ├── Core/
    │   ├── Inc/   global.h, scheduler.h, software_timer.h, button.h, traffic_light.h,
    │   │          fsm_automatic.h, fsm_manual.h, fsm_tuning.h,
    │   │          dht20.h, lcd.h, lcd_screen.h, main.h, ...
    │   └── Src/   global.c, scheduler.c, software_timer.c, button.c, traffic_light.c,
    │              fsm_automatic.c, fsm_manual.c, fsm_tuning.c,
    │              dht20.c, lcd.c, lcd_screen.c, main.c, ...
    ├── Drivers/   (HAL và CMSIS do STM32CubeMX sinh)
    ├── DenGiaoThong.ioc
    └── STM32F103RBTX_FLASH.ld
```

## Build và nạp chương trình

1. Clone: `git clone https://github.com/quangduy1502/Den-Giao-Thong_BananaPie.git`
2. Mở STM32CubeIDE, chọn File → Open Projects from File System, rồi chọn thư mục `DenGiaoThong`.
3. Kiểm tra cấu hình: board NUCLEO-F103RB, SYS → Debug: Serial Wire.
4. Build (Ctrl + B) và nạp xuống mạch (Run).

## Nhánh

- `main`: nhánh chính, tích hợp các phần của từng thành viên.
- `final`: bản nộp bài.
