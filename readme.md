# STM32F207 CNC Dashboard with ILI9488 Display

## 📋 Deskripsi Proyek

Proyek ini mengimplementasikan dashboard CNC real-time pada microcontroller **STM32F207VCT6** dengan menampilkan data mesin pada display LCD **ILI9488** (480×320 pixel). Program ini dirancang untuk menampilkan posisi sumbu (X, Y, Z), feed rate, spindle speed, dan status mesin secara real-time.

**Perangkat Target:** BTT TFT35 V3 dengan kontroller STM32F207

---

## 🎯 Fitur Utama

- ✅ **Display Real-Time**: Tampilkan koordinat sumbu X, Y, Z dengan presisi 3 desimal
- ✅ **Monitor Parameter Mesin**: Feed rate dan spindle speed
- ✅ **Status Indicator**: Tampilkan status operasional mesin (RUNNING, IDLE, dll)
- ✅ **UI Responsif**: Hanya update area yang berubah untuk mengurangi flicker
- ✅ **User Interface**: Tombol kontrol (HOME, ZERO, START, STOP) dengan warna berbeda
- ✅ **Font Scalable**: Dukungan untuk font dengan berbagai ukuran skala

---

## 📁 Struktur Folder

```
Core/
├── Inc/
│   ├── main.h              # Header utama dengan definisi pin LCD
│   ├── ili9488.h           # Header driver LCD ILI9488
│   ├── dashboard.h         # Header dashboard UI
│   ├── font.h              # Data font 8x16
│   └── stm32f2xx_*.h       # HAL driver headers
│
└── Src/
    ├── main.c              # Fungsi utama dan inisialisasi sistem
    ├── ili9488.c           # Implementasi driver LCD
    ├── dashboard.c         # Implementasi dashboard UI
    ├── stm32f2xx_hal_msp.c # MSP (MCU Support Package)
    ├── stm32f2xx_it.c      # Interrupt handlers
    ├── syscalls.c          # System calls
    └── system_stm32f2xx.c  # System initialization
```

---

## ⚙️ Komponen Software

### 1. **main.c** - Program Utama
Menginisialisasi:
- Sistem clock STM32F207
- GPIO (pin backlight LCD di PD12)
- FSMC (Flexible Static Memory Controller) untuk komunikasi LCD
- USB OTG (optional)
- Driver LCD (ILI9488)
- Dashboard UI

**Loop Utama:**
- Update dashboard dengan data CNC simulasi
- Simulasi pergerakan sumbu X, Y, Z
- Refresh rate: ~20 FPS (50ms per frame)

### 2. **ili9488.c** - Driver LCD ILI9488
Menyediakan fungsi:
- `ILI9488_Init()` - Inisialisasi display (gamma, power, frame rate, dll)
- `ILI9488_WriteReg()/WriteData()` - Komunikasi dengan controller
- `ILI9488_SetWindow()` - Set area untuk drawing
- `ILI9488_FillScreen()` - Isi seluruh layar dengan warna
- `ILI9488_FillRect()` - Gambar rectangle terisi
- `ILI9488_DrawRect()` - Gambar rectangle outline
- `ILI9488_DrawLine()` - Gambar garis dengan Bresenham algorithm
- `ILI9488_DrawChar()/DrawString()` - Gambar karakter dan string
- `ILI9488_DrawScaledChar()/DrawScaledString()` - Font dengan scale factor

**Resolusi:** 480×320 pixel (16-bit color)

### 3. **dashboard.c** - Dashboard UI
Menyediakan fungsi:
- `Dashboard_Init()` - Inisialisasi dan render UI statis
- `Dashboard_Update()` - Update nilai dinamis (posisi, feed, spindle, status)

**Layout Layar:**
```
┌─────────────────────────────────────────────────────┐
│  Dtech CNC DASHBOARD                          STATUS│
├────────────────────┬──────────────────────────────┤
│ X:    120.000      │ FEED:      1500              │
│ Y:    250.500      │ SPINDLE:  12000              │
│ Z:    -10.000      │ TOOL: T1                     │
├────────────────────┴──────────────────────────────┤
│[  HOME  ] [  ZERO  ] [ START  ] [   STOP   ]     │
└─────────────────────────────────────────────────────┘
```

**Warna UI:**
- Header (Top Bar): BIRU
- Axis Box: Abu-abu tua (DARKGREY)
- Parameter Box: Abu-abu terang (LIGHTGREY)
- Tombol:
  - HOME: BIRU
  - ZERO: KUNING
  - START: HIJAU
  - STOP: MERAH
- Teks Status: KUNING
- Teks Data: PUTIH/HITAM (sesuai background)

### 4. **font.h** - Font Data
- Font 8×16 pixel
- Mendukung karakter ASCII 32-126
- Digunakan untuk rendering text pada LCD

---

## 🔌 Hardware Connections

### Pin Configuration

**LCD (ILI9488) via FSMC:**
- Data Lines: PD0-PD15 (16-bit data bus)
- Address Lines: PA0-PA2, PC0-PC3, PD11-PD13
- Control Signals:
  - NE1 (Chip Select): FSMC_NE1
  - NOE (Output Enable): FSMC_NOE
  - NWE (Write Enable): FSMC_NWE
