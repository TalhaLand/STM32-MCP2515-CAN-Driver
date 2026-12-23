# STM32 MCP2515 CAN Bus Sürücüsü

[English](#english)

STM32F401RE'de dahili CAN birimi yok. Bu projede MCP2515 CAN denetleyicisini SPI üzerinden süren, HAL tabanlı bir C sürücüsü yazdım ve iki kartlı bir hareket bildirim uygulamasında kullandım.

> Durum: geliştirme sürüyor. Bilinen eksikler aşağıda.

## Uygulama

```
APDS-9930 --I2C--> STM32F401RE --SPI--> MCP2515 ==CAN==> MCP2515 --SPI--> STM32F401RE --> OLED (I2C)
                     (1. kart)                                              (2. kart)   --> HC-05 (UART)
```

1. kart hareketi algılayıp CAN üzerinden bildirir. 2. kart sonucu OLED ekrana yazar ve Bluetooth modülüne gönderir.

| ID | Yön | İçerik |
|---|---|---|
| 0x123 | 1 → 2 | Hareket var (1 bayt) / hareket yok (0 bayt) |
| 0x104, 0x105 | 1 → 2 | Butona basınca giden iki parçalı deneme yazısı |

## Sürücünün özellikleri

- 125 / 250 / 500 kbit/s (8 MHz kristal için)
- 11 bit ID ile mesaj gönderme ve alma, normal ve loopback mod
- Yazılan bit zamanlama değerlerini geri okuyup doğrulama
- Açılışta SPI bağlantı testi; INT pini yardımıyla MISO / MOSI hattı için arıza ipucu
- `saglik_control`: çipin ayarı bozulduysa yeniden kurma
- Gönderimde zaman aşımı, iletim hatası ve öncelik kaybı takibi

## Bağlantı (iki kartta aynı)

| MCP2515 | STM32F401RE |
|---|---|
| SCK | PB3 |
| MISO (SO) | PA6 |
| MOSI (SI) | PA7 |
| CS | PB5 |
| INT | PB4 |

I2C: PB6 (SCL), PB7 (SDA). 1. kartta APDS-9930 INT: PB0. 2. kartta HC-05: PA9 (TX), PA10 (RX).
CAN hattının iki ucunda 120 Ω sonlandırma direnci olmalı.

## Kullanım

CubeMX'te `CS` ve `Control_Pin` (INT) etiketli iki pin tanımlı olmalı.

```c
mcp_t mcp;
mcp.hspi = &hspi1;

if (mcp2515_init(&mcp, normal, low_speed_125kb, filter_accept_all) == 1)
{
    uint8_t veri[2] = {1, 2};
    mcp_send_message(&mcp, 0x123, veri, 2);
}

if (mcp_receive_message(&mcp) == 1)
{
    /* mcp.receive_id, mcp.receive_lenght, mcp.receive_data */
}
```

## Projeyi açma

`MCP2515/` klasörü iki projenin ortak sürücüsüdür. HAL dosyaları (`Drivers/`) repoda yok: projeyi STM32CubeIDE'ye alın, `.ioc` dosyasını açıp **Generate Code** deyin.

## Bilinen eksikler

- `CANINTF` oku-yaz ile temizleniyor; o anda gelen mesajın bayrağı silinebilir. Bit Modify komutuna geçilecek.
- `filter_accept_all` RXB0'da hatalı kareleri de alabilen modu (RXM = 11) kullanıyor.
- `filter_by_id` henüz belirli bir ID'ye göre filtrelemiyor.
- Extended (29 bit) ve remote kareler desteklenmiyor.
- `hata_control` henüz yazılmadı.

---

## English

HAL-based C driver for the MCP2515 SPI CAN controller on the STM32F401RE, which has no built-in CAN peripheral. It is used here in a two-board motion notification demo: board 1 reads an APDS-9930 sensor and reports over CAN, board 2 shows the result on an OLED and forwards it to an HC-05 Bluetooth module.

**Features:** 125/250/500 kbit/s (8 MHz crystal), 11-bit IDs, normal and loopback modes, bit timing read-back check, SPI connection test at start-up, periodic health check with re-initialisation, transmit timeout.

**Build:** `Drivers/` is not included. Import a project into STM32CubeIDE, open its `.ioc` and run **Generate Code**.

**Status:** work in progress. Known gaps: `CANINTF` is cleared by read-modify-write and may drop a flag, `filter_accept_all` uses the receive-any mode, `filter_by_id` does not filter by a specific ID yet, extended and remote frames are not supported.
