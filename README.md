# CO3009 – Hệ thống đèn giao thông 2 tuyến đường

Bài tập lớn môn Vi xử lý – Vi điều khiển (CO3009), Trường Đại học Bách khoa – ĐHQG TP. Hồ Chí Minh.

## 1. Thông tin nhóm

- Lớp: L01
- Nhóm: 444-173
- Giảng viên hướng dẫn: TS. Lê Trọng Nhân

| Thành viên | MSSV | Nhiệm vụ |
| --- | --- | --- |
| Hoàng Văn Huy | 2211173 | Thiết kế FSM, logic điều khiển đèn giao thông và bộ định thời phần mềm |
| Bùi Nguyễn Nhật Tiến | 2213444 | Scheduler O(1), cấu hình phần cứng, giao tiếp ngoại vi và tích hợp hệ thống |

## 2. Giới thiệu dự án

Hệ thống mô phỏng điều khiển đèn tại giao điểm hai tuyến đường trên mạch XNUCLEO-F103RB (STM32F103RB). Chương trình được viết bằng C trên STM32CubeIDE, sử dụng kiến trúc phân lớp, Scheduler với nhịp 10 ms và các máy trạng thái hữu hạn (FSM).

Các chức năng chính:

- **Automatic:** điều khiển đèn tự động qua bốn pha, LCD hiển thị thời gian còn lại.
- **Manual:** chuyển pha bằng nút nhấn; pha vàng phải hết thời gian trước khi chuyển tiếp.
- **Tuning:** chọn, tăng/giảm, kiểm tra và xác nhận thời gian đèn; hiển thị xem trước màu đang chỉnh.
- Đọc nhiệt độ, độ ẩm từ DHT20 và hiển thị trên LCD I2C 16×2.
- Chống dội nút nhấn, hiệu chuẩn ánh xạ tín hiệu đèn và xử lý lỗi.
- Chuyển chế độ có khoảng đệm toàn đỏ 500 ms; khóa liên động trong chế độ vận hành giao thông.

## 3. Phần cứng và cấu hình

- Board XNUCLEO-F103RB, MCU STM32F103RB.
- Hai module đèn giao thông, bốn nút nhấn ngoài và nút USER.
- DHT20: địa chỉ I2C 7-bit `0x38`.
- LCD 16×2 I2C: địa chỉ 7-bit `0x21` (theo module của nhóm).
- ST-LINK, giao diện Serial Wire (SWD).
- TIM2: tick 10 ms cho Scheduler.

| Thiết bị | Chân Arduino | Chân MCU | User Label |
| --- | --- | --- | --- |
| Tuyến 1 – A | D3 | PB3 | TL1_A |
| Tuyến 1 – B | D4 | PB5 | TL1_B |
| Tuyến 2 – A | D5 | PB4 | TL2_A |
| Tuyến 2 – B | D6 | PB10 | TL2_B |
| MODE | D7 | PA8 | BTN_1 |
| NEXT | D8 | PA9 | BTN_2 |
| PLUS | D9 | PC7 | BTN_3 |
| MINUS | D10 | PB6 | BTN_4 |
| USER / BACK | — | PC13 | BTN_USER |
| I2C1 SCL | Khe I2C | PB8 | I2C1_SCL |
| I2C1 SDA | Khe I2C | PB9 | I2C1_SDA |
| LED trạng thái | — | PA5, PC9 | LED_1, LED_2 |

Bảng ánh xạ đã sử dụng cho hai module đèn:

| A | B | Trạng thái |
| --- | --- | --- |
| 0 | 0 | Tắt |
| 0 | 1 | Vàng |
| 1 | 0 | Xanh |
| 1 | 1 | Đỏ |

Nếu thay module đèn hoặc LCD, kiểm tra lại ánh xạ và địa chỉ I2C trước khi vận hành; các tham số nằm trong `Core/Inc/hardware_config.h`.

## 4. Cấu trúc mã nguồn

