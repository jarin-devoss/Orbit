# Wiring the display

Hardware:

- ESP32 DevKit (30 pin) on a 30-pin expansion board with S/V/G headers
- 1.28" round GC9A01 display with 7 pins (`1.28"TFT VER1.0`, no BLK pin)

![Numbered wiring guide](wiring-guide.png)

| # | Display pin | Expansion board |
|---|---|---|
| 1 | VCC | **V** of D4 (3.3 V) |
| 2 | GND | **G** of D4 |
| 3 | SCL | **S** of D18 |
| 4 | SDA | **S** of D23 |
| 5 | DC | **S** of D27 |
| 6 | CS | **S** of D4 |
| 7 | RST | **S** of D26 |

S is signal, V is power and G is ground.

## Before connecting USB

- The jumper must be on **3.3V**. On 5V, the V pins can damage the display.
- Check the name printed next to each display pin against the wire on it.

## Wires

The display and the expansion board both have male pins, so use **female-female** wires.

With only male-female wires, put the display on a breadboard and run each wire from the same breadboard row to the expansion board:

![ESP32 board, straight breadboard and display](breadboard-straight.png)

## Photo credits

The board and display photos, including where they appear in the guide pictures, belong to their owners, who reserve all rights. They are third-party material, to be replaced with the project's own photos. `breadboard-straight.png` uses breadboard and display pictures of unknown source, whose rights belong to their owners too.

| File | Source |
|---|---|
| `images/esp32-expansion-board.jpg` | [DIYables](https://diyables.io/products/esp32-gpio-breakout-board-30-pin-gvs-expansion-shield) |
| `images/gc9a01-front-back.jpg`, `images/gc9a01-back.jpg` | [ProtoSupplies](https://protosupplies.com/product/ips-lcd-128-round-pcb-gc9a01/) |
