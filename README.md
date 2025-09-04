# STM32 LAN8720 Web Server

This project creates a simple web server using STM32F407VGT6 microcontroller and LAN8742 (LAN8720) PHY chip over Ethernet connection. It extends the basic ping functionality to include HTTP web server capabilities.

## 🚀 Features

- **STM32F407VGT6** ARM Cortex-M4 microcontroller (168 MHz)
- **LAN8742** Ethernet PHY chip (RMII interface)
- **LwIP Stack** with TCP/IP protocol support
- **HTTP/1.1** web server (Port 80)
- **Static IP** configuration (192.168.0.50)
- **USART Debug** support (115200 baud)
- **Hardware Checksum** calculation
- **DMA** based data transfer
- **Zero-copy Ethernet Driver** for efficient data transfer
- **Automatic Link Detection** with real-time monitoring
- **ICMP Support** for ping functionality

## 📋 Hardware Requirements

### Microcontroller
- STM32F407VGT6 (LQFP100 package)
- 168 MHz system clock
- 1 MB Flash, 192 KB RAM

### Ethernet Connections (RMII)
| Pin | Function | Description |
|-----|----------|-------------|
| PA1 | ETH_REF_CLK | 50 MHz reference clock |
| PA2 | ETH_MDIO | PHY communication data line |
| PA7 | ETH_CRS_DV | Carrier Sense/Data Valid |
| PC1 | ETH_MDC | PHY communication clock line |
| PC4 | ETH_RXD0 | Data receive (bit 0) |
| PC5 | ETH_RXD1 | Data receive (bit 1) |
| PB11 | ETH_TX_EN | Data transmit enable |
| PB12 | ETH_TXD0 | Data transmit (bit 0) |
| PB13 | ETH_TXD1 | Data transmit (bit 1) |

### Other Pins
| Pin | Function | Description |
|-----|----------|-------------|
| PA3 | GPIO_Output | PHY Reset |
| PD12-15 | GPIO_Output | LEDs |
| PD5 | USART2_TX | Debug output |
| PD6 | USART2_RX | Debug input |

## 🔧 Installation

### 1. Hardware Setup
- Place STM32F407VGT6 microcontroller on breadboard
- Connect LAN8742 PHY chip (RMII interface)
- Connect Ethernet cable
- Connect USART2 to computer (for debug)

### 2. Software Setup
```bash
# Clone the project
git clone https://github.com/SERENGOKYILDIZ/STM32_LAN8720_WEBSERVER.git
cd STM32_LAN8720_WEBSERVER

# Open with STM32CubeIDE
# Compile and upload the project
```

### 3. Network Configuration
- Connect your computer to 192.168.0.x network
- STM32 IP address: **192.168.0.50**
- Subnet mask: **255.255.255.0**
- Gateway: **192.168.0.1**

## 🖥️ Usage

### 1. Startup
1. Power on the STM32
2. Monitor debug output via USART2
3. Check Ethernet cable connection

### 2. Web Server Access
Open your web browser and navigate to:
```
http://192.168.0.50
```

### 3. Debug Output
Via USART2 (115200 baud) you can see:
```
STM32 Ethernet Config:
  IP      : 192.168.0.50
  Netmask : 255.255.255.0
  Gateway : 192.168.0.1
Ethernet Link: UP
Web server started on port 80
```

### 4. Ping Test
Test network connectivity:
```bash
ping 192.168.0.50
```

## 📁 Project Structure

```
STM32_LAN8720_Webserver/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── stm32f4xx_hal_conf.h
│   │   └── stm32f4xx_it.h
│   └── Src/
│       ├── main.c              # Main program
│       ├── stm32f4xx_hal_msp.c
│       ├── stm32f4xx_it.c
│       └── system_stm32f4xx.c
├── Drivers/
│   ├── BSP/Components/lan8742/ # PHY driver
│   └── STM32F4xx_HAL_Driver/  # HAL library
├── LWIP/
│   ├── App/lwip.c              # LwIP configuration
│   └── Target/ethernetif.c     # Ethernet interface
├── Webserver/
│   └── webserver.c             # HTTP server
├── USART_PRINTF/
│   └── Src/usart_printf.c      # Debug printf
└── STM32_LAN8720_Webserver.ioc # STM32CubeMX project
```

## ⚙️ Configuration

### LwIP Settings
- **NO_SYS:** 1 (No RTOS)
- **LWIP_ETHERNET:** 1 (Ethernet active)
- **LWIP_ARP:** 1 (ARP protocol)
- **LWIP_ICMP:** 1 (Ping support)
- **LWIP_RAW:** 1 (Raw API for ping)
- **CHECKSUM_BY_HARDWARE:** 1 (Hardware checksum)

