# AUTOSAR SPI Driver

## Overview
This project implements the **AUTOSAR SPI (Serial Peripheral Interface) Driver** as part of the **Microcontroller Abstraction Layer (MCAL)**.  
The SPI Driver provides standardized services for communication over SPI hardware modules according to AUTOSAR 4.x specifications.

## Features
- Support for **Master** and **Slave** modes (depending on hardware).  
- Configurable **SPI Channels**  
- **Synchronous** and **Asynchronous** transmission modes.  
   
## File Structure
- `Spi.h` → AUTOSAR standard header file (API definitions).  
- `Spi.c` → Implementation of the SPI Driver services.  
- `Spi_Cfg.h` → Pre-compile configuration header (ECU-specific).  
- `Spi_PBcfg.c` → Post-build configuration source file.  
- `Spi_PBcfg.h` → Post-build configuration header file.  
- `Spi_Regs.h` → Hardware register definitions for SPI peripheral.  

## Usage
1. Initialize the SPI driver:  
   ```c
   Spi_Init(&Spi_ConfigType);
