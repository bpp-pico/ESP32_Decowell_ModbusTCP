# ESP32 Decowell Modbus TCP Client

ESP32-based Modbus TCP client for controlling Remote IO modules.

## Hardware Configuration

### ESP32 GPIO Pinout

| Pin | Function |
|-----|----------|
| GPIO 25 | Digital Input 1 (dI1 / _Sw1) |
| GPIO 26 | Digital Input 2 (dI2 / _Sw2) |
| GPIO 14 | Relay Output 1 (rY1) |
| GPIO 27 | Relay Output 2 (rY2) |
| GPIO 15 | Buzzer |
| GPIO 32 | LED 1 |
| GPIO 13 | LED 2 |

## Network Configuration

### ESP32 (Fixed IP)

| Parameter | Value |
|-----------|-------|
| IP Address | 192.168.99.81 |
| Subnet Mask | 255.255.255.0 |
| Gateway | 192.168.99.1 |

### WiFi

| Parameter | Value |
|-----------|-------|
| SSID | NextGen |
| Password | Engineering |

### Remote IO Module

| Parameter | Value |
|-----------|-------|
| IP Address | 192.168.99.80 |
| Port | 502 |

## Modbus TCP Configuration

### Output Coil Addresses

| Channel | Address (Decimal) | Address (Hex) |
|---------|-------------------|---------------|
| Output CH0 | 32768 | 0x8000 |
| Output CH1 | 32769 | 0x8001 |
| Output CH2 | 32770 | 0x8002 |
| Output CH3 | 32771 | 0x8003 |

### Supported Function Codes

- **FC 0x05** - Write Single Coil (used in this project)
- **FC 0x0F** - Write Multiple Coils

## I/O Mapping

| Input | Remote IO Output |
|-------|------------------|
| _Sw1 (GPIO 25) | Output CH0 (Address 32768) |
| _Sw2 (GPIO 26) | Output CH1 (Address 32769) |

## Dependencies

- [modbus-esp8266](https://github.com/emelianov/modbus-esp8266) v4.1.0+ (included in `lib/` folder)

## Build & Upload

```bash
# Build
pio run

# Upload
pio run --target upload

# Monitor Serial
pio device monitor
```

## Serial Monitor Output

```
=== ESP32 Modbus TCP Client ===
Configuring WiFi with fixed IP...
Connecting to WiFi....
WiFi Connected!
IP Address: 192.168.99.81
Connecting to Remote IO at 192.168.99.80...
Connected to Remote IO!
Sw1 changed to: 1
Sw2 changed to: 0
```
