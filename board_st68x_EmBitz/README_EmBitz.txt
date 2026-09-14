board_st68x - version EmBitz / STM32Cube HAL

Projet cible : STM32F091CCU6 (Cortex-M0)
IDE de reference : EmBitz 2.65

Ouvrir : board_st68x.ebp

Configuration reprise du projet CubeMX :
- USE_HAL_DRIVER
- STM32F091xC
- C11 / GNU11
- HAL STM32F0 + CMSIS du projet CubeMX
- startup : startup_stm32f091xc.s

Configuration EmBitz conservee :
- ARM GCC
- Cortex-M0
- ST-Link / EBlink
- SVD STM32F091x
- linker EmBitz stm32f091cc_flash.ld
- FLASH 256K / RAM 32K
- heap 0x200 / stack 0x400

Important :
La SPL du template EmBitz n'est pas utilisee. Le firmware utilise exclusivement STM32Cube HAL.
