# Avoid Obstacle

We made a little tilt-controlled game for a university project using an STM32F3DISCOVERY board. You move a dot up and down by tilting the MPU6050 and try to avoid the lines scrolling across the OLED. The blue user button starts a new round.

[Watch the demo (MP4)](docs/demo.mp4)

## What we used

- **STM32F3DISCOVERY** with an STM32F303VCT6
- **MPU6050** gyroscope and **SSD1306 OLED** sharing the I²C bus on PB6 (SCL) and PB7 (SDA)
- **USB-to-UART adapter** for game messages at 115200 baud on PA2 (TX) and PA3 (RX)

The TIM6 interrupt sets a flag for each game update. The main loop reads the gyroscope, updates the game and draws the next frame.

## Build it

Import the repository as an existing project in STM32CubeIDE and build it there. On Linux or WSL, you can also build from the repository root with GNU Make and the Arm GNU `arm-none-eabi` toolchain on your `PATH`.

```sh
make -j
make size
```

The command-line build produces `build/avoid-obstacle.elf`. It was verified with Arm GNU Toolchain 13.3.Rel1.

## Credits and licenses

Course project by Michele Monaco, Ciro Frattini, Antonio Pio Montagna and Lorenzo Aniello Alessandrella.

The bundled STM32CubeF3 drivers keep their original headers and license notices. See the [CMSIS Apache-2.0 license](Drivers/CMSIS/LICENSE.txt), the [STM32F3 device notice](Drivers/CMSIS/Device/ST/STM32F3xx/LICENSE.txt) and the [STM32 HAL BSD 3-Clause license](Drivers/STM32F3xx_HAL_Driver/LICENSE.md).