```text
BTL_VXL/
├── Core/
│   ├── Inc/                 # Header và cấu hình phần cứng
│   ├── Src/                 # Mã nguồn ứng dụng và HAL generated code
│   └── Startup/             # Startup code cho STM32F103RB
├── Drivers/                 # CMSIS và STM32F1xx HAL
├── BTL.ioc                  # Cấu hình STM32CubeMX
├── STM32F103RBTX_FLASH.ld    # Linker script
├── .project                 # Cấu hình project Eclipse
├── .cproject                # Cấu hình build
└── README.md
```

Các module trong `Core/Inc` và `Core/Src`:

| Module | Chức năng |
| --- | --- |
| `main` | Khởi tạo hệ thống, đăng ký task, dispatch |
| `scheduler` | Delta Queue, quản lý task định kỳ và one-shot |
| `software_timer` | Bộ định thời phần mềm cho FSM |
| `board_io` | Lớp truy xuất GPIO và I2C |
| `hardware_config.h` | Tham số phần cứng và thời gian |
| `button` | Đọc nút, chống dội, phát hiện nhấn và nhấn giữ |
| `traffic_light` | Điều khiển đèn, khóa liên động và xem trước màu |
| `calibration` | Hiệu chuẩn ánh xạ module đèn |
| `dht20` | Đọc và kiểm tra dữ liệu cảm biến |
| `lcd`, `display` | Giao tiếp LCD và định dạng nội dung |
| `global` | Dữ liệu chung, kiểm tra thời gian hợp lệ |
| `fsm_mode` | Điều phối chế độ và khoảng đệm toàn đỏ |
| `fsm_automatic` | Máy trạng thái tự động |
| `fsm_manual` | Máy trạng thái bằng tay |
| `fsm_tuning` | Máy trạng thái chỉnh thời gian |
| `self_test` | Tự kiểm thử Scheduler |

## 5. Scheduler và kiến trúc phần mềm

Scheduler sử dụng mảng tĩnh tối đa 16 task và hàng đợi chênh lệch thời gian (Delta Queue). `SCH_Update()` chỉ cập nhật tick và kiểm tra task đầu hàng đợi, đạt O(1). Việc chèn, xóa task được xử lý riêng; task one-shot được loại bỏ sau khi chạy.

| API | Vai trò |
| --- | --- |
| `SCH_Init()` | Khởi tạo bộ lập lịch |
| `SCH_Add_Task()` | Thêm task định kỳ hoặc one-shot |
| `SCH_Delete_Task()` | Xóa task theo ID |
| `SCH_Update()` | Cập nhật trong ngắt TIM2, O(1) |
| `SCH_Dispatch_Tasks()` | Thực thi task đến hạn ở vòng lặp chính |

Các FSM gọi API của module phụ trợ thay vì truy xuất HAL trực tiếp. Vòng lặp chính dispatch task, không sử dụng `HAL_Delay()` để điều khiển chu kỳ giao thông.

## 6. Hướng dẫn build và nạp chương trình

### 6.1. Chuẩn bị

Cài STM32CubeIDE, driver ST-LINK nếu cần, Git và kết nối board qua cổng lập trình ST-LINK.

### 6.2. Tải mã nguồn và import

```bash
git clone https://github.com/NhatTiens/BTL_VXL.git
cd BTL_VXL
```

1. Mở STM32CubeIDE, chọn **File → Open Projects from File System**.
2. Chọn thư mục `BTL_VXL` đã clone, chọn project và nhấn **Finish**.
3. Kiểm tra target STM32F103RB, cấu hình SYS Debug = Serial Wire, I2C1 và TIM2.
4. Build bằng **Project → Build Project** (Ctrl+B).

**Lưu ý:** theo báo cáo, cấu hình clock trong `BTL.ioc` và mã C hiện có khác nhau nhưng đều được thiết kế cho tick 10 ms. Nên build trực tiếp mã nguồn hiện có; nếu cần Generate Code, đồng bộ clock, PSC/ARR và các phần cấu hình liên quan trước khi sinh lại mã, sau đó kiểm thử lại.

### 6.3. Nạp và chạy

1. Kết nối các module theo bảng chân ở mục 3 và cấp nguồn phù hợp.
2. Kết nối ST-LINK với máy tính.
3. Chọn **Run → Run As → STM32 Cortex-M C/C++ Application** (hoặc Debug để kiểm tra biến).
4. Xác nhận nạp thành công, reset nếu cần và kiểm tra LCD, đèn, nút nhấn.