- **RS (Register/Data Select):** A23 (FSMC_A23) - Bit 24

**GPIO:**
- **Backlight (LED):** PD12 - Output PP (Push-Pull)

**FSMC Bank 1:**
- Base Address: 0x60000000
- Register Access: 0x60000000
- RAM Access: 0x60000000 + (1 << 24) = 0x61000000

---

## 🛠️ Build & Compilation

Proyek ini menggunakan **STM32CubeIDE** dengan:
- **Compiler:** ARM GCC
- **Linker Script:** STM32F207VCTX_FLASH.ld
- **Optimization:** -O2 (Optimize for speed)

### Build Command:
```bash
make -j$(nproc)  # Compile dengan multiple cores
```

Output: `Debug/STM32F207VCT6-btt-tft.elf`

---

## ▶️ Running the Program

1. **Flash ke Microcontroller:**
   - Gunakan STM32CubeIDE atau OpenOCD
   - File: `Debug/STM32F207VCT6-btt-tft.elf`

2. **Debug Mode:**
   - Launch: `STM32F207VCT6-btt-tft Debug.launch`

3. **Operasi:**
   - Display akan menampilkan dashboard setelah boot
   - Data posisi akan terupdate setiap 50ms
   - Simulasi menampilkan pergerakan linear pada sumbu

---

## 📊 Data Flow

```
main()
 ├─> HAL_Init()
 ├─> SystemClock_Config() [120 MHz]
 ├─> MX_GPIO_Init() [PD12 Backlight]
 ├─> MX_FSMC_Init() [LCD Communication]
 ├─> ILI9488_Init() [LCD Configuration]
 ├─> Dashboard_Init() [Render Static UI]
 │
 └─> while(1) Loop [Real-time Update]
      ├─> Dashboard_Update(x, y, z, feed, spindle, status)
      ├─> Simulate position change
      └─> HAL_Delay(50ms)
```

---

## 🔍 Key Constants & Macros

```c
// Color Definitions (16-bit RGB565)
#define TFT_BLACK       0x0000
#define TFT_WHITE       0xFFFF
#define TFT_BLUE        0x001F
#define TFT_RED         0xF800
#define TFT_GREEN       0x07E0
#define TFT_YELLOW      0xFFE0
#define TFT_ORANGE      0xFD20
#define TFT_DARKGREY    0x4208
#define TFT_LIGHTGREY   0xBDF7

// Display Resolution
#define SCREEN_WIDTH    480
#define SCREEN_HEIGHT   320
#define SCREEN_BPP      16  // Bits Per Pixel

// FSMC Memory Mapping
#define TFT_LCD_BASE    0x60000000
#define TFT_LCD_REG     *(__IO uint16_t *)(TFT_LCD_BASE)
#define TFT_LCD_RAM     *(__IO uint16_t *)(TFT_LCD_BASE + (1 << 24))
```

---

## 📈 Performa

- **Refresh Rate:** ~20 FPS (50ms per update)
- **Memory Usage:** ~50KB RAM (system) + framebuffer operations
- **CPU Load:** Minimal (FSMC hardware-driven)
- **Display Latency:** <100ms dari data input ke tampilan

---

## 🚀 Fitur yang Dapat Dikembangkan

1. **Touch Screen Support:** Implementasi capacitive/resistive touch untuk input button
2. **SD Card Logging:** Simpan G-code execution log
3. **Network Communication:** Koneksi Ethernet untuk remote monitoring
4. **Advanced Graphics:** Gambar 3D preview dari G-code
5. **Multi-language Support:** Lokalisasi UI
6. **Custom Themes:** Sistem tema warna yang dapat dikonfigurasi
7. **Real CNC Integration:** Koneksi dengan driver motor stepper/servo
8. **Data Persistence:** Save settings ke EEPROM/Flash

---

## 🐛 Troubleshooting

### Display tidak menyala:
- Cek koneksi power dan backlight (PD12)
- Verifikasi FSMC timing configuration
- Test dengan `ILI9488_FillScreen(TFT_WHITE)`

### Tampilan noise/distorsi:
- Adjust FSMC timing di `MX_FSMC_Init()`
- Check data line connections
- Verify GPIO pull-up/down configuration

### Update lambat:
- Monitor `Dashboard_Update()` execution time
- Optimize `ILI9488_SetWindow()` calls
- Consider double-buffering technique

---

## 📝 License

Proyek ini menggunakan STM32 HAL Library dari STMicroelectronics.
- Lihat: `LICENSE.txt` di folder Drivers/

---

## 📚 Referensi Teknis

- **MCU:** STM32F207VCT6 (STM32F2 series)
- **Display:** ILI9488 Controller, 480×320 resolution, 16-bit color
- **Interface:** FSMC (Flexible Static Memory Controller)
- **Display Board:** BTT TFT35 V3 (BigTreeTech)
- **Development Tool:** STM32CubeIDE v1.x

---

**Author:** Dtech CNC Project  
**Date:** 2026  
**Status:** ✅ Active Development