### System Clock
- **SYSCLK:** 168 MHz
- **HCLK:** 168 MHz
- **APB1:** 42 MHz
- **APB2:** 84 MHz

### Network Settings
- **IP Address:** 192.168.0.50
- **Subnet Mask:** 255.255.255.0
- **Gateway:** 192.168.0.1
- **MAC Address:** 00:80:E1:00:00:00

## 🔍 Testing

### 1. Ping Test
```bash
ping 192.168.0.50
```

### 2. Web Page Test
Navigate to `http://192.168.0.50` in your web browser.

### 3. Debug Output
Monitor system status via USART2.

### 4. ARP Table Check
```bash
# Windows
arp -a

# Linux/Mac
arp -a
```

## 🛠️ Development

### Web Page Customization
Edit the `http_recv` function in `Webserver/webserver.c` to customize the web page:

```c
char webpage[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "Connection: close\r\n"
    "\r\n"
    "<html><body>"
    "<h1>STM32 Web Server</h1>"
    "<p>Link: UP</p>"
    "<p>IP: 192.168.0.50</p>"
    "</body></html>";
```

### Adding New Endpoints
Analyze HTTP requests to create different pages.

### PHY Reset Configuration
Ensure proper PHY reset sequence:
```c
// Reset PHY (PA3)
HAL_GPIO_WritePin(PHY_RST_GPIO_Port, PHY_RST_Pin, GPIO_PIN_RESET);
HAL_Delay(50);
HAL_GPIO_WritePin(PHY_RST_GPIO_Port, PHY_RST_Pin, GPIO_PIN_SET);
```

## 🐛 Troubleshooting

### No Ethernet Connection
1. Check cable connection
2. Check PHY reset pin (PA3)
3. Check debug output for "Ethernet Link: DOWN" message

### Web Page Not Loading
1. Check IP address (192.168.0.50)
2. Run ping test
3. Check firewall settings

### No Debug Output
1. Check USART2 connections
2. Check baud rate (115200)
3. Check terminal program

### Ping Not Working ⚠️ **CRITICAL**

**If ARP table shows the device but ping fails:**

This means STM32 + LAN8720 successfully joined the network ✅
- Physical connection and IP assignment are working correctly
- Only ping response is missing → likely LwIP ICMP or RAW API issue

**Required Checks:**

**A) LwIP Configuration (`LWIP/Target/lwipopts.h`):**
```c
#define LWIP_ICMP   1    // Must be enabled for ping
#define LWIP_RAW    1    // Must be enabled for ping
```

**B) Main Loop (`Core/Src/main.c`):**
```c
while (1) {
    ethernetif_input(&gnetif);   // Process incoming packets
    sys_check_timeouts();        // Handle LwIP tasks
}
```

**C) Debug Steps:**
1. Check if device appears in ARP table: `arp -a`
2. Verify LwIP configuration has ICMP and RAW enabled
3. Ensure main loop contains both `ethernetif_input()` and `sys_check_timeouts()`
4. Recompile and test: `ping 192.168.0.50`

**Expected Result:** `Reply from 192.168.0.50: ...`

## 📚 Dependencies

- **STM32CubeF4 HAL Driver:** v1.28.3
- **LwIP Stack:** v2.1.2
- **LAN8742 PHY Driver:** STM32 BSP Component
- **STM32CubeIDE:** v6.15.0

## 📚 Resources

- [STM32F407VGT6 Datasheet](https://www.st.com/resource/en/datasheet/stm32f407vg.pdf)
- [LAN8742 Datasheet](https://www.microchip.com/en-us/product/LAN8742A)
- [LwIP Documentation](https://www.nongnu.org/lwip/)
- [STM32 HAL Documentation](https://www.st.com/resource/en/user_manual/um1725-description-of-stm32f4-hal-and-ll-drivers-stmicroelectronics.pdf)

## 🔄 Version History

- **v1.0.0** - Initial release with basic Ethernet functionality
- Basic ping test support
- Static IP configuration
- UART debug interface
- **v2.0.0** - Added HTTP web server functionality
- HTTP/1.1 web server on port 80
- Simple HTML page display
- Enhanced debugging capabilities

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 👥 Contributing

1. Fork the project
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📞 Contact

For questions about this project, please create an issue.

---

## 👨‍💻 Author

**Author:** Semi Eren Gökyıldız
- **Email:** [gokyildizsemieren@gmail.com](mailto:gokyildizsemieren@gmail.com)
- **GitHub:** [SERENGOKYILDIZ](https://github.com/SERENGOKYILDIZ)
- **LinkedIn:** [Semi Eren Gökyıldız](https://www.linkedin.com/in/semi-eren-gokyildiz/)

---

**Note:** This project is for educational purposes and security tests should be performed before using in production environments.