## 7. Hướng dẫn vận hành

Khi khởi động, thả tất cả nút trong 1 giây đầu để hệ thống xác định mức nghỉ. Với bảng mã đèn đã lưu hợp lệ, hệ thống chuyển sang chế độ Automatic sau khoảng đệm toàn đỏ.

| Nút | Automatic | Manual | Tuning |
| --- | --- | --- | --- |
| MODE (D7) | Sang Manual | Sang Tuning | Kiểm tra, lưu và về Automatic nếu hợp lệ |
| NEXT (D8) | — | Chuyển pha theo điều kiện | Chọn RED → GREEN → YELLOW |
| PLUS (D9) | — | — | Tăng 1 giây |
| MINUS (D10) | — | — | Giảm 1 giây |
| USER (PC13) | Khởi động lại chế độ tự động | Về Automatic | Hủy thay đổi và về Automatic |

### Automatic Mode

Thời gian mặc định: đỏ 8 s, xanh 5 s, vàng 3 s.

| Pha | Tuyến 1 | Tuyến 2 | Thời gian mặc định |
| --- | --- | --- | --- |
| 1 | Đỏ | Xanh | 5 s |
| 2 | Đỏ | Vàng | 3 s |
| 3 | Xanh | Đỏ | 5 s |
| 4 | Vàng | Đỏ | 3 s |

### Manual Mode

Nhấn NEXT để chuyển pha theo thứ tự trên. Trong pha vàng, cần đợi hết thời gian vàng trước khi nhấn NEXT để chuyển pha.

### Tuning Mode

Nhấn NEXT để chọn màu, PLUS/MINUS để chỉnh thời gian từ 1 đến 99 giây. Điều kiện lưu là `R = G + Y`. Nếu không hợp lệ, LCD báo ERR và giữ chế độ chỉnh. MODE lưu khi hợp lệ; USER hủy thay đổi.

Chế độ xem trước màu trên cả hai tuyến (`HW_TUNING_DUAL_PREVIEW = 1`) chỉ dùng trên mô hình thí nghiệm, không phải trạng thái vận hành giao thông. Khi cần khóa tuyến 2 ở đỏ trong Tuning, sử dụng cấu hình `HW_TUNING_DUAL_PREVIEW = 0` và kiểm thử lại.

## 8. Kiểm thử và xử lý sự cố

Các nội dung cần kiểm tra khi chạy trên mạch:

- Build và nạp chương trình đúng MCU; nạp lại được nhiều lần.
- Scheduler: task định kỳ, one-shot, xóa task và task trùng deadline.
- Automatic: đủ bốn pha và đúng thời gian cài đặt.
- Manual: nút nhấn chuyển pha đúng, không bỏ qua thời gian vàng.
- Tuning: tăng/giảm, từ chối giá trị không hợp lệ, lưu/hủy và cập nhật chu kỳ mới.
- Chuyển chế độ: toàn đỏ 500 ms, không đồng thời xanh trong vận hành giao thông.
- LCD hiển thị chế độ, thông tin DHT20 và cập nhật theo thời gian.

Nếu LCD không hiển thị, kiểm tra nguồn, SCL/SDA và địa chỉ I2C. Nếu nút không phản hồi, kiểm tra dây nối, thả nút khi khởi động và cơ chế chống dội. Nếu đèn sai màu, kiểm tra ánh xạ 2 bit. Nếu thời gian sai, kiểm tra clock TIM2 và PSC/ARR. Driver DHT20 hiện chưa có chuỗi khởi tạo lại khi calibration bit chưa sẵn sàng (hạn chế được ghi nhận trong báo cáo).

## 9. Mã nguồn nộp bài

- Repository: https://github.com/NhatTiens/BTL_VXL
- Nhánh chính: `main`.
- Commit/tag nộp bài: đối chiếu thông tin trên trang bìa báo cáo và tag trên GitHub.

Báo cáo và demo được nộp theo hướng dẫn của giảng viên.
