# STM32F407 + LAN8720 Ethernet

This project aims to perform a simple network test using STM32F407VG with LAN8720 Ethernet module. Static IP is assigned through LwIP library and ping tests can be performed.

---

## 📌 Requirements

- **Hardware:**
  - STM32F407VG Discovery or similar board
  - LAN8720 Ethernet PHY module
  - RJ45 Ethernet cable (direct or through switch)
  - USB-UART (for debug)

- **Software:**
  - STM32CubeIDE
  - STM32CubeF4 packages
  - LwIP Middleware (added via CubeMX)
  - `usart_printf` library (for UART debug)

---

## 🔧 Project Setup

1. **CubeMX Settings**
   - **Peripherals**
     - USART2 → 115200 8N1, TX/RX active
     - GPIO → LAN8720 PHY_RST pin (PA3) configured as output
   - **Middleware → LwIP**
     - Enable ICMP (for ping)
     - IP Addressing: Static
       ```
       IP: 192.168.0.50
       Netmask: 255.255.255.0
       Gateway: 192.168.0.1
       ```
     - DHCP: Disabled (for initial testing)
     - MAC Address: Can be configured via CubeMX (e.g., 02:00:00:00:00:01)
   - **CubeMX Code Generator**
     - HAL and FreeRTOS (optional)
     - Generate peripheral initialization functions

2. **GPIO and PHY Reset**
   - LAN8720 reset pin PA3 → LOW at program start → 50ms → HIGH.
   - `HAL_GPIO_WritePin(PHY_RST_GPIO_Port, PHY_RST_Pin, GPIO_PIN_RESET);` then `GPIO_PIN_SET`.

3. **UART Debug**
   - Debug messages can be sent via printf with `usart_printf_init(&huart2);` call.
   - Link status and IP address can be monitored via UART.

4. **Static IP Assignment (main.c)**
   ```c
   IP4_ADDR(&ipaddr, 192,168,0,50);
   IP4_ADDR(&netmask, 255,255,255,0);
   IP4_ADDR(&gw, 192,168,0,1);
   netif_set_addr(&gnetif, &ipaddr, &netmask, &gw);
   ```

5. **Ethernet Link Control**
   ```c
   if (netif_is_link_up(&gnetif)) {
       netif_set_up(&gnetif);
       printf("Ethernet Link: UP\r\n");
   } else {
       netif_set_down(&gnetif);
       printf("Ethernet Link: DOWN\r\n");
   }
   ```

6. **Main Loop**
   - To continuously process LwIP packets:
   ```c
   while (1) {
       ethernetif_input(&gnetif);
       sys_check_timeouts();
   }
   ```
   - This loop ensures ping packets are not missed.

---

## ⚡ Tests

1. **Ethernet Link Status**
   - When RJ45 is connected: `Ethernet Link: UP` appears on UART.
   - When RJ45 is disconnected: `Ethernet Link: DOWN` appears.

2. **Ping Test**
   - Open terminal on PC:
     ```
     ping 192.168.0.50
     ```
   - If LwIP and ICMP are working correctly, you should get a response.

3. **View Network Devices**
   - Windows:
     ```
     arp -a
     ```
   - PC can see STM32's MAC and IP address.

---

## ⚠️ Important Notes

- PHY_RST pin must be connected correctly and reset during startup.
- STM32 and PC must be on the same subnet (192.168.0.x / 255.255.255.0).
- LwIP ICMP and RAW API options must be active.
- Continuous printf debug messages may cause ping packet loss → recommended to print only on link changes or at intervals.
- Ethernet cable and RJ45 ports must be in good condition, cross or straight cable difference is usually handled automatically by PHY.

---

## 📁 Project Structure

```
STM32_LAN8720/
│
├─ Core/
│  ├─ Src/
│  │  └─ main.c
│  └─ Inc/
│     └─ main.h
│
├─ Drivers/
│  ├─ BSP/Components/lan8742/
│  └─ STM32F4xx_HAL_Driver/
│
├─ LWIP/
│  ├─ App/
│  └─ Target/
│
├─ Middlewares/
│  └─ Third_Party/LwIP/
│
└─ USART_PRINTF/
    ├─ Inc/
    └─ Src/
```

---

## 🔧 Hardware Configuration

**Microcontroller:** STM32F407VGT6 (LQFP100 package)
- **System Clock:** 168 MHz (HSE 8MHz → PLL)
- **Ethernet Clock:** 168 MHz
- **UART2:** 115200 baud (for debug)

**Ethernet Connections (RMII Mode):**
- `PA1` → ETH_REF_CLK
- `PA2` → ETH_MDIO  
- `PA7` → ETH_CRS_DV
- `PC1` → ETH_MDC
- `PC4` → ETH_RXD0
- `PC5` → ETH_RXD1
- `PB11` → ETH_TX_EN
- `PB12` → ETH_TXD0
- `PB13` → ETH_TXD1

**GPIO Outputs:**
- `PA3` → PHY Reset pin (for LAN8720 reset)
- `PD12-15` → General purpose outputs

---

## 🌐 Network Configuration

**Static IP Settings:**
- **IP Address:** 192.168.0.50
- **Subnet Mask:** 255.255.255.0
- **Gateway:** 192.168.0.1
- **MAC Address:** 00:80:E1:00:00:00

**LwIP Settings:**
- DHCP: Disabled
- ICMP: Active (for ping)
- RAW API: Active
- Checksum: Calculated by hardware
- RTOS: Not used (NO_SYS = 1)

---

## 🚀 Features

- **Zero-copy Ethernet Driver:** Efficient data transfer using DMA
- **LAN8742 PHY Integration:** Complete PHY driver support
- **Automatic Link Detection:** Real-time link status monitoring
- **UART Debug Support:** Comprehensive debugging via printf
- **ICMP Support:** Ping functionality for network testing
- **Static IP Configuration:** Simple network setup

---

## 📋 Troubleshooting

### Common Issues:

1. **No Link Detected**
   - Check RJ45 cable connection
   - Verify PHY reset pin (PA3) configuration
   - Ensure proper power supply

2. **Ping Not Working** ⚠️ **CRITICAL**
   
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

3. **UART Debug Not Working**
   - Check UART2 configuration (115200 baud)
   - Verify TX/RX pin connections (PD5/PD6)
   - Ensure usart_printf_init() is called

4. **Network Configuration Issues**
   - Verify IP configuration (192.168.0.50)
   - Check subnet mask (255.255.255.0)
   - Ensure PC and STM32 are on same network
   - Check gateway settings (192.168.0.1)

---

## 📚 Dependencies

- **STM32CubeF4 HAL Driver:** v1.28.3
- **LwIP Stack:** v2.1.2
- **LAN8742 PHY Driver:** STM32 BSP Component
- **STM32CubeIDE:** v6.15.0

---

## 🔄 Version History

- **v1.0.0** - Initial release with basic Ethernet functionality
- Basic ping test support
- Static IP configuration
- UART debug interface

---

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

---

## 👨‍💻 Author

**Author:** Semi Eren Gökyıldız
- **Email:** [gokyildizsemieren@gmail.com](mailto:gokyildizsemieren@gmail.com)
- **GitHub:** [SERENGOKYILDIZ](https://github.com/SERENGOKYILDIZ)
- **LinkedIn:** [Semi Eren Gökyıldız](https://www.linkedin.com/in/semi-eren-gokyildiz/)

