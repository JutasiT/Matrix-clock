# Component documentation (datasheets)

Downloaded 2026-12-20 for every part in the BOM (ai-context/tasks/T02, schematic MC-EL-001 rev H), including optional and spare parts.
One folder per part. "Hestore copy" means the manufacturer's document as served by Hestore (it has one Hestore cover page).
"Page print" means a shop or wiki web page saved as PDF, because the part has no separate datasheet there.

**The PDFs are not redistributed in this repository**: they are copyrighted by their makers. Use the source links below to download them. The File column gives the name each document has in the maintainer's local copy.

| Folder | Part (tag) | File | Source |
|---|---|---|---|
| 01_LED_matrix_WS2812B | 16x16 WS2812B matrix, TavIR T39971 (-P1..-P3) | WS2812B_datasheet_Worldsemi.pdf | https://cdn-shop.adafruit.com/datasheets/WS2812B.pdf |
| | | TavIR_T39971_product_page.pdf (page print) | https://shop.tavir.hu/termek/kijelzo-led/led-kijelzo-matrix-7-szegmens/neopixel-hajlekony-led-matrix-16x16-rgb-led-ws2812b/ |
| | | Adafruit_NeoPixel_Uberguide_power_and_wiring.pdf | https://cdn-learn.adafruit.com/downloads/pdf/adafruit-neopixel-uberguide.pdf |
| 02_Controller_ESP32-S3-Zero | Waveshare ESP32-S3-Zero (-K1) | Waveshare_ESP32-S3-Zero_schematic.pdf | https://files.waveshare.com/wiki/ESP32-S3-Zero/ESP32-S3-Zero-Sch.pdf |
| | | Waveshare_ESP32-S3-Zero_wiki_pinout.pdf (page print) | https://www.waveshare.com/wiki/ESP32-S3-Zero |
| | | Espressif_ESP32-S3_datasheet.pdf | https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf |
| 03_PSU_MeanWell_LRS-50-5 | Mean Well LRS-50-5 (-T1) | MeanWell_LRS-50_datasheet.pdf | https://www.meanwell.com/Upload/PDF/LRS-50/LRS-50-SPEC.PDF |
| 04_Mains_inlet_AC-01 | IEC C14 inlet, switch, fuse holder AC-01 (-X1, -Q1) | Hestore_AC-01_product_page.pdf (page print) | https://www.hestore.hu/prod_10041697.html |
| 05_Fuse_5x20_T1A | 5x20 T1A fuse, ESKA (-F1) | Hestore_5x20_T1A_ESKA_product_page.pdf (page print) | https://www.hestore.hu/prod_10023709.html |
| 06_Mains_cord_AK-PC-06C | Schuko to C13 cord, 3 m (-W1) | AK-PC-06C_datasheet.pdf (Hestore copy) | https://www.hestore.hu/prod_10051581.html |
| 07_Capacitor_1000uF_10V | 1000 uF / 10 V low-ESR (-C1) | 1000uF_10V_low-ESR_datasheet.pdf (Hestore copy) | https://www.hestore.hu/prod_10028494.html |
| 08_Radar_LD2410C | Hi-Link LD2410C (-B1) | HLK-LD2410C_user_manual.pdf (Hestore copy) | https://www.hestore.hu/prod_10046482.html |
| | | HiLink_LD2410C_product_page.pdf (page print) | https://www.hlktech.net/index.php?id=1095 |
| 09_Light_sensor_GY-302_BH1750 | GY-302 / Rohm BH1750FVI (-B2) | BH1750FVI_datasheet_GY-302.pdf (Hestore copy) | https://www.hestore.hu/prod_10047998.html |
| 10_Microphone_INMP441 | INMP441 I2S mic module (-B3) | INMP441_datasheet.pdf (Hestore copy) | https://www.hestore.hu/prod_10043182.html |
| 11_Rotary_encoder_EC11B-RTM | EC11B-RTM encoder module (-S1, -S2) | Hestore_EC11B-RTM_product_page.pdf (page print) | https://www.hestore.hu/prod_10048980.html |
| 12_Temp_humidity_SHT40 | SHT40-M module (-B4) | Sensirion_SHT4x_datasheet.pdf | https://sensirion.com/media/documents/33FD6951/6A7C10A0/HT_DS_Datasheet_SHT4x_V7.3.pdf |
| 13_Level_shifter_optional | Adafruit Pixel Shifter #6066 (-K2, not fitted) | Adafruit_Pixel_Shifter_guide.pdf | https://cdn-learn.adafruit.com/downloads/pdf/adafruit-pixel-shifter.pdf |
| | Fallback SN74AHCT125N | TI_SN74AHCT125_datasheet_fallback.pdf | https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf |
| 14_Spare_ESP32-C3_SuperMini | ESP32-C3 SuperMini (owned, not used) | ESP32-C3_SuperMini_board_info.pdf (Hestore copy) | https://www.hestore.hu/prod_10048018.html |
| | | Espressif_ESP32-C3_datasheet.pdf | https://www.espressif.com/sites/default/files/documentation/esp32-c3_datasheet_en.pdf |

## Not downloaded (OPEN)
- LD2410C serial communication protocol (needed for radar settings in firmware): Hi-Link shares it only through a Google Drive link on https://www.hlktech.net/index.php?id=1095, which this environment can't reach. Download it there by hand.
- EC11 encoder series datasheet (Alps Alpine): no official copy reachable. The module is a generic EC11 clone; the Hestore page print has its specs.
- AC-01 inlet and ESKA fuse: Hestore has no datasheet file, only the product page (saved).
- Adafruit Pixel Shifter product page (www.adafruit.com is blocked here); the guide PDF covers the pinout. The 74HCT2G34 chip datasheet (Nexperia) is also blocked.
- Small parts with no datasheet needed: 330 ohm resistor, M3 screws, nuts, heat-set inserts, foam tape, grommet, glue, wire.
