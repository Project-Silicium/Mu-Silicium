| Symbol | Meaning      |
|:------:|:------------:|
| ✅     | Working     |
| ⚠️     | Problematic |
| ❌     | Not Working |
| ❔     | Unknown     |

## Supported Devices

<details>
<summary><b><strong>Exynos Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Exynos 2400/2400e Devices</strong></b></summary>

## Samsung Galaxy S24

<table>
<tr><td>

> [!CAUTION]
> `BIT-9` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S24.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** e1s

**Contributors:** [Robotix](https://github.com/Robotix22/), [halal-beef](https://github.com/halal-beef/)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ❌    |
| Side Buttons       | Only Volume Up | ⚠️    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ❌    |
| USB Power Delivery |                | ❌    |
| SD Card            |                | ❌    |
| Windows Boot       |                | ❌    |
| Linux Boot         |                | ❌    |

</details>

<details>
<summary><b><strong>Exynos 9830 Devices</strong></b></summary>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

## Samsung Galaxy Note 20 5G

<table>
<tr><td>

> [!CAUTION]
> `BIT-17` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Note20-5G.png" width="250" alt="Preview">

**State:** Inactive <br>
**Codename:** c1s

**Contributors:** [halal-beef](https://github.com/halal-beef/), [BotchedRPR](https://github.com/BotchedRPR/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ❌    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ❌    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

## Samsung Galaxy S20 5G

<table>
<tr><td>

> [!CAUTION]
> `BIT-23` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S20-5G.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** x1s

**Contributors:** [halal-beef](https://github.com/halal-beef/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ✅    |
| Windows Boot       | WinPE Only  | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!CAUTION]
> To boot windows on this device, the Platform Hypervisor Extensions partition needs to be erased via `dd if=/dev/zero of=/dev/block/by-name/uh` <br>
> This will stop android from booting until the partition is restored from the BL tar file. <br>
> Erasing this partition is needed since UH traps EL1 MMU Registers, stopping windows from booting.

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ❌    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ❌    |
| USB Power Delivery   |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  | Only one Core | ⚠️    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

## Samsung Galaxy S20 FE

<table>
<tr><td>

> [!CAUTION]
> `BIT-23` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S20-FE.png" width="432" alt="Preview">

**State:** Inactive <br>
**Codename:** r8s

**Contributors:** [halal-beef](https://github.com/halal-beef/), [Sota4Ever](https://github.com/Sota4Ever/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ❌    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ❌    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

<details>
<summary><b><strong>Exynos 9820 Devices</strong></b></summary>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

## Samsung Galaxy S10

<table>
<tr><td>

> [!CAUTION]
> `BIT-16` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S10.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** beyond1lte

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ❌    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ❌    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

<details>
<summary><b><strong>Exynos 9810 Devices</strong></b></summary>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

## Samsung Galaxy S9

<table>
<tr><td>

> [!CAUTION]
> `BIT-17` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S9.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** starlte

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ❌    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE boots.

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ❌    |
| Side Buttons         |              | ❌    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Compass Sensor       |              | ❌    | 
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| NFC Sensor           |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ❌    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ❌    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  | Only 4 Cores | ⚠️    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    | 
| Vibration            |              | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Exynos 8895 Devices</strong></b></summary>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

## Samsung Galaxy S8

<table>
<tr><td>

> [!CAUTION]
> `BIT-5` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S8.png" width="630" alt="Preview">

**State:** Inactive <br>
**Codename:** dreamlte

**Contributors:** [kdetechy-mp4](https://github.com/kdetechy-mp4/), [Robotix](https://github.com/Robotix22/), [halal-beef](https://github.com/halal-beef/),

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ❌    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ❌    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

<details>
<summary><b><strong>Exynos 7885 Devices</strong></b></summary>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

## Samsung Galaxy Tab A 10.1 (2019, 4G)

<table>
<tr><td>

> [!CAUTION]
> `BIT-8` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-A-10-1-2019.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** gta3xllte

**Contributors:** [halal-beef](https://github.com/halal-beef/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

<table>
<tr><th>Windows</th>
</tr>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ✅    |
| Side Buttons         |              | ✅    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Compass Sensor       |              | ❌    | 
| Gyroscope Sensor     |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ❌    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ❌    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  |              | ✅    |
| Touchscreen          |              | ✅    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    | 

</td></tr>
</table>

## Samsung Galaxy A10

<table>
<tr><td>

> [!CAUTION]
> `BIT-9` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-A10.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** a10

**Contributors:** [snaccy](https://github.com/sonic011gamer/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

<table>
<tr><th>Windows</th>
</tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE boots.

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ❌    |
| Side Buttons         |              | ❌    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Compass Sensor       |              | ❌    | 
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| NFC Sensor           |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ❌    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ❌    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  | Only 1 Core  | ⚠️    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    | 
| Vibration            |              | ❌    |

</td></tr>
</table>

## Samsung Galaxy A30

<table>
<tr><td>

> [!CAUTION]
> `BIT-9` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-A30.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** a30

**Contributors:** [vizPilot](https://github.com/vizPilot/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

<table>
<tr><th>Windows</th>
</tr>
<tr><td>

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ✅    |
| Side Buttons         |              | ✅    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Compass Sensor       |              | ❌    | 
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| NFC Sensor           |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ❌    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ❌    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  | 			  | ✅    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    | 
| Vibration            |              | ❌    |

</td></tr>
</table>

## Samsung Galaxy A7 (2018)

<table>
<tr><td>

> [!CAUTION]
> `BIT-5` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-A7.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** a7

**Contributors:** [Icesito](https://github.com/Icesito68/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ❌    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ❌    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

<details>
<summary><b><strong>Exynos 7870 Devices</strong></b></summary>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

## Samsung Galaxy Tab A 10.1 (2016)

<table>
<tr><td>

> [!CAUTION]
> `BIT-7` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Tab-A-10.1.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** gtaxllte

**Contributors:** [Glitchythedev](https://github.com/Glitchythedev/), [AistopGit](https://github.com/AistopGit)

### UEFI Status

| Feature            | Description           | State |
|:-------------------|:----------------------|:-----:|
| Display            |                       | ✅    |
| Internal Storage   |                       | ✅    |
| Side Buttons       |                       | ✅    |
| USB Host Mode      |                       | ❌    |
| USB Device Mode    |                       | ❌    |
| USB Power Delivery |                       | ❌    |
| SD Card            |                       | ❌    |
| Windows Boot       |                       | ✅    |
| Linux Boot         |                       | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/AistopGit/windows_oem_samsung_gtaxllte).

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    |
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB                  |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  | One Core only | ⚠️    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Flashlight           |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    |
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

</details>

---

<details>
<summary><b><strong>MediaTek Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>MediaTek G99 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi POCO M5

<img align="right" src="Resources/Pictures/Xiaomi-POCO-M5.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** stone

**Contributors:** [Nikroks](https://github.com/N1kroks/)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ❌    |
| Side Buttons       |                | ✅    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ❌    |
| USB Power Delivery |                | ❌    |
| SD Card            |                | ❌    |
| Windows Boot       |                | ❌    |
| Linux Boot         |                | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>MediaTek P65/G80 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi 9

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-9.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** lancelot

**Contributors:** [Nikroks](https://github.com/N1kroks/)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ✅    |
| Side Buttons       |                | ✅    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ❌    |
| USB Power Delivery |                | ❌    |
| SD Card            |                | ✅    |
| Windows Boot       |                | ✅    |
| Linux Boot         |                | ❌    |


### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE boots.

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ❌    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    |
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB                  |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  | One Core only | ⚠️    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Flashlight           |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    |
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

</details>

<details>
<summary><b><strong>MediaTek MT6735/MT8735 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Lenovo Devices</strong></b></summary>

## Lenovo TAB 2 A8-50LC

<img align="right" src="Resources/Pictures/Lenovo-TAB-2-A8-50LC.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** a850lc

**Contributors:** [NORTCHOT](https://github.com/NORTCHOT/)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ❌    |
| Side Buttons       |                | ✅    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ❌    |
| USB Power Delivery |                | ❌    |
| SD Card            |                | ❌    |
| Windows Boot       | No ACPI Tables | ❌    |
| Linux Boot         |                | ❔    |

</details>

</details>

<details>
<summary><b><strong>MediaTek Dimensity 7200 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>NOTHING Devices</strong></b></summary>

## NOTHING Phone (2a)

<img align="right" src="Resources/Pictures/NOTHING-Phone-2a.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** pacman

**Contributors:** [halal-beef](https://github.com/halal-beef/)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ❌    |
| Side Buttons       |                | ✅    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ❌    |
| USB Power Delivery |                | ❌    |
| SD Card            |                | ❌    |
| Windows Boot       |                | ❌    |
| Linux Boot         |                | ❌    |

</details>

</details>

</details>

---

<details>
<summary><b><strong>Snapdragon Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Snapdragon 8 Elite Gen 5 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 15

<img align="right" src="Resources/Pictures/OnePlus-15.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** infiniti

**Contributors:** [Robotix](https://github.com/Robotix22/), [FantomTchi7](https://github.com/FantomTchi7)

### UEFI Status

| Feature            | Description  | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ✅    |

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/FantomTchi7/kaanapali-mainline-linux).

> [!NOTE]
> The PostmarketOS Site for this Device can be Found [here](https://wiki.postmarketos.org/wiki/OnePlus_15_(oneplus-infiniti)).

| Feature              | Description      | State |
|:---------------------|:-----------------|:-----:|
| Internal Storage     |                  | ✅    |
| Side Buttons         |                  | ❔    |
| Proximity Sensor     |                  | ❌    |
| Light Sensor         |                  | ❌    |
| Accelerometer Sensor |                  | ❌    |
| Compass Sensor       |                  | ❌    | 
| Gyroscope Sensor     |                  | ❌    |
| Fingerprint Sensor   |                  | ❌    |
| NFC Sensor           |                  | ❌    |
| Temperature Sensor   |                  | ❌    |
| Battery              |                  | ❔    |
| USB Host Mode        |                  | ❌    |
| USB Device Mode      |                  | ✅    |
| USB Power Delivery   |                  | ❌    |
| Charging             |                  | ❔    |
| WLAN                 |                  | ❌    |
| CPU                  |                  | ✅    |
| Touchscreen          |                  | ❌    |
| Bluetooth            |                  | ❌    |
| GPS                  |                  | ❌    |
| Speakers             |                  | ❌    |
| Microphone           |                  | ❌    |
| GPU                  |                  | ❌    |
| Camera               |                  | ❌    |
| Flashlight           |                  | ❌    |
| Mobile Data          |                  | ❌    |
| Display              | Only framebuffer | ⚠️    | 
| Vibration            |                  | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>ZTE Devices</strong></b></summary>

## ZTE Nubia Z80 Ultra

<img align="right" src="Resources/Pictures/ZTE-Nubia-Z80-Ultra.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** qwbarley

**Contributors:** [idusergod](https://github.com/idusergod/)

### UEFI Status

| Feature            | Description                                                  | State |
|:-------------------|:-------------------------------------------------------------|:-----:|
| Display            |                                                              | ✅    |
| Internal Storage   |                                                              | ✅    |
| Side Buttons       |                                                              | ✅    |
| USB Host Mode      | Requires a USB drive connected before entering the boot menu | ✅    |
| USB Device Mode    | USB roles cannot be switched at runtime                      | ✅    |
| USB Power Delivery |                                                              | ❌    |
| Mass Storage       |                                                              | ✅    |
| Windows Boot       |                                                              | ❌    |
| Linux Boot         |                                                              | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8 Gen 5 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 15R

<img align="right" src="Resources/Pictures/OnePlus-15R.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** macan

**Contributors:** [Robotix](https://github.com/Robotix22/), [Nikka](https://github.com/NikkaGames)

### UEFI Status

| Feature            | Description  | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8 Elite Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 13

<img align="right" src="Resources/Pictures/OnePlus-13.png" width="550" alt="Preview">

**State:** Inactive <br>
**Codename:** dodge

**Contributors:** [Robotix](https://github.com/Robotix22/), [N1kroks](https://github.com/N1kroks/), [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ✅    |

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/index986/sm8750-mainline).

> [!NOTE]
> The PostmarketOS Site for this Device can be Found [here](https://wiki.postmarketos.org/wiki/OnePlus_13_(oneplus-dodge)).

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ✅    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ✅    |
| USB Power Delivery   |               | ❌    |
| Charging             | No indication | ⚠️    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ✅    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Flashlight           |               | ✅    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

## OnePlus 13s

<table>
<tr><td>

> [!CAUTION]
> ARB Version 1 is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/OnePlus-13s.png" width="550" alt="Preview">

**State:** Active <br>
**Codename:** pagani

**Contributors:** [renhiyama](https://github.com/renhiyama/), [Robotix](https://github.com/Robotix22/), [N1kroks](https://github.com/N1kroks/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ❌    |

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!NOTE]
> Work in Progress can be found [here](https://github.com/renhiyama/pagani-kernel).

</td></tr>
</table>
</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi K90

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-K90.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** annibale

**Contributors:** [wljf817](https://github.com/wljf817/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8s Gen 4 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Poco F7

<img align="right" src="Resources/Pictures/Xiaomi-Poco-F7.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** onyx

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description              | State |
|:-------------------|:-------------------------|:-----:|
| Display            |                          | ✅    |
| Internal Storage   |                          | ✅    |
| Side Buttons       |                          | ✅    |
| USB Host Mode      |                          | ❌    |
| USB Device Mode    |                          | ✅    |
| USB Power Delivery |                          | ❌    |
| Mass Storage       |                          | ✅    |
| Windows Boot       |                          | ❌    |
| Linux Boot         |                          | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8 Gen 3 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 13R / Ace 5

<img align="right" src="Resources/Pictures/OnePlus-13R.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** giulia <br>
**Models:** 2

**Contributors:** [Robotix](https://github.com/Robotix22/), [olegos2](https://github.com/olegos2/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8s Gen 3 / 7+ Gen 3 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Realme Devices</strong></b></summary>

## Realme GT Neo6

<img align="right" src="Resources/Pictures/Realme-GT-Neo6.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** bale_b

**Contributors:** [Robotix](https://github.com/Robotix22/), [Shandorman](https://github.com/jiganomegsdfdf/), [InternalHellhound](https://github.com/InternalHellhound), [index986](https://github.com/index986/), [Daniel224455](https://github.com/Daniel224455/), [Aistop](https://github.com/AistopGit/)

### UEFI Status

| Feature            | Description              | State |
|:-------------------|:-------------------------|:-----:|
| Display            |                          | ✅    |
| Internal Storage   |                          | ✅    |
| Side Buttons       |                          | ✅    |
| USB Host Mode      |                          | ❌    |
| USB Device Mode    |                          | ✅    |
| USB Power Delivery |                          | ❌    |
| Mass Storage       |                          | ✅    |
| Windows Boot       |                          | ✅    |
| Linux Boot         |                          | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE boots.

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ❌    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ❌    |
| USB Power Delivery   |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Pad 7 Pro

<img align="right" src="Resources/Pictures/Xiaomi-Pad-7-Pro.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** muyu

**Contributors:** [Sinetek (mail)](mailto:philmb3487@proton.me), [Sinetek (gitlab)](https://gitlab.com/philmb3487/)

### UEFI Status

| Feature            | Description  | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ❌    |

## Xiaomi Poco F6

<img align="right" src="Resources/Pictures/Xiaomi-Poco-F6.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** peridot

**Contributors:** [Robotix](https://github.com/Robotix22/), [PugzAreCute](https://github.com/PugzAreCute), [InternalHellhound](https://github.com/InternalHellhound), [iNUCi](https://github.com/iNUCi), [Daniel224455](https://github.com/Daniel224455/), [Aistop](https://github.com/AistopGit/)

### UEFI Status

| Feature            | Description  | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ✅    |
| Linux Boot         |              | ❌    |

### OS Status

<table>
<tr><th>Windows</th>
</tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE boots.

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ❌    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ❌    |
| USB Power Delivery   |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8 Gen 2 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy Flip5

<table>
<tr><td>

> [!CAUTION]
> `BIT-5` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Flip5.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** b5q

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                 | State |
|:-------------------|:----------------------------|:-----:|
| Display            |                             | ✅    |
| Cover Display      | No Driver to Handle it      | ⚠️    |
| Internal Storage   |                             | ✅    |
| Side Buttons       |                             | ✅    |
| USB Host Mode      |                             | ❌    |
| USB Device Mode    |                             | ✅    |
| USB Power Delivery |                             | ❌    |
| Mass Storage       |                             | ✅    |
| Windows Boot       |                             | ❌    |
| Linux Boot         |                             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description                                                                                                       | State |
|:---------------------|:------------------------------------------------------------------------------------------------------------------|:-----:|
| Internal Storage     | Needs [Special Setup](https://github.com/Project-Silicium/Guides/blob/main/Vendors/Samsung/Modding-UFS/README.md) | ✅    |
| Side Buttons         |                                                                                                                   | ❌    |
| Proximity Sensor     |                                                                                                                   | ❌    |
| Light Sensor         |                                                                                                                   | ❌    |
| Accelerometer Sensor |                                                                                                                   | ❌    |
| Compass Sensor       |                                                                                                                   | ❌    |
| Gyroscope Sensor     |                                                                                                                   | ❌    |
| Fingerprint Sensor   |                                                                                                                   | ❌    |
| Barometer Sensor     |                                                                                                                   | ❌    |
| Geomagnetic Sensor   |                                                                                                                   | ❌    |
| Hall Sensor          |                                                                                                                   | ❌    |
| Temperature Sensor   |                                                                                                                   | ❌    |
| Battery              |                                                                                                                   | ❌    |
| USB Host Mode        |                                                                                                                   | ❌    |
| USB Device Mode      |                                                                                                                   | ❌    |
| USB Power Delivery   |                                                                                                                   | ❌    |
| Charging             |                                                                                                                   | ❌    |
| WLAN                 |                                                                                                                   | ❌    |
| CPU                  |                                                                                                                   | ✅    |
| Touchscreen          |                                                                                                                   | ❌    |
| Bluetooth            |                                                                                                                   | ❌    |
| GPS                  |                                                                                                                   | ❌    |
| Speakers             |                                                                                                                   | ❌    |
| Microphone           |                                                                                                                   | ❌    |
| GPU                  |                                                                                                                   | ❌    |
| Camera               |                                                                                                                   | ❌    |
| Mobile Data          |                                                                                                                   | ❌    |
| Display              |                                                                                                                   | ✅    |
| Vibration            |                                                                                                                   | ❌    |

</td></tr>
</table>

## Samsung Galaxy S23+

<table>
<tr><td>

> [!CAUTION]
> `BIT-8` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S23+.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** dm2q

**Contributors:** [Violet](https://github.com/ghatt-o/), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                 | State |
|:-------------------|:----------------------------|:-----:|
| Display            |                             | ✅    |
| Internal Storage   |                             | ✅    |
| Side Buttons       | No power button             | ⚠️    |
| USB Host Mode      |                             | ❌    |
| USB Device Mode    |                             | ❔    |
| USB Power Delivery |                             | ❌    |
| Mass Storage       |                             | ❔    |
| Windows Boot       |                             | ❌    |
| Linux Boot         |                             | ✅    |

### OS Status

<table>
<tr><th>Linux</th></tr>
<tr><td>

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ✅    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ❔    |
| USB Device Mode      |               | ✅    |
| USB Power Delivery   |               | ❔    |
| Charging             | Slow Charging | ✅    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ✅    |
| Camera               |               | ❌    |
| Flashlight           |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

## Samsung Galaxy Tab S9 (Wi-Fi)

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Tab-S9-Wi-Fi.png" width="330" alt="Preview">

**State:** Active <br>
**Codename:** gts9wifi

**Contributors:** [nacht-de](https://github.com/nacht-de)

### UEFI Status

| Feature            | Description                                          | State |
|:-------------------|:-----------------------------------------------------|:-----:|
| Display            |                                                      | ✅    |
| Internal Storage   |                                                      | ✅    |
| Side Buttons       |                                                      | ✅    |
| USB Host Mode      |                                                      | ❌    |
| USB Device Mode    |                                                      | ✅    |
| USB Power Delivery |                                                      | ❌    |
| Mass Storage       |                                                      | ✅    |
| SD Card            |                                                      | ✅    |
| Windows Boot       |                                                      | ❌    |
| Linux Boot         |                                                      | ✅    |

### OS Status

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/nacht-de/linux-gts9wifi).

| Feature              | Description           | State |
|:---------------------|:----------------------|:-----:|
| Internal Storage     |                       | ✅    |
| SD Card              |                       | ✅    |
| Side Buttons         |                       | ✅    |
| Light Sensor         |                       | ❌    |
| Accelerometer Sensor |                       | ❌    |
| Compass Sensor       |                       | ❌    |
| Gyroscope Sensor     |                       | ❌    |
| Hall Sensor          |                       | ✅    |
| Fingerprint Sensor   |                       | ❌    |
| Temperature Sensor   |                       | ✅    |
| Battery              |                       | ✅    |
| USB Host Mode        |                       | ❌    |
| USB Device Mode      |                       | ✅    |
| USB Power Delivery   |                       | ❌    |
| Charging             | Up to 15 W            | ⚠️    |
| WLAN                 |                       | ✅    |
| CPU                  |                       | ✅    |
| Touchscreen          |                       | ✅    |
| S Pen                | No Tilt               | ⚠️    |
| Bluetooth            |                       | ✅    |
| GPS                  |                       | ❌    |
| Speakers             | No Speaker Protection | ⚠️    |
| Microphone           |                       | ✅    |
| GPU                  |                       | ✅    |
| Camera               | No Autofocus          | ⚠️    |
| Flashlight           |                       | ✅    |
| Display              |                       | ✅    |
| Vibration            |                       | ✅    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 12R / Ace 3

<img align="right" src="Resources/Pictures/OnePlus-12R.png" width="350" alt="Preview">

**State:** Inactive <br>
**Codename:** aston <br>
**Models:** 2

**Contributors:** [Robotix](https://github.com/Robotix22/), [Shandorman](https://github.com/jiganomegsdfdf/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Gyroscope Sensor     |               | ❌    |
| Magnetometer Sensor  |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   | Only Battery  | ⚠️    |
| Battery              |               | ✅    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ❔    |
| USB Power Delivery   |               | ❌    |
| Charging             | No Indication | ⚠️    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td>
<td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/jiganomegsdfdf/aston-mainline).

> [!TIP]
> Recommended Guide: [Ubuntu](https://github.com/jiganomegsdfdf/ubuntu-oneplus-aston).

| Feature              | Description             | State |
|:---------------------|:------------------------|:-----:|
| Internal Storage     |                         | ✅    |
| Side Buttons         |                         | ✅    |
| Proximity Sensor     |                         | ❌    |
| Light Sensor         |                         | ✅    |
| Accelerometer Sensor |                         | ❌    |
| Gyroscope Sensor     |                         | ❌    |
| Magnetometer Sensor  | Userspace Issues        | ⚠️    |
| Fingerprint Sensor   |                         | ❌    |
| NFC Sensor           | Untested                | ❔    |
| Temperature Sensor   |                         | ✅    |
| Battery              |                         | ✅    |
| USB Host Mode        |                         | ❌    |
| USB Device Mode      |                         | ✅    |
| USB Power Delivery   |                         | ❌    |
| Charging             | 100W = 1.1W             | ⚠️    |
| WLAN                 |                         | ✅    |
| CPU                  |                         | ✅    |
| Touchscreen          |                         | ✅    |
| Bluetooth            |                         | ✅    |
| GPS                  |                         | ❌    |
| Speakers             |                         | ✅    |
| Microphone           |                         | ✅    |
| GPU                  |                         | ✅    |
| Camera               | Only Front, Macroand UW | ✅    |
| Mobile Data          |                         | ❌    |
| Display              |                         | ✅    | 
| Vibration            |                         | ❌    |

</td></tr>
</table>

## OnePlus 11 5G

<img align="right" src="Resources/Pictures/OnePlus-11.png" width="350" alt="Preview">

**State:** Inactive <br>
**Codename:** salami <br>

**Contributors:** [Degdag](https://github.com/degdag/), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</td></tr>
</table>

</details>

<details>

<summary><b><strong>Qualcomm Devices</strong></b></summary>

## Qualcomm Technologies, Inc. QRD8550

**State:** Active <br>
**Codename:** qrd8550 <br>

**Contributors:** [arminask](https://github.com/arminask/), [map220v](https://github.com/map220v/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th>
<tr><td>

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ✅    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Gyroscope Sensor     |               | ❌    |
| Magnetometer Sensor  |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ✅    |
| Battery              |               | ✅    |
| USB Host Mode        |               | ❔    |
| USB Device Mode      |               | ❔    |
| USB Power Delivery   |               | ❔    |
| Charging             |               | ✅    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ✅    |
| Bluetooth            |               | ✅    |
| GPS                  |               | ✅    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi 13 Pro

<img align="right" src="Resources/Pictures/Xiaomi-13-Pro.png" width="350" alt="Preview">

**State:** Active <br>
**Codename:** nuwa

**Contributors:** [Alfa](https://github.com/alfaonyt/), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ✅    |

### OS Status

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/alfaonyt/nuwa-mainline).

| Feature              | Description             | State |
|:---------------------|:------------------------|:-----:|
| Internal Storage     | No UFS Deep Sleep       | ✅    |
| Side Buttons         |                         | ✅    |
| Proximity Sensor     |                         | ❌    |
| Light Sensor         |                         | ❌    |
| Accelerometer Sensor |                         | ✅    |
| Gyroscope Sensor     |                         | ✅    |
| Magnetometer Sensor  |                         | ❌    |
| Fingerprint Sensor   |                         | ❌    |
| NFC Sensor           | Expected to work; untested | ❔ |
| Temperature Sensor   |                         | ❌    |
| Battery              |                         | ✅    |
| USB Host Mode        |                         | ✅    |
| USB Device Mode      |                         | ✅    |
| USB Power Delivery   |                         | ✅    |
| Charging             |                         | ✅    |
| WLAN                 |                         | ✅    |
| CPU                  |                         | ✅    |
| Touchscreen          |                         | ✅    |
| Bluetooth            |                         | ✅    |
| GPS                  |                         | ❌    |
| Speakers             |                         | ✅    |
| Microphone           |                         | ❌    |
| GPU                  |                         | ✅    |
| Camera               | Ultrawide reported working but reversed; untested | ⚠️ |
| Mobile Data          | SIM and networks detected; not fully tested | ⚠️ |
| Display              |                         | ✅    | 
| Vibration            |                         | ✅    |
| IR Blaster           |                         | ✅    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>ZTE Devices</strong></b></summary>

## ZTE Nubia RedMagic 8 Pro

<img align="right" src="Resources/Pictures/RedMagic-8-Pro.png" width="350" alt="Preview">

**State:** Inactive <br>
**Codename:** nx729j

**Contributors:** [Robotix](https://github.com/Robotix22/), [Nikka](https://github.com/NikkaGames/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Gyroscope Sensor     |               | ❌    |
| Magnetometer Sensor  |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ❔    |
| USB Power Delivery   |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td>
</tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8+ Gen 1 / 7+ Gen 2 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Nothing Devices</strong></b></summary>

## Nothing Phone (2)

<img align="right" src="Resources/Pictures/Nothing-Phone-2.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** pong

**Contributors:** [Robotix](https://github.com/Robotix22/), [N1kroks](https://github.com/N1kroks/), [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ✅    |
| USB Device Mode      |               | ❌    |
| USB Power Delivery   |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

<td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/sm8450-mainline/linux/tree/tyalie).

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ✅    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ✅    |
| Temperature Sensor   |               | ✅    |
| Battery              |               | ✅    |
| USB Host Mode        |               | ✅    |
| USB Device Mode      |               | ✅    |
| USB Power Delivery   |               | ✅    |
| Charging             |               | ✅    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ✅    |
| Flashlight           |               | ✅    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ✅    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Realme Devices</strong></b></summary>

## Realme GT Neo5 150W/240W/GT3

<img align="right" src="Resources/Pictures/Realme-GT-Neo5.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** senna_bc <br>
**Models:** 3

**Contributors:** [artempeshkov](https://github.com/artempeshkov/), [Rostislav Lastochkin](https://github.com/remtrik), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ❌    |

## Realme GT Neo5 SE

<img align="right" src="Resources/Pictures/Realme-GT-Neo5-SE.png" width="400" alt="Preview">

**State:** Active <br>
**Codename:** senna_a <br>

**Contributors:** [v1-727](https://github.com/v1-727/), [Rostislav Lastochkin](https://github.com/remtrik), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ❌    |
| Mass Storage       |              | ✅    |
| Windows Boot       |              | ❌    |
| Linux Boot         |              | ❌    |

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy Z Flip 4

<table>
<tr><td>

> [!CAUTION]
> `BIT-10` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Z-Flip-4.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** b4q

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                                          | State |
|:-------------------|:-----------------------------------------------------|:-----:|
| Main Display       |                                                      | ✅    |
| Cover Display      |                                                      | ❌    |
| Internal Storage   |                                                      | ✅    |
| Side Buttons       |                                                      | ✅    |
| USB Host Mode      |                                                      | ❌    |
| USB Device Mode    | Requires a Reconnect if it was Connected during Boot | ✅    |
| USB Power Delivery |                                                      | ❌    |
| Mass Storage       |                                                      | ✅    |
| Windows Boot       |                                                      | ✅    |
| Linux Boot         |                                                      | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description                                                                                                       | State |
|:---------------------|:------------------------------------------------------------------------------------------------------------------|:-----:|
| Internal Storage     | Needs [Special Setup](https://github.com/Project-Silicium/Guides/blob/main/Vendors/Samsung/Modding-UFS/README.md) | ✅    |
| Side Buttons         |                                                                                                                   | ❌    |
| Proximity Sensor     |                                                                                                                   | ❌    |
| Light Sensor         |                                                                                                                   | ❌    |
| Accelerometer Sensor |                                                                                                                   | ❌    |
| Compass Sensor       |                                                                                                                   | ❌    |
| Gyroscope Sensor     |                                                                                                                   | ❌    |
| Fingerprint Sensor   |                                                                                                                   | ❌    |
| Barometer Sensor     |                                                                                                                   | ❌    |
| Geomagnetic Sensor   |                                                                                                                   | ❌    |
| Hall Sensor          |                                                                                                                   | ❌    |
| Temperature Sensor   |                                                                                                                   | ❌    |
| Battery              |                                                                                                                   | ❌    |
| USB Host Mode        |                                                                                                                   | ❌    |
| USB Device Mode      |                                                                                                                   | ❌    |
| USB Power Delivery   |                                                                                                                   | ❌    |
| Charging             |                                                                                                                   | ❌    |
| WLAN                 |                                                                                                                   | ❌    |
| CPU                  |                                                                                                                   | ✅    |
| Touchscreen          |                                                                                                                   | ❌    |
| Bluetooth            |                                                                                                                   | ❌    |
| GPS                  |                                                                                                                   | ❌    |
| Speakers             |                                                                                                                   | ❌    |
| Microphone           |                                                                                                                   | ❌    |
| GPU                  |                                                                                                                   | ❌    |
| Camera               |                                                                                                                   | ❌    |
| Mobile Data          |                                                                                                                   | ❌    |
| Display              |                                                                                                                   | ✅    |
| Vibration            |                                                                                                                   | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Poco F5

<img align="right" src="Resources/Pictures/Xiaomi-Poco-F5.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** marble

**Contributors:** [Yuzuru10](https://github.com/Yuzuru10/), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 7s Gen 2/6 Gen 1 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi Note 13 Pro 5G

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-13-Pro-5G.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** garnet

**Contributors:** [iNUCi](https://github.com/iNUCi)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❔    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 8 Gen 1 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy S22 5G

<table>
<tr><td>

> [!CAUTION]
> `BIT-12` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S22-5G.jpg" width="400" alt="Preview">

**State:** Active <br>
**Codename:** r0q

**Contributors:** [Violet](https://github.com/ghatt-o/), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                                          | State |
|:-------------------|:-----------------------------------------------------|:-----:|
| Display            |                                                      | ✅    |
| Internal Storage   |                                                      | ✅    |
| Side Buttons       | No power button                                      | ⚠️    |
| USB Host Mode      |                                                      | ❌    |
| USB Device Mode    | Requires a Reconnect if it was Connected during Boot | ✅    |
| USB Power Delivery |                                                      | ❌    |
| Mass Storage       |                                                      | ✅    |
| Windows Boot       |                                                      | ✅    |
| Linux Boot         |                                                      | ✅    |

### OS Status

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git/).

> [!NOTE]
> The PostmarketOS Site for this Device can be Found [here](https://wiki.postmarketos.org/wiki/Samsung_Galaxy_S22_5G_(samsung-r0q)).

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ✅    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ✅    |
| USB Host Mode        |               | ❔    |
| USB Device Mode      |               | ✅    |
| USB Power Delivery   |               | ❔    |
| Charging             | Slow Charging | ✅    |
| WLAN                 |               | ✅    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ✅    |
| Bluetooth            |               | ✅    |
| GPS                  |               | ❌    |
| Speakers             |               | ✅    |
| Microphone           |               | ❌    |
| GPU                  |               | ✅    |
| Camera               |               | ❌    |
| Flashlight           |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/Robotix22/windows_silicon_qcom_waipio/).

| Feature              | Description                                                                                                       | State |
|:---------------------|:------------------------------------------------------------------------------------------------------------------|:-----:|
| Internal Storage     | Needs [Special Setup](https://github.com/Project-Silicium/Guides/blob/main/Vendors/Samsung/Modding-UFS/README.md) | ✅    |
| Side Buttons         |                                                                                                                   | ✅    |
| Proximity Sensor     |                                                                                                                   | ❌    |
| Light Sensor         |                                                                                                                   | ❌    |
| Accelerometer Sensor |                                                                                                                   | ❌    |
| Compass Sensor       |                                                                                                                   | ❌    |
| Gyroscope Sensor     |                                                                                                                   | ❌    |
| Fingerprint Sensor   |                                                                                                                   | ❌    |
| NFC Sensor           |                                                                                                                   | ❌    |
| Temperature Sensor   |                                                                                                                   | ❌    |
| Battery              |                                                                                                                   | ❌    |
| USB Host Mode        |                                                                                                                   | ❌    |
| USB Device Mode      |                                                                                                                   | ❌    |
| USB Power Delivery   |                                                                                                                   | ❌    |
| Charging             |                                                                                                                   | ❌    |
| WLAN                 |                                                                                                                   | ❌    |
| CPU                  |                                                                                                                   | ✅    |
| Touchscreen          |                                                                                                                   | ❌    |
| Bluetooth            |                                                                                                                   | ❌    |
| GPS                  |                                                                                                                   | ❌    |
| Speakers             |                                                                                                                   | ❌    |
| Microphone           |                                                                                                                   | ❌    |
| GPU                  |                                                                                                                   | ❌    |
| Camera               |                                                                                                                   | ❌    |
| Mobile Data          |                                                                                                                   | ❌    |
| Display              |                                                                                                                   | ✅    |
| Vibration            |                                                                                                                   | ❌    |

</td></tr>
</table>

## Samsung Galaxy Tab S8+ 5G

<table>
<tr><td>

> [!CAUTION]
> `BIT-9` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Tab-S8+-5G.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** gts8p

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                                          | State |
|:-------------------|:-----------------------------------------------------|:-----:|
| Display            |                                                      | ✅    |
| Internal Storage   |                                                      | ✅    |
| Side Buttons       |                                                      | ✅    |
| USB Host Mode      |                                                      | ❌    |
| USB Device Mode    | Requires a Reconnect if it was Connected during Boot | ✅    |
| USB Power Delivery |                                                      | ❌    |
| Mass Storage       |                                                      | ✅    |
| SD Card            |                                                      | ✅    |
| Windows Boot       |                                                      | ✅    |
| Linux Boot         |                                                      | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/Robotix22/windows_silicon_qcom_waipio/).

| Feature              | Description                                                                                                       | State |
|:---------------------|:------------------------------------------------------------------------------------------------------------------|:-----:|
| Internal Storage     | Needs [Special Setup](https://github.com/Project-Silicium/Guides/blob/main/Vendors/Samsung/Modding-UFS/README.md) | ✅    |
| SD Card              |                                                                                                                   | ❌    |
| Side Buttons         |                                                                                                                   | ✅    |
| Proximity Sensor     |                                                                                                                   | ❌    |
| Light Sensor         |                                                                                                                   | ❌    |
| Accelerometer Sensor |                                                                                                                   | ❌    |
| Compass Sensor       |                                                                                                                   | ❌    |
| Gyroscope Sensor     |                                                                                                                   | ❌    |
| Fingerprint Sensor   |                                                                                                                   | ❌    |
| Hall Sensor          |                                                                                                                   | ❌    |
| Temperature Sensor   |                                                                                                                   | ❌    |
| Battery              |                                                                                                                   | ❌    |
| USB Host Mode        |                                                                                                                   | ❌    |
| USB Device Mode      |                                                                                                                   | ❌    |
| USB Power Delivery   |                                                                                                                   | ❌    |
| Charging             |                                                                                                                   | ❌    |
| WLAN                 |                                                                                                                   | ❌    |
| CPU                  |                                                                                                                   | ✅    |
| Touchscreen          |                                                                                                                   | ❌    |
| Bluetooth            |                                                                                                                   | ❌    |
| GPS                  |                                                                                                                   | ❌    |
| Speakers             |                                                                                                                   | ❌    |
| Microphone           |                                                                                                                   | ❌    |
| GPU                  |                                                                                                                   | ❌    |
| Camera               |                                                                                                                   | ❌    |
| Mobile Data          |                                                                                                                   | ❌    |
| Display              |                                                                                                                   | ✅    |
| Vibration            |                                                                                                                   | ❌    |
| S Pen                |                                                                                                                   | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Poco F4 GT

<img align="right" src="Resources/Pictures/Xiaomi-Poco-F4-GT.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** ingres

**Contributors:** [Robotix](https://github.com/Robotix22/), [Nikka](https://github.com/NikkaGames/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ❌    |
| Proximity Sensor     |               | ❌    |
| Light Sensor         |               | ❌    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ❌    |
| USB Host Mode        |               | ✅    |
| USB Device Mode      |               | ❌    |
| USB Power Delivery   |               | ❌    |
| Charging             |               | ❌    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ❌    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ❌    |
| Speakers             |               | ❌    |
| Microphone           |               | ❌    |
| GPU                  |               | ❌    |
| Camera               |               | ❌    |
| Mobile Data          |               | ❌    |
| Display              |               | ✅    | 
| Vibration            |               | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 888/888+ Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Asus Devices</strong></b></summary>

## Asus ROG Phone 5

<img align="right" src="Resources/Pictures/Asus-ROG-Phone-5.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** i005d

**Contributors:** [Robotix](https://github.com/Robotix22/), [Alfa](https://github.com/alfaonyt/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| Windows Boot       |                                     | ❌    |
| Linux Boot         |                                     | ❌    |

</details>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## Oneplus 9

<img align="right" src="Resources/Pictures/Oneplus-9.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** lemonade

**Contributors:** [Arminas](https://github.com/arminask), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| Windows Boot       |                                     | ✅    |
| Linux Boot         |                                     | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| Side Buttons         |             | ✅    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Barometer Sensor     |             | ❌    |
| Geomagnetic Sensor   |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| Hall Sensor          |             | ❌    |
| Gravity Sensor       |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ✅    |
| Battery              |             | ✅    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ✅    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ✅    |
| WLAN                 |             | ✅    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ✅    |
| GPS                  |             | ✅    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy S21 FE

<table>
<tr><td>

> [!CAUTION]
> `BIT-18` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S21-Fe.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** r9qb2

**Contributors:** [Robotix](https://github.com/Robotix22/), [Nikroks](https://github.com/N1kroks/), [Icesito68](https://github.com/Icesito68/)

### UEFI Status

| Feature            | Description              | State |
|:-------------------|:-------------------------|:-----:|
| Display            |                          | ✅    |
| Internal Storage   |                          | ✅    |
| Side Buttons       |                          | ✅    |
| USB Host Mode      |                          | ❌    |
| USB Device Mode    |                          | ❌    |
| USB Power Delivery |                          | ❌    |
| Mass Storage       | Needs Device Mode        | ❌    |
| Windows Boot       |                          | ✅    |
| Linux Boot         |                          | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description                                                                                                       | State |
|:---------------------|:------------------------------------------------------------------------------------------------------------------|:-----:|
| Internal Storage     | Needs [Special Setup](https://github.com/Project-Silicium/Guides/blob/main/Vendors/Samsung/Modding-UFS/README.md) | ✅    |
| Side Buttons         |                                                                                                                   | ❌    |
| Proximity Sensor     |                                                                                                                   | ❌    |
| Light Sensor         |                                                                                                                   | ❌    |
| Accelerometer Sensor |                                                                                                                   | ❌    |
| Compass Sensor       |                                                                                                                   | ❌    |
| Gyroscope Sensor     |                                                                                                                   | ❌    |
| Fingerprint Sensor   |                                                                                                                   | ❌    |
| Hall Sensor          |                                                                                                                   | ❌    |
| Temperature Sensor   |                                                                                                                   | ❌    |
| Battery              |                                                                                                                   | ❌    |
| USB Host Mode        |                                                                                                                   | ❌    |
| USB Device Mode      |                                                                                                                   | ❌    |
| USB Power Delivery   |                                                                                                                   | ❌    |
| Charging             |                                                                                                                   | ❌    |
| WLAN                 |                                                                                                                   | ❌    |
| CPU                  |                                                                                                                   | ✅    |
| Touchscreen          |                                                                                                                   | ❌    |
| Bluetooth            |                                                                                                                   | ❌    |
| GPS                  |                                                                                                                   | ❌    |
| Speakers             |                                                                                                                   | ❌    |
| Microphone           |                                                                                                                   | ❌    |
| GPU                  |                                                                                                                   | ❌    |
| Camera               |                                                                                                                   | ❌    |
| Mobile Data          |                                                                                                                   | ❌    |
| Display              |                                                                                                                   | ✅    |
| Vibration            |                                                                                                                   | ❌    |

</td></tr>
</table>

## Samsung Galaxy Z Fold 3 5G

<table>
<tr><td>

> [!CAUTION]
> `BIT-14` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Z-Fold-3-5G.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** q2q

**Contributors:** [Robotix](https://github.com/Robotix22/), [Azkali](https://github.com/Azkali/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Main Display       |                                     | ✅    |
| Cover Display      |                                     | ❌    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| Windows Boot       |                                     | ✅    |
| Linux Boot         |                                     | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description                                                                                                       | State |
|:---------------------|:------------------------------------------------------------------------------------------------------------------|:-----:|
| Internal Storage     | Needs [Special Setup](https://github.com/Project-Silicium/Guides/blob/main/Vendors/Samsung/Modding-UFS/README.md) | ✅    |
| Side Buttons         |                                                                                                                   | ❌    |
| Proximity Sensor     |                                                                                                                   | ❌    |
| Light Sensor         |                                                                                                                   | ❌    |
| Accelerometer Sensor |                                                                                                                   | ❌    |
| Compass Sensor       |                                                                                                                   | ❌    |
| Gyroscope Sensor     |                                                                                                                   | ❌    |
| Barometer Sensor     |                                                                                                                   | ❌    |
| Pedometer Sensor     |                                                                                                                   | ❌    |
| Geomagnetic Sensor   |                                                                                                                   | ❌    |
| Fingerprint Sensor   |                                                                                                                   | ❌    |
| Hall Sensor          |                                                                                                                   | ❌    |
| Heart Rate Sensor    |                                                                                                                   | ❌    |
| NFC Sensor           |                                                                                                                   | ❌    |
| Temperature Sensor   |                                                                                                                   | ❌    |
| Battery              |                                                                                                                   | ❌    |
| USB Host Mode        |                                                                                                                   | ❌    |
| USB Device Mode      |                                                                                                                   | ❌    |
| USB Power Delivery   |                                                                                                                   | ❌    |
| Charging             |                                                                                                                   | ❌    |
| WLAN                 |                                                                                                                   | ❌    |
| CPU                  |                                                                                                                   | ✅    |
| Touchscreen          |                                                                                                                   | ❌    |
| Bluetooth            |                                                                                                                   | ❌    |
| GPS                  |                                                                                                                   | ❌    |
| Speakers             |                                                                                                                   | ❌    |
| Microphone           |                                                                                                                   | ❌    |
| GPU                  |                                                                                                                   | ❌    |
| Camera               |                                                                                                                   | ❌    |
| Mobile Data          |                                                                                                                   | ❌    |
| Display              |                                                                                                                   | ✅    |
| Vibration            |                                                                                                                   | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Mi 11

<img align="right" src="Resources/Pictures/Xiaomi-Mi-11.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** venus

**Contributors:** [Robotix](https://github.com/Robotix22/), [Daniel224455](https://github.com/Daniel224455/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature               | Description | State |
|:----------------------|:------------|:-----:|
| Internal Storage      |             | ✅    |
| Side Buttons          |             | ✅    |
| Proximity Sensor      |             | ❌    |
| Light Sensor          |             | ❌    |
| Accelerometer Sensor  |             | ❌    |
| Compass Sensor        |             | ❌    |
| Gyroscope Sensor      |             | ❌    |
| Barometer Sensor      |             | ❌    |
| Geomagnetic Sensor    |             | ❌    |
| Fingerprint Sensor    |             | ❌    |
| Hall Sensor           |             | ❌    |
| Gravity Sensor        |             | ❌    |
| NFC Sensor            |             | ❌    |
| Temperature Sensor    |             | ❌    |
| Battery               |             | ❌    |
| USB Host Mode         |             | ✅    |
| USB Device Mode       |             | ❌    |
| USB Power Delivery    |             | ❌    |
| Charging              |             | ❌    |
| WLAN                  |             | ❌    |
| CPU                   |             | ✅    |
| Touchscreen           |             | ❌    |
| Bluetooth             |             | ❌    |
| GPS                   |             | ❌    |
| Speakers              |             | ❌    |
| Microphone            |             | ❌    |
| GPU                   |             | ❌    |
| Camera                |             | ❌    |
| Mobile Data           |             | ❌    |
| Display               |             | ✅    |
| Vibration             |             | ❌    |

</td></tr>
</table>

## Xiaomi 11T Pro

<img align="right" src="Resources/Pictures/Xiaomi-11T-Pro.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** vili

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| Windows Boot       |                                     | ✅    |
| Linux Boot         |                                     | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| Side Buttons         |             | ✅    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Barometer Sensor     |             | ❌    |
| Geomagnetic Sensor   |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| Hall Sensor          |             | ❌    |
| Gravity Sensor       |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ✅    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ❌    |
| USB Device Mode      |             | ✅    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 865/865+/870 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 8T

<img align="right" src="Resources/Pictures/OnePlus-8T.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** kebab

**Contributors:** [Robotix](https://github.com/Robotix22/), [SwedMlite](https://github.com/SwedMlite/)

### UEFI Status

| Feature            | Description        | State |
|:-------------------|:-------------------|:-----:|
| Display            |                    | ✅    |
| Internal Storage   |                    | ✅    |
| Side Buttons       |                    | ✅    |
| USB Host Mode      |                    | ✅    |
| USB Device Mode    |                    | ❌    |
| USB Power Delivery |                    | ❌    |
| Mass Storage       | Needs Device Mode  | ❌    |
| Windows Boot       |                    | ✅    |
| Linux Boot         |                    | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Hall Sensor          |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Lenovo Devices</strong></b></summary>

## Lenovo Legion Tab Y700

<img align="right" src="Resources/Pictures/Lenovo-Legion-Tab-Y700.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** 9707f

**Contributors:** [hyusang](https://github.com/cloudsweets/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ❌    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature               | Description | State |
|:----------------------|:------------|:-----:|
| Internal Storage      |             | ✅    |
| SD Card               |             | ❌    |
| Side Buttons          |             | ❌    |
| Proximity Sensor      |             | ❌    |
| Light Sensor          |             | ❌    |
| Accelerometer Sensor  |             | ❌    |
| Compass Sensor        |             | ❌    |
| Gyroscope Sensor      |             | ❌    |
| Fingerprint Sensor    |             | ❌    |
| Hall Sensor           |             | ❌    |
| Temperature Sensor    |             | ❌    |
| Battery               |             | ❌    |
| USB Host Mode         |             | ✅    |
| USB Device Mode       |             | ❌    |
| USB Power Delivery    |             | ❌    |
| Charging              |             | ❌    |
| WLAN                  |             | ❌    |
| CPU                   |             | ✅    |
| Touchscreen           |             | ❌    |
| Bluetooth             |             | ❌    |
| GPS                   |             | ❌    |
| Speakers              |             | ❌    |
| 3.5mm Audio Jack      |             | ❌    |
| Microphone            |             | ❌    |
| GPU                   |             | ❌    |
| Camera                |             | ❌    |
| Mobile Data           |             | ❌    |
| Display               |             | ✅    |
| Vibration             |             | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Realme Devices</strong></b></summary>

## Realme GT NEO 2

<img align="right" src="Resources/Pictures/Realme-GT-NEO-2.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** bitra

**Contributors:** [Robotix](https://github.com/Robotix22/), [kubawis128](https://github.com/kubawis128/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy S20 FE

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S20-FE-r8q.png" width="390" alt="Preview">

**State:** Inactive <br>
**Codename:** r8q

**Contributors:** [olegos2](https://github.com/olegos2), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| SD Card            |                   | ❌    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ❌    |

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Pad 6

<img align="right" src="Resources/Pictures/Xiaomi-Pad-6.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** pipa

**Contributors:** [Statzar](https://github.com/Statzar), [N1kroks](https://github.com/N1kroks), [Robotix](https://github.com/Robotix22/), [6adp](https://github.com/6adp)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ✅    |
| Side Buttons       |                | ✅    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ✅    |
| USB Power Delivery |                | ❌    |
| Mass Storage       |                | ✅    |
| Windows Boot       |                | ✅    |
| Linux Boot         |                | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description                       | State |
|:---------------------|:----------------------------------|:-----:|
| Internal Storage     |                                   | ✅    |
| Side Buttons         |                                   | ✅    |
| Light Sensor         |                                   | ❌    |
| Accelerometer Sensor |                                   | ❌    |
| Compass Sensor       |                                   | ❌    |
| Gyroscope Sensor     |                                   | ❌    |
| Hall Sensor          |                                   | ❌    |
| Temperature Sensor   |                                   | ❌    |
| Battery              |                                   | ✅    |
| USB Host Mode        |                                   | ❌    |
| USB Device Mode      |                                   | ✅    |
| USB Power Delivery   |                                   | ❌    |
| Charging             |                                   | ❌    |
| WLAN                 |                                   | ❌    |
| CPU                  |                                   | ✅    |
| Touchscreen          |                                   | ❌    |
| Bluetooth            |                                   | ❌    |
| Speakers             |                                   | ❌    |
| Microphone           |                                   | ❌    |
| GPU                  |                                   | ❌    |
| Camera               |                                   | ❌    |
| Display              |                                   | ✅    |

</td><td>

| Feature              | Description                       | State |
|:---------------------|:----------------------------------|:-----:|
| Internal Storage     |                                   | ✅    |
| Side Buttons         |                                   | ❌    |
| Light Sensor         |                                   | ❌    |
| Accelerometer Sensor |                                   | ❌    |
| Compass Sensor       |                                   | ❌    |
| Gyroscope Sensor     |                                   | ❌    |
| Hall Sensor          |                                   | ❌    |
| Temperature Sensor   |                                   | ❌    |
| Battery              |                                   | ❌    |
| USB Host Mode        |                                   | ❌    |
| USB Device Mode      |                                   | ✅    |
| USB Power Delivery   |                                   | ❌    |
| Charging             |                                   | ❌    |
| WLAN                 |                                   | ❌    |
| CPU                  |                                   | ✅    |
| Touchscreen          |                                   | ❌    |
| Bluetooth            |                                   | ❌    |
| Speakers             |                                   | ❌    |
| Microphone           |                                   | ❌    |
| GPU                  |                                   | ❌    |
| Camera               |                                   | ❌    |
| Display              |                                   | ✅    |

</td></tr>
</table>

## Xiaomi Poco F3 / Redmi K40 / Mi 11X

<img align="right" src="Resources/Pictures/Xiaomi-Poco-F3.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** alioth <br>
**Models:** 3

**Contributors:** [Robotix](https://github.com/Robotix22/), [SwedMlite](https://github.com/SwedMlite/), [hyusang](https://github.com/cloudsweets/), [AdrianoA3](https://github.com/AdrianoA3/), [N1kroks](https://github.com/N1kroks/)

### UEFI Status

| Feature            | Description    | State |
|:-------------------|:---------------|:-----:|
| Display            |                | ✅    |
| Internal Storage   |                | ✅    |
| Side Buttons       |                | ✅    |
| USB Host Mode      |                | ❌    |
| USB Device Mode    |                | ✅    |
| USB Power Delivery |                | ❌    |
| Mass Storage       |                | ✅    |
| Windows Boot       |                | ✅    |
| Linux Boot         |                | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description                       | State |
|:---------------------|:----------------------------------|:-----:|
| Internal Storage     |                                   | ✅    |
| Side Buttons         |                                   | ✅    |
| Proximity Sensor     |                                   | ❌    |
| Light Sensor         |                                   | ❌    |
| Accelerometer Sensor |                                   | ✅    |
| Compass Sensor       |                                   | ✅    |
| Gyroscope Sensor     |                                   | ✅    |
| Fingerprint Sensor   |                                   | ❌    |
| NFC Sensor           |                                   | ❌    |
| Battery              |                                   | ✅    |
| USB Host Mode        |                                   | ✅    |
| USB Device Mode      |                                   | ✅    |
| USB Power Delivery   |                                   | ✅    |
| Charging             | Slow                              | ⚠️    |
| WLAN                 |                                   | ❌    |
| CPU                  |                                   | ✅    |
| Touchscreen          |                                   | ✅    |
| Bluetooth            |                                   | ✅    |
| GPS                  |                                   | ❌    |
| Speakers             |                                   | ✅    |
| Microphone           |                                   | ❌    |
| GPU                  |                                   | ❌    |
| Camera               |                                   | ❌    |
| Mobile Data          |                                   | ❌    |
| Display              |                                   | ✅    |
| Vibration            |                                   | ❌    |

</td><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/mainlining/linux/tree/nikroks/alioth)

| Feature              | Description                       | State |
|:---------------------|:----------------------------------|:-----:|
| Internal Storage     |                                   | ✅    |
| Side Buttons         |                                   | ✅    |
| Proximity Sensor     |                                   | ❌    |
| Light Sensor         |                                   | ✅    |
| Accelerometer Sensor |                                   | ✅    |
| Compass Sensor       |                                   | ✅    |
| Gyroscope Sensor     |                                   | ❌    |
| Fingerprint Sensor   |                                   | ❌    |
| NFC Sensor           |                                   | ✅    |
| Battery              |                                   | ✅    |
| USB Host Mode        |                                   | ✅    |
| USB Device Mode      |                                   | ✅    |
| USB Power Delivery   |                                   | ✅    |
| Charging             |                                   | ⚠️    |
| WLAN                 |                                   | ✅    |
| CPU                  |                                   | ✅    |
| Touchscreen          |                                   | ✅    |
| Bluetooth            |                                   | ✅    |
| GPS                  |                                   | ❌    |
| Speakers             |                                   | ✅    |
| Microphone           |                                   | ❌    |
| GPU                  |                                   | ✅    |
| Camera               |                                   | ⚠️    |
| Mobile Data          |                                   | ❌    |
| Display              |                                   | ✅    |
| Vibration            |                                   | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 855/855+/860 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>LG Devices</strong></b></summary>

## LG G8x ThinQ

<img align="right" src="Resources/Pictures/LG-G8x-ThinQ.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** mh2

**Contributors:** [Rostislav Lastochkin](https://github.com/remtrik)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ✅    |

</details>

---

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Pad 5

<img align="right" src="Resources/Pictures/Xiaomi-Pad-5.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** nabu

**Contributors:** [iNUCi](https://github.com/iNUCi), [remtrik](https://github.com/remtrik), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/erdilS/Port-Windows-11-Xiaomi-Pad-5/releases/tag/Drivers).

| Feature              | Description                                                  | State |
|:---------------------|:-------------------------------------------------------------|:-----:|
| Internal Storage     |                                                              | ✅    |
| Side Buttons         |                                                              | ✅    |
| Proximity Sensor     |                                                              | ❌    |
| Accelerometer Sensor |                                                              | ✅    |
| Compass Sensor       |                                                              | ❌    |
| Gyroscope Sensor     |                                                              | ❌    |
| Fingerprint Sensor   |                                                              | ❌    |
| NFC Sensor           |                                                              | ❌    |
| Temperature Sensor   |                                                              | ❔    |
| Battery              |                                                              | ✅    |
| USB                  |                                                              | ✅    |
| Charging             | Very Slow                                                    | ⚠️    |
| WLAN                 |                                                              | ✅    |
| CPU                  |                                                              | ✅    |
| Touchscreen          |                                                              | ✅    |
| Bluetooth            |                                                              | ✅    |
| GPS                  |                                                              | ✅    |
| Speakers             |                                                              | ✅    |
| Microphone           |                                                              | ✅    |
| GPU                  |                                                              | ✅    |
| Flashlight           | Accessible only from Windows Camera, acts like a Stroboscope | ⚠️    |
| Camera               |                                                              | ❌    |
| Display              |                                                              | ✅    |
| Vibration            |                                                              | ❌    |

</td><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://gitlab.com/sm8150-mainline/linux).

| Feature              | Description                                                  | State |
|:---------------------|:-------------------------------------------------------------|:-----:|
| Internal Storage     |                                                              | ✅    |
| Side Buttons         |                                                              | ✅    |
| Proximity Sensor     |                                                              | ❌    |
| Accelerometer Sensor |                                                              | ❌    |
| Compass Sensor       |                                                              | ❌    |
| Gyroscope Sensor     |                                                              | ❌    |
| Fingerprint Sensor   |                                                              | ❌    |
| NFC Sensor           |                                                              | ❌    |
| Temperature Sensor   |                                                              | ✅    |
| Battery              |                                                              | ✅    |
| USB                  |                                                              | ✅    |
| Charging             |                                                              | ✅    |
| WLAN                 |                                                              | ✅    |
| CPU                  |                                                              | ✅    |
| Touchscreen          |                                                              | ✅    |
| Bluetooth            |                                                              | ✅    |
| GPS                  |                                                              | ❌    |
| Speakers             | Top right Speaker doesn't work                               | ⚠️    |
| Microphone           |                                                              | ✅    |
| GPU                  |                                                              | ✅    |
| Flashlight           |                                                              | ❌    |
| Camera               |                                                              | ❌    |
| Display              |                                                              | ✅    |
| Vibration            |                                                              | ❌    |

</td></tr>
</table>

## Xiaomi Mi 9

<img align="right" src="Resources/Pictures/Xiaomi-Mi-9.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** cepheus

**Contributors:** [Daniel224455](https://github.com/Daniel224455)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/qaz6750/XiaoMi9-Drivers/releases/latest).

| Feature              | Description                                                  | State |
|:---------------------|:-------------------------------------------------------------|:-----:|
| Internal Storage     |                                                              | ✅    |
| Side Buttons         |                                                              | ✅    |
| Proximity Sensor     |                                                              | ❌    |
| Accelerometer Sensor |                                                              | ✅    |
| Compass Sensor       |                                                              | ✅    |
| Gyroscope Sensor     |                                                              | ✅    |
| Fingerprint Sensor   |                                                              | ❌    |
| NFC Sensor           |                                                              | ❌    |
| Temperature Sensor   |                                                              | ❔    |
| Battery              |                                                              | ✅    |
| USB                  |                                                              | ✅    |
| Charging             | Very Slow                                                    | ⚠️    |
| WLAN                 |                                                              | ✅    |
| CPU                  |                                                              | ✅    |
| Touchscreen          |                                                              | ✅    |
| Bluetooth            |                                                              | ✅    |
| GPS                  |                                                              | ✅    |
| Speakers             |                                                              | ✅    |
| Microphone           |                                                              | ✅    |
| GPU                  |                                                              | ✅    |
| Flashlight           |                                                              | ❌    |
| Camera               |                                                              | ❌    |
| Mobile Data          |                                                              | ✅️    |
| Display              |                                                              | ✅    |
| Vibration            |                                                              | ❌    |

</td></tr>
</table>

## Xiaomi Poco X3 Pro

<img align="right" src="Resources/Pictures/Xiaomi-Poco-X3-Pro.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** vayu

**Contributors:** [Daniel224455](https://github.com/Daniel224455), [remtrik](https://github.com/remtrik), [Nikroks](https://github.com/N1kroks)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| SD Card            |             | ❌    |
| Mass Storage       |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ✅    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/woa-vayu/POCOX3Pro-Releases/releases/latest).

| Feature              | Description                                                  | State |
|:---------------------|:-------------------------------------------------------------|:-----:|
| Internal Storage     |                                                              | ✅    |
| SD Card              |                                                              | ✅    |
| Side Buttons         |                                                              | ✅    |
| Proximity Sensor     |                                                              | ❌    |
| Accelerometer Sensor |                                                              | ✅    |
| Compass Sensor       |                                                              | ✅    |
| Gyroscope Sensor     |                                                              | ✅    |
| Fingerprint Sensor   |                                                              | ❌    |
| NFC Sensor           |                                                              | ❌    |
| Temperature Sensor   |                                                              | ❔    |
| Battery              |                                                              | ✅    |
| USB                  |                                                              | ✅    |
| Charging             | Very Slow                                                    | ⚠️    |
| WLAN                 |                                                              | ✅    |
| CPU                  |                                                              | ✅    |
| Touchscreen          |                                                              | ✅    |
| Bluetooth            |                                                              | ✅    |
| GPS                  |                                                              | ✅    |
| Speakers             |                                                              | ✅    |
| 3.5mm Audio Jack     |                                                              | ✅    |
| Microphone           |                                                              | ✅    |
| GPU                  |                                                              | ✅    |
| Flashlight           | Accessible only from Windows Camera, acts like a Stroboscope | ⚠️    |
| Camera               |                                                              | ❌    |
| Mobile Data          |                                                              | ✅️    |
| Display              |                                                              | ✅    |
| Vibration            |                                                              | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 845 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>LG Devices</strong></b></summary>

## LG Velvet 4G

<img align="right" src="Resources/Pictures/LG-Velvet.png" width="300" alt="Preview">

**State:** Inactive <br>
**Codename:** caymanslm

**Contributors:** [CodeLindro](https://github.com/leandrofriedrich/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ❔    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs Windows Drivers.

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ✅    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| Hall Sensor          |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ✅    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ✅    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table> 

</details>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 6

<img align="right" src="Resources/Pictures/OnePlus-6.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** enchilada

**Contributors:** [Daniel224455](https://github.com/Daniel224455/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ✅    |
| Mass Storage       |                   | ✅    |
| Windows Boot       |                   | ⚠️    |
| Linux Boot         |                   | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE Boots. A DSDT is required for full Windows.

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ❌    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy S9

<table>
<tr><td>

> [!CAUTION]
> `BIT-9` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-S9.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** starqltechn

**Contributors:** [Violet](https://github.com/ghatt-o/) [Robotix](https://github.com/Robotix22/)
 
### UEFI Status

| Feature            |  Description      | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       | Only volume keys  | ⚠️    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ❔    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Linux</th></tr>
<tr><td>

> [!NOTE]
> The PostmarketOS Site for this Device can be Found [here](https://wiki.postmarketos.org/wiki/Samsung_Galaxy_S9_(samsung-starqltechn)).

| Feature              | Description   | State |
|:---------------------|:--------------|:-----:|
| Internal Storage     |               | ✅    |
| Side Buttons         |               | ✅    |
| Accelerometer Sensor |               | ❌    |
| Compass Sensor       |               | ❌    | 
| Gyroscope Sensor     |               | ❌    |
| Fingerprint Sensor   |               | ❌    |
| NFC Sensor           |               | ❌    |
| Temperature Sensor   |               | ❌    |
| Battery              |               | ✅    |
| USB Host Mode        |               | ❌    |
| USB Device Mode      |               | ✅    |
| USB Power Delivery   |               | ❌    |
| Charging             | Slow Charging | ✅    |
| WLAN                 |               | ❌    |
| CPU                  |               | ✅    |
| Touchscreen          |               | ✅    |
| Bluetooth            |               | ❌    |
| GPS                  |               | ✅    |
| Speakers             |               | ✅    |
| Microphone           |               | ⚠️    |
| GPU                  |               | ✅    |
| Camera               |               | ❌    |
| Flashlight           |               | ❌    |
| Mobile Data          |               | ✅    |
| Display              |               | ✅    | 
| Vibration            |               | ✅    |
| SD Card              |               | ✅    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Mi 8 Pro

<img align="right" src="Resources/Pictures/Xiaomi-Mi-8-Pro.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** equuleus

**Contributors:** [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ❌    |

## Xiaomi Mi Mix 2S

<img align="right" src="Resources/Pictures/Xiaomi-Mi-Mix-2S.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** polaris

**Contributors:** [Daniel224455](https://github.com/Daniel224455/), [TrustedFloppa](https://github.com/TrustedFloppa/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| Windows Boot       |                   | ⚠️    |
| Linux Boot         |                   | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE Boots.

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ❌    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 835 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

<details>
<summary><b><strong>OnePlus Devices</strong></b></summary>

## OnePlus 5

<img align="right" src="Resources/Pictures/OnePlus-5.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** cheeseburger

**Contributors:** [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description              | State |
|:-------------------|:-------------------------|:-----:|
| Display            |                          | ✅    |
| Internal Storage   |                          | ✅    |
| Side Buttons       |                          | ✅    |
| USB Host Mode      |                          | ❌    |
| USB Device Mode    |                          | ✅    |
| USB Power Delivery |                          | ❌    |
| Mass Storage       |                          | ✅    |
| Windows Boot       |                          | ❌    |
| Linux Boot         |                          | ✅    |

<table>
<tr><th>Linux</th>
<tr><td>

> [!NOTE]
> The PostmarketOS Site for this Device fixes can be Found [here](https://wiki.postmarketos.org/wiki/OnePlus_5_(oneplus-cheeseburger)).

> [!NOTE]
> Arch ARM seems to be most stable.

| Feature              | Description               | State |
|:---------------------|:--------------------------|:-----:|
| Internal Storage     |                           | ✅    |
| Side Buttons         |                           | ✅    |
| Proximity Sensor     |                           | ❌    |
| Light Sensor         |                           | ❌    |
| Accelerometer Sensor |                           | ❌    |
| Compass Sensor       |                           | ❌    |
| Fingerprint Sensor   |                           | ❌    |
| Hall Sensor          |                           | ✅    |
| NFC Sensor           |                           | ✅    |
| Temperature Sensor   |                           | ❌    |
| Battery              |                           | ✅    |
| USB Host Mode        |                           | ❌    |
| USB Device Mode      |                           | ✅    |
| USB Power Delivery   |                           | ❔    |
| Charging             |                           | ✅    |
| WLAN                 | Unstable                  | ⚠️    |
| CPU                  |                           | ✅    |
| Touchscreen          | Upside down, fix on wiki  | ⚠️    |
| Bluetooth            |                           | ✅    |
| GPS                  |                           | ✅    |
| Speakers             |                           | ❌    |
| 3.5mm Audio Jack     |                           | ❌    |
| Microphone           |                           | ❌    |
| GPU                  | Unstable                  | ⚠️    |
| Camera               |                           | ❌    |
| Mobile Data          |                           | ❌    |
| Display              |                           | ✅    |
| Vibration            |                           | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 780G Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Mi 11 Lite 5G

<img align="right" src="Resources/Pictures/Xiaomi-Mi-11-Lite-5G.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** renoir

**Contributors:** [Arminas](https://github.com/arminask/)

### UEFI Status

| Feature            | Description              | State |
|:-------------------|:-------------------------|:-----:|
| Display            |                          | ✅    |
| Internal Storage   |                          | ✅    |
| Side Buttons       |                          | ✅    |
| USB Host Mode      |                          | ❌    |
| USB Device Mode    |                          | ✅    |
| USB Power Delivery |                          | ❌    |
| Mass Storage       |                          | ✅    |
| Windows Boot       |                          | ✅    |
| Linux Boot         |                          | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/woa-cedros/windows_silicon_qcom_cedros).

| Feature              | Description           | State |
|:---------------------|:----------------------|:-----:|
| Internal Storage     |                       | ✅    |
| SD Card              |                       | ❌️    |
| Side Buttons         |                       | ✅    |
| Proximity Sensor     |                       | ❌    |
| Light Sensor         |                       | ❌    |
| Accelerometer Sensor |                       | ❌    |
| Compass Sensor       |                       | ❌    |
| Fingerprint Sensor   |                       | ❌    |
| Hall Sensor          |                       | ❌    |
| NFC Sensor           |                       | ❌    |
| Temperature Sensor   |                       | ✅    |
| Battery              |                       | ✅    |
| USB Host Mode        |                       | ✅    |
| USB Device Mode      |                       | ✅    |
| USB Power Delivery   |                       | ❌    |
| Charging             |                       | ✅    |
| WLAN                 |                       | ❌    |
| CPU                  |                       | ✅    |
| Touchscreen          |                       | ❌    |
| Bluetooth            |                       | ✅    |
| GPS                  |                       | ✅    |
| Speakers             |                       | ❌    |
| Microphone           |                       | ❌    |
| GPU                  |                       | ❌    |
| Camera               |                       | ❌    |
| Mobile Data          |                       | ❌    |
| Display              |                       | ✅    |
| Vibration            |                       | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 778G/778G+/782G Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only Windows Builds 26090 or higher Work.

</td></tr>
</table>

<details>
<summary><b><strong>Nothing Devices</strong></b></summary>

## Nothing Phone (1)

<img align="right" src="Resources/Pictures/Nothing-Phone-1.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** spacewar

**Contributors:** [Robotix](https://github.com/Robotix22/), [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| Windows Boot       |                                     | ❌    |
| Linux Boot         |                                     | ❌    |

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy A52s 5G

<table>
<tr><td>

> [!CAUTION]
> `BIT-11` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-A52s-5G.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** a52sxq

**Contributors:** [Robotix](https://github.com/Robotix22/), [arminask](https://github.com/arminask/), People from Group <br>

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| SD Card            |                                     | ✅    |
| Windows Boot       |                                     | ✅    |
| Linux Boot         |                                     | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/woa-a52s/windows_oem_samsung_a52sxq).

| Feature              | Description           | State |
|:---------------------|:----------------------|:-----:|
| Internal Storage     |                       | ✅    |
| SD Card              |                       | ✅️    |
| Side Buttons         |                       | ✅    |
| Proximity Sensor     |                       | ✅    |
| Light Sensor         |                       | ✅    |
| Accelerometer Sensor |                       | ✅    |
| Compass Sensor       |                       | ✅    |
| Fingerprint Sensor   |                       | ❌    |
| Hall Sensor          |                       | ✅    |
| NFC Sensor           |                       | ❌    |
| Temperature Sensor   |                       | ✅    |
| Battery              |                       | ✅    |
| USB Host Mode        |                       | ✅    |
| USB Device Mode      |                       | ✅    |
| USB Power Delivery   |                       | ❌    |
| Charging             |                       | ✅    |
| WLAN                 |                       | ✅    |
| CPU                  |                       | ✅    |
| Touchscreen          |                       | ✅    |
| Bluetooth            |                       | ✅    |
| GPS                  |                       | ✅    |
| Speakers             |                       | ❌    |
| Microphone           |                       | ❌    |
| GPU                  |                       | ❌    |
| Camera               |                       | ❌    |
| Mobile Data          |                       | ❌    |
| Display              |                       | ✅    |
| Vibration            |                       | ✅    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi 11 Lite 5G NE / Xiaomi 11 Lite NE 5G / Xiaomi Mi 11 LE / Xiaomi Mi 11 Lite NE

<img align="right" src="Resources/Pictures/Xiaomi-11-Lite-5G-NE.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** lisa

**Contributors:** [ETCHDEV](https://github.com/ETCHDEV/), [Nikroks](https://github.com/N1kroks/), [Aistop](https://github.com/AistopGit/), [remtrik](https://github.com/remtrik), [Arminas](https://github.com/arminask), [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       | Unstable, Breaks on Large Transfers | ⚠️    |
| SD Card            |                                     | ❌    |
| Windows Boot       |                                     | ✅    |
| Linux Boot         |                                     | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/AistopGit/windows_oem_xiaomi_lisa).

| Feature              | Description                                       | State |
|:---------------------|:--------------------------------------------------|:-----:|
| Internal Storage     |                                                   | ✅    |
| SD Card              |                                                   | ✅    |
| Side Buttons         |                                                   | ✅    |
| Proximity Sensor     |                                                   | ❔    |
| Light Sensor         |                                                   | ❌    |
| Accelerometer Sensor |                                                   | ✅    |
| Compass Sensor       |                                                   | ✅    |
| Fingerprint Sensor   |                                                   | ❌    |
| Hall Sensor          |                                                   | ❔    |
| NFC Sensor           |                                                   | ❌    |
| Temperature Sensor   | Some sensors don't work                           | ⚠️    |
| Battery              |                                                   | ✅    |
| USB Host Mode        |                                                   | ✅    |
| USB Device Mode      |                                                   | ✅    |
| USB Power Delivery   |                                                   | ✅    |
| Charging             | Fast charging temporarily breaks host mode and PD | ✅    |
| WLAN                 |                                                   | ✅    |
| CPU                  |                                                   | ✅    |
| Touchscreen          |                                                   | ✅    |
| Bluetooth            |                                                   | ✅    |
| GPS                  |                                                   | ✅    |
| Speakers             |                                                   | ❌    |
| Microphone           |                                                   | ❌    |
| GPU                  | Has visual artifacts that cause slight lags       | ⚠️    |
| Camera               |                                                   | ❌    |
| Mobile Data          | SIM2 doesn't work                                 | ✅    |
| Display              |                                                   | ✅    |
| Vibration            |                                                   | ✅    |

</td></tr>
</table>

</details>
---

</details>

<details>
<summary><b><strong>Snapdragon 750G Devices</strong></b></summary>

<br>

</td></tr>
</table>

<details>
<summary><b><strong>Motorola Devices</strong></b></summary>

## Motorola Moto G 5G

<img align="right" src="Resources/Pictures/Motorola-Moto-G-5G.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** kiev

**Contributors:** [kdetechy-mp4](https://github.com/kdetechy-mp4/)

### UEFI Status

| Feature            | Description                         | State |
|:-------------------|:------------------------------------|:-----:|
| Display            |                                     | ✅    |
| Internal Storage   |                                     | ✅    |
| Side Buttons       |                                     | ✅    |
| USB Host Mode      |                                     | ❌    |
| USB Device Mode    |                                     | ✅    |
| USB Power Delivery |                                     | ❌    |
| Mass Storage       |                                     | ✅    |
| SD Card            |                                     | ✅    |
| Windows Boot       | No ACPI tables yet.                 | ❌    |
| Linux Boot         |                                     | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 730/730G/732G Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Lenovo Devices</strong></b></summary>

## Lenovo Tab P11 Pro

<img align="right" src="Resources/Pictures/Lenovo-Tab-P11-Pro-2020.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** j706f

**Contributors:** [hyusang](https://github.com/cloudsweets/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ❔    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| Hall Sensor          |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ❌    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Poco X3 NFC

<img align="right" src="Resources/Pictures/Xiaomi-Poco-X3-NFC.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** surya

**Contributors:** [remtrik](https://github.com/remtrik), [Nikroks](https://github.com/N1kroks)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs Windows Drivers.

| Feature              | Description              | State |
|:---------------------|:-------------------------|:-----:|
| Internal Storage     |                          | ✅    |
| SD Card              |                          | ✅    |
| Side Buttons         |                          | ✅    |
| Proximity Sensor     |                          | ❌    |
| Light Sensor         |                          | ❌    |
| Accelerometer Sensor |                          | ❌    |
| Compass Sensor       |                          | ❌    |
| Gyroscope Sensor     |                          | ❌    |
| Barometer Sensor     |                          | ❌    |
| Geomagnetic Sensor   |                          | ❌    |
| Fingerprint Sensor   |                          | ❌    |
| Hall Sensor          |                          | ❌    |
| Gravity Sensor       |                          | ❌    |
| NFC Sensor           |                          | ⚠️    |
| Temperature Sensor   |                          | ✅    |
| Battery              |                          | ✅    |
| USB Host Mode        |                          | ✅    |
| USB Device Mode      | Needs manual mode change | ⚠️    |
| USB Power Delivery   |                          | ✅    |
| Charging             |                          | ⚠️    |
| WLAN                 |                          | ✅    |
| CPU                  |                          | ✅    |
| Touchscreen          |                          | ✅    |
| Bluetooth            |                          | ✅    |
| GPS                  |                          | ✅    |
| Speakers             |                          | ❌    |
| Microphone           |                          | ❌    |
| GPU                  |                          | ❌    |
| Camera               |                          | ❌    |
| Mobile Data          |                          | ✅    |
| Display              |                          | ✅    |
| Vibration            |                          | ❌    |

</td></tr>
</table>

## Xiaomi Poco X2 / Redmi K30

<img align="right" src="Resources/Pictures/Xiaomi-Poco-X2.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** phoenix <br>
**Models:** 2

**Contributors:** [remtrik](https://github.com/remtrik)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| SD Card            |                   | ❌    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ❌    |

## Xiaomi Redmi Note 12 Pro 4G

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-12-Pro-4G.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** sweet_k6a

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ❔    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 720G Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi Note 9 Pro / 9 Pro India / 9 Pro Max India / 10 Lite / 9S / Poco M2 Pro

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-9S.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** miatoll <br>
**Models:** 6

**Contributors:** [N1kroks](https://github.com/N1kroks/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/woa-miatoll/Miatoll-Releases).

| Feature              | Description              | State |
|:---------------------|:-------------------------|:-----:|
| Internal Storage     |                          | ✅    |
| SD Card              |                          | ✅    |
| Side Buttons         |                          | ✅    |
| Proximity Sensor     |                          | ✅    |
| Light Sensor         |                          | ✅    |
| Accelerometer Sensor |                          | ✅    |
| Compass Sensor       |                          | ✅    |
| Gyroscope Sensor     |                          | ✅    |
| Fingerprint Sensor   |                          | ❌    |
| NFC Sensor           |                          | ❌    |
| Battery              |                          | ✅    |
| USB Host Mode        |                          | ✅    |
| USB Device Mode      | Needs manual mode change | ⚠️    |
| USB Power Delivery   |                          | ✅    |
| Charging             |                          | ❌    |
| WLAN                 |                          | ✅    |
| CPU                  |                          | ✅    |
| Touchscreen          |                          | ✅    |
| Bluetooth            |                          | ✅    |
| GPS                  |                          | ✅    |
| Speakers             |                          | ✅    |
| 3.5mm Audio Jack     |                          | ❌    |
| Microphone           |                          | ❌    |
| GPU                  |                          | ✅    |
| Camera               |                          | ❌    |
| Mobile Data          |                          | ✅    |
| Display              |                          | ✅    |
| Vibration            |                          | ❌    |

</td><td>

> [!IMPORTANT]
> Linux Requires: [Mainline Kernel](https://github.com/sm7125-mainline/linux).

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ✅    |
| Side Buttons         |             | ✅    |
| Proximity Sensor     |             | ✅    |
| Light Sensor         |             | ✅    |
| Accelerometer Sensor |             | ✅    |
| Compass Sensor       |             | ✅    |
| Gyroscope Sensor     |             | ✅    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Battery              |             | ✅    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ✅    |
| USB Power Delivery   |             | ✅    |
| Charging             |             | ❌    |
| WLAN                 |             | ✅    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ✅    |
| Bluetooth            |             | ✅    |
| GPS                  |             | ❌    |
| Speakers             |             | ✅    |
| 3.5mm Audio Jack     |             | ✅    |
| Microphone           |             | ✅    |
| GPU                  |             | ✅    |
| Camera               |             | ⚠️    |
| Mobile Data          |             | ✅    |
| Display              |             | ✅    |
| Vibration            |             | ✅    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy A52

<!--
<table>
<tr><td>

> [!CAUTION]
> `BIT-?` Version is Required on this Device!

</td></tr>
</table>
-->

<img align="right" src="Resources/Pictures/Samsung-Galaxy-A52.png" width="500" alt="Preview">

**State:** Active <br>
**Codename:** a52q

**Contributors:** [arminask](https://github.com/arminask/), [N1kroks](https://github.com/N1kroks/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ❌    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com).
> (Not published yet, work in progress)

| Feature              | Description           | State |
|:---------------------|:----------------------|:-----:|
| Internal Storage     |                       | ✅    |
| SD Card              |                       | ✅    |
| Side Buttons         |                       | ✅    |
| Proximity Sensor     |                       | ❌    |
| Light Sensor         |                       | ❌    |
| Accelerometer Sensor |                       | ❌    |
| Compass Sensor       |                       | ❌    |
| Gyroscope Sensor     |                       | ❌    |
| Fingerprint Sensor   |                       | ❌    |
| NFC Sensor           |                       | ❌    |
| Battery              |                       | ✅    |
| USB Host Mode        |                       | ✅    |
| USB Device Mode      |                       | ❌    |
| USB Power Delivery   |                       | ❌    |
| Charging             |                       | ✅    |
| WLAN                 |                       | ✅    |
| CPU                  |                       | ✅    |
| Touchscreen          |                       | ✅    |
| Bluetooth            |                       | ❌    |
| GPS                  |                       | ❌    |
| Speakers             |                       | ❌    |
| 3.5mm Audio Jack     |                       | ❌    |
| Microphone           |                       | ❌    |
| GPU                  |                       | ❌    |
| Camera               |                       | ❌    |
| Mobile Data          |                       | ❌    |
| Display              |                       | ✅    |
| Vibration            |                       | ✅    |

</td><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ❌    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ❌    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ❌    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ❌    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 695 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy Tab A9+ Wi-Fi

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Tab-A9+.png" width="550" alt="Preview">

**State:** Inactive <br>
**Codename:** gta9pwifi

**Contributors:** [Violet](https://github.com/ghatt-o/)

### UEFI Status

| Feature            | Description          | State |
|:-------------------|:---------------------|:-----:|
| Display            |                      | ✅    |
| Internal Storage   |                      | ✅    |
| Side Buttons       |                      | ✅    |
| USB Host Mode      |                      | ❌    |
| USB Device Mode    |                      | ✅    |
| USB Power Delivery |                      | ❌    |
| Mass Storage       |                      | ✅    |
| SD Card            |                      | ❔    |
| Windows Boot       |                      | ❌    |
| Linux Boot         |                      | ❌    |

</td></tr>
</table>

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Redmi Note 11 Pro 5G

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-11-Pro-5G.png" width="550" alt="Preview">

**State:** Inactive <br>
**Codename:** veux

**Contributors:** [Robotix](https://github.com/Robotix22/), [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description     | State |
|:-------------------|:---------------------|:-----:|
| Display            |                      | ✅    |
| Internal Storage   |                      | ✅    |
| Side Buttons       |                      | ✅    |
| USB Host Mode      |                      | ❌    |
| USB Device Mode    |                      | ✅    |
| USB Power Delivery |                      | ❌    |
| Mass Storage       | No unplug protection | ⚠️    |
| SD Card            |                      | ❌    |
| Windows Boot       |                      | ❌    |
| Linux Boot         |                      | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 680/685 Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi 10C

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-10C.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** fog

**Contributors:** [Statzar](https://github.com/Statzar/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description         | State |
|:---------------------|:--------------------|:-----:|
| Internal Storage     |                     | ✅    |
| SD Card              |Hot Plug doesn't work| ⚠️    |
| Side Buttons         |                     | ❌    |
| Proximity Sensor     |                     | ❌    |
| Light Sensor         |                     | ❌    |
| Accelerometer Sensor |                     | ❌    |
| Compass Sensor       |                     | ❌    |
| Fingerprint Sensor   |                     | ❌    |
| NFC Sensor           |                     | ❌    |
| Temperature Sensor   |                     | ❌    |
| Battery              |                     | ❌    |
| USB Host Mode        |                     | ✅    |
| USB Device Mode      |                     | ❌    |
| USB Power Delivery   |                     | ❌    |
| Charging             |                     | ❌    |
| WLAN                 |                     | ❌    |
| CPU                  |                     | ✅    |
| Touchscreen          |                     | ❌    |
| Bluetooth            |                     | ❌    |
| GPS                  |                     | ❌    |
| Speakers             |                     | ❌    |
| 3.5mm Audio Jack     |                     | ❌    |
| Microphone           |                     | ❌    |
| GPU                  |                     | ❌    |
| Camera               |                     | ❌    |
| Mobile Data          |                     | ❌    |
| Display              |                     | ✅    |
| Vibration            |                     | ❌    |

</td><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

## Xiaomi Redmi Note 11

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-11.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** spes

**Contributors:** [Statzar](https://github.com/Statzar/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

## Xiaomi Redmi Note 12

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-12.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** tapas

**Contributors:** [Statzar](https://github.com/Statzar/), [6adp](https://github.com/6adp/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ✅    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Compass Sensor       |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| NFC Sensor           |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ✅    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 665 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Mi A3

<img align="right" src="Resources/Pictures/Xiaomi-Mi-A3.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** laurel_sprout

**Contributors:** [Kernel357](https://github.com/Kernel357/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ❔    |
| SD Card            |             | ❌    |
| Windows Boot       |             | ❌    |
| Linux Boot         |             | ❌    |

## Xiaomi Redmi Note 8T

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-8T.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** willow

**Contributors:** [SwedMlite](https://github.com/SwedMlite), [Robotix](https://github.com/Robotix22/), [Vicente Cortes](https://github.com/vicenteicc2008/)

### UEFI Status

| Feature            | Description               | State |
|:-------------------|:--------------------------|:-----:|
| Display            |                           | ✅    |
| Internal Storage   |                           | ✅    |
| Side Buttons       |                           | ✅    |
| USB Host Mode      |                           | ✅    |
| USB Device Mode    |                           | ❌    |
| USB Power Delivery |                           | ✅    |
| Mass Storage       | Unstable with Device Mode | ⚠️    |
| SD Card            |                           | ❌    |
| Windows Boot       |                           | ✅    |
| Linux Boot         |                           | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ✅    |
| SD Card              |              | ❌    |
| Side Buttons         |              | ❌    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ✅    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ✅    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  | 4 Cores only | ⚠️    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| 3.5mm Audio Jack     |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    |
| Vibration            |              | ❌    |

</td></tr> </table>

## Xiaomi Redmi Note 8

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-8.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** ginkgo

**Contributors:** [index986](https://github.com/index986/)

### UEFI Status

| Feature            | Description               | State |
|:-------------------|:--------------------------|:-----:|
| Display            |                           | ✅    |
| Internal Storage   |                           | ✅    |
| Side Buttons       |                           | ✅    |
| USB Host Mode      |                           | ✅    |
| USB Device Mode    |                           | ❌    |
| USB Power Delivery |                           | ✅    |
| Mass Storage       | Needs Device mode         | ❌    |
| SD Card            |                           | ❌    |
| Windows Boot       |                           | ✅    |
| Linux Boot         |                           | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description | State |
|:---------------------|:------------|:-----:|
| Internal Storage     |             | ✅    |
| SD Card              |             | ❌    |
| Side Buttons         |             | ❌    |
| Proximity Sensor     |             | ❌    |
| Light Sensor         |             | ❌    |
| Accelerometer Sensor |             | ❌    |
| Gyroscope Sensor     |             | ❌    |
| Fingerprint Sensor   |             | ❌    |
| Temperature Sensor   |             | ❌    |
| Battery              |             | ❌    |
| USB Host Mode        |             | ❌    |
| USB Device Mode      |             | ❌    |
| USB Power Delivery   |             | ❌    |
| Charging             |             | ❌    |
| WLAN                 |             | ❌    |
| CPU                  |             | ✅    |
| Touchscreen          |             | ❌    |
| Bluetooth            |             | ❌    |
| GPS                  |             | ❌    |
| Speakers             |             | ❌    |
| 3.5mm Audio Jack     |             | ❌    |
| Microphone           |             | ❌    |
| GPU                  |             | ❌    |
| Camera               |             | ❌    |
| Mobile Data          |             | ❌    |
| Display              |             | ✅    |
| Vibration            |             | ❌    |
</td></tr>
</table>
</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 662 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

<details>
<summary><b><strong>Motorola Devices</strong></b></summary>

## Motorola Moto G30

<img align="right" src="Resources/Pictures/Motorola-Moto-G30.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** caprip

**Contributors:** [Vicente Cortes](https://github.com/vicenteicc2008/)

### UEFI Status

| Feature            | Description                     | State |
|:-------------------|:--------------------------------|:-----:|
| Display            |                                 | ✅    |
| Internal Storage   |                                 | ✅    |
| Side Buttons       | Pwr Button is Mapped as SUSPEND | ⚠️    |
| USB Host Mode      |                                 | ❌    |
| USB Device Mode    |                                 | ✅    |
| USB Power Delivery |                                 | ❌    |
| Mass Storage       |                                 | ❔    |
| SD Card            |                                 | ❌    |
| Windows Boot       |                                 | ✅    |
| Linux Boot         |                                 | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ✅    |
| SD Card              |              | ❌    |
| Side Buttons         |              | ❌    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| NFC Sensor           |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ❌    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ❌    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  | 4 Cores only | ⚠️    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| 3.5mm Audio Jack     |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    |
| Vibration            |              | ❌    |

</td></tr>
</table>

## Motorola Moto G9 Power

<img align="right" src="Resources/Pictures/Motorola-Moto-G9-Power.png" width="400" alt="Preview">

**State:** Inactive <br>
**Codename:** cebu

**Contributors:** [remtrik](https://github.com/remtrik/), [hiprivsid](https://github.com/hiprivsid/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ✅    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       | Needs Device Mode | ❌    |
| SD Card            |                   | ❌    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ❌    |

</details>

<details>
<summary><b><strong>Samsung Devices</strong></b></summary>

## Samsung Galaxy Tab A7 10.4 (2020)

<table>
<tr><td>

> [!CAUTION]
> `BIT-8` Version is Required on this Device!

</td></tr>
</table>

<img align="right" src="Resources/Pictures/Samsung-Galaxy-Tab-A7-LTE.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** gta4l

**Contributors:** [V6lhost](https://github.com/V6lhost/)

### UEFI Status

| Feature            | Description              | State |
|:-------------------|:-------------------------|:-----:|
| Display            |                          | ✅    |
| Internal Storage   |                          | ✅    |
| Side Buttons       | Only Volume Buttons      | ⚠️    |
| USB Host Mode      |                          | ✅    |
| USB Device Mode    |                          | ❌    |
| USB Power Delivery |                          | ✅    |
| Mass Storage       | Reboots                  | ❌    |
| SD Card            |                          | ❌    |
| Windows Boot       |                          | ❌    |
| Linux Boot         |                          | ❌    |

</details>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi 9T

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-9T.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** lime

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description  | State |
|:-------------------|:-------------|:-----:|
| Display            |              | ✅    |
| Internal Storage   |              | ✅    |
| Side Buttons       |              | ✅    |
| USB Host Mode      |              | ❌    |
| USB Device Mode    |              | ✅    |
| USB Power Delivery |              | ✅    |
| Mass Storage       |              | ✅    |
| SD Card            |              | ✅    |
| Windows Boot       |              | ✅    |
| Linux Boot         |              | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ✅    |
| SD Card              |              | ❌    |
| Side Buttons         |              | ❌    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Compass Sensor       |              | ❌    |
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| NFC Sensor           |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ✅    |
| USB Device Mode      |              | ❌    |
| USB Power Delivery   |              | ✅    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  |              | ✅    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| 3.5mm Audio Jack     |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    |
| Vibration            |              | ❌    |

</td><td>

| Feature              | Description                      | State |
|:---------------------|:---------------------------------|:-----:|
| Internal Storage     |                                  | ✅    |
| SD Card              |                                  | ✅    |
| Side Buttons         |                                  | ✅    |
| Proximity Sensor     |                                  | ❌    |
| Light Sensor         |                                  | ❌    |
| Accelerometer Sensor |                                  | ❌    |
| Compass Sensor       |                                  | ❌    |
| Fingerprint Sensor   |                                  | ❌    |
| NFC Sensor           |                                  | ❌    |
| Temperature Sensor   |                                  | ✅    |
| Battery              |                                  | ❌    |
| USB Host Mode        | needs manual switch              | ⚠️    |
| USB Device Mode      |                                  | ✅    |
| USB Power Delivery   | through UsbPwrEnablerDxe         | ✅    |
| Charging             |                                  | ❌    |
| WLAN                 |                                  | ❌    |
| CPU                  |                                  | ✅    |
| Touchscreen          |                                  | ❌    |
| Bluetooth            |                                  | ❌    |
| GPS                  |                                  | ❌    |
| Speakers             |                                  | ❌    |
| 3.5mm Audio Jack     |                                  | ❌    |
| Microphone           |                                  | ❌    |
| GPU                  | needs a610_zap from stock vendor | ✅    |
| Camera               |                                  | ❌    |
| Mobile Data          |                                  | ❌    |
| Display              | simplefb only                    | ⚠️    |
| Vibration            |                                  | ❌    |

</td></tr>
</table>

## Xiaomi Poco M3

<img align="right" src="Resources/Pictures/Xiaomi-Poco-M3.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** citrus

**Contributors:** [Robotix](https://github.com/Robotix22), [9.8.7.6](https://github.com/Daniel224455), [NUC](https://github.com/iNUCi), [Aistop](https://github.com/AistopGit), [All_One1](https://github.com/Ost268), [Heyylucazzz](https://github.com/heyylucazzz)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            |                   | ✅    |
| Internal Storage   |                   | ✅    |
| Side Buttons       |                   | ✅    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ✅    |
| USB Power Delivery |                   | ❌    |
| Mass Storage       |                   | ✅    |
| SD Card            |                   | ✅    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ✅    |

### OS Status

<table>
<tr><th>Linux</th></tr>
<tr><td>

| Feature              | Description  | State |
|:---------------------|:-------------|:-----:|
| Internal Storage     |              | ✅    |
| SD Card              |              | ✅    |
| Side Buttons         |              | ❌    |
| Proximity Sensor     |              | ❌    |
| Light Sensor         |              | ❌    |
| Accelerometer Sensor |              | ❌    |
| Compass Sensor       |              | ❌    |
| Gyroscope Sensor     |              | ❌    |
| Fingerprint Sensor   |              | ❌    |
| NFC Sensor           |              | ❌    |
| Temperature Sensor   |              | ❌    |
| Battery              |              | ❌    |
| USB Host Mode        |              | ❌    |
| USB Device Mode      |              | ✅    |
| USB Power Delivery   |              | ❌    |
| Charging             |              | ❌    |
| WLAN                 |              | ❌    |
| CPU                  | 4 Cores only | ⚠️    |
| Touchscreen          |              | ❌    |
| Bluetooth            |              | ❌    |
| GPS                  |              | ❌    |
| Speakers             |              | ❌    |
| 3.5mm Audio Jack     |              | ❌    |
| Microphone           |              | ❌    |
| GPU                  |              | ❌    |
| Camera               |              | ❌    |
| Mobile Data          |              | ❌    |
| Display              |              | ✅    |
| Vibration            |              | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 660 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Redmi Note 7

<img align="right" src="Resources/Pictures/Xiaomi-Redmi-Note-7.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** lavender

**Contributors:** [index986](https://github.com/index986)

### UEFI Status

| Feature            | Description                    | State |
|:-------------------|:-------------------------------|:-----:|
| Display            |                                | ✅    |
| Internal Storage   |                                | ✅    |
| Side Buttons       |                                | ✅    |
| USB Host Mode      |                                | ❌    |
| USB Device Mode    |                                | ✅    |
| USB Power Delivery |                                | ❌    |
| Mass Storage       |                                | ✅    |
| SD Card            |                                | ✅    |
| Windows Boot       |                                | ✅    |
| Linux Boot         |                                | ❌    |

### OS Status

<table>
<tr><th>Windows</th></tr>
<tr><td>

> [!IMPORTANT]
> Only Windows PE Boots.

| Feature              | Description                                | State |
|:---------------------|:-------------------------------------------|:-----:|
| Internal Storage     |                                            | ❌    |
| SD Card              |                                            | ❌    |
| Side Buttons         |                                            | ❌    |
| Proximity Sensor     |                                            | ❌    |
| Light Sensor         |                                            | ❌    |
| Accelerometer Sensor |                                            | ❌    |
| Compass Sensor       |                                            | ❌    |
| Gyroscope Sensor     |                                            | ❌    |
| Fingerprint Sensor   |                                            | ❌    |
| Hall Sensor          |                                            | ❌    |
| Temperature Sensor   |                                            | ❌    |
| Battery              |                                            | ❌    |
| USB Host Mode        |                                            | ❌    |
| USB Device Mode      |                                            | ❔    |
| USB Power Delivery   |                                            | ❌    |
| Charging             |                                            | ❌    |
| WLAN                 |                                            | ❌    |
| CPU                  |                                            | ✅    |
| Touchscreen          |                                            | ❌    |
| Bluetooth            |                                            | ❌    |
| GPS                  |                                            | ❌    |
| Speakers             |                                            | ❌    |
| 3.5mm Audio Jack     |                                            | ❌    |
| Microphone           |                                            | ❌    |
| GPU                  |                                            | ❌    |
| Camera               |                                            | ❌    |
| Mobile Data          |                                            | ❌    |
| Display              |                                            | ✅    |
| Vibration            |                                            | ❌    |

</td></tr>
</table>

</details>

---

</details>

<details>
<summary><b><strong>Snapdragon 636 Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

<details>
<summary><b><strong>Xiaomi Devices</strong></b></summary>

## Xiaomi Mi Max 3

<img align="right" src="Resources/Pictures/Xiaomi-Mi-Max-3.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** nitrogen

**Contributors:** [Robotix](https://github.com/Robotix22/), [Aistop](https://github.com/AistopGit/)

### UEFI Status

| Feature            | Description | State |
|:-------------------|:------------|:-----:|
| Display            |             | ✅    |
| Internal Storage   |             | ✅    |
| Side Buttons       |             | ✅    |
| USB Host Mode      |             | ❌    |
| USB Device Mode    |             | ✅    |
| USB Power Delivery |             | ❌    |
| Mass Storage       |             | ✅    |
| SD Card            |             | ✅    |
| Windows Boot       |             | ✅    |
| Linux Boot         |             | ✅    |

### OS Status

<table>
<tr><th>Windows</th><th>Linux</th></tr>
<tr><td>

> [!IMPORTANT]
> Needs [Windows Drivers](https://github.com/AistopGit/windows_oem_xiaomi_nitrogen).

| Feature              | Description                                | State |
|:---------------------|:-------------------------------------------|:-----:|
| Internal Storage     |                                            | ✅    |
| SD Card              |                                            | ❌    |
| Side Buttons         |                                            | ❌    |
| Proximity Sensor     |                                            | ❌    |
| Light Sensor         |                                            | ❌    |
| Accelerometer Sensor |                                            | ❌    |
| Compass Sensor       |                                            | ❌    |
| Gyroscope Sensor     |                                            | ❌    |
| Fingerprint Sensor   |                                            | ❌    |
| Hall Sensor          |                                            | ❌    |
| Temperature Sensor   |                                            | ❌    |
| Battery              |                                            | ❌    |
| USB Host Mode        |                                            | ❌    |
| USB Device Mode      |                                            | ❔     |
| USB Power Delivery   |                                            | ❌    |
| Charging             |                                            | ❌    |
| WLAN                 |                                            | ❌    |
| CPU                  |                                            | ✅    |
| Touchscreen          | Only Goodix GT9xx is supported             | ✅    |
| Bluetooth            |                                            | ❌    |
| GPS                  |                                            | ❌    |
| Speakers             |                                            | ❌    |
| 3.5mm Audio Jack     |                                            | ❌    |
| Microphone           |                                            | ❌    |
| GPU                  |                                            | ❌    |
| Camera               |                                            | ❌    |
| Mobile Data          |                                            | ❌    |
| Display              |                                            | ✅    |
| Vibration            |                                            | ❌    |

</td><td>

| Feature              | Description                       | State |
|:---------------------|:----------------------------------|:-----:|
| Internal Storage     |                                   | ❌    |
| SD Card              |                                   | ❌    |
| Side Buttons         |                                   | ❌    |
| Proximity Sensor     |                                   | ❌    |
| Light Sensor         |                                   | ❌    |
| Accelerometer Sensor |                                   | ❌    |
| Compass Sensor       |                                   | ❌    |
| Gyroscope Sensor     |                                   | ❌    |
| Fingerprint Sensor   |                                   | ❌    |
| Hall Sensor          |                                   | ❌    |
| Temperature Sensor   |                                   | ❌    |
| Battery              |                                   | ❌    |
| USB Host Mode        |                                   | ❌    |
| USB Device Mode      |                                   | ❔    |
| USB Power Delivery   |                                   | ❌    |
| Charging             |                                   | ❌    |
| WLAN                 |                                   | ❌    |
| CPU                  |                                   | ✅    |
| Touchscreen          |                                   | ❌    |
| Bluetooth            |                                   | ❌    |
| GPS                  |                                   | ❌    |
| Speakers             |                                   | ❌    |
| 3.5mm Audio Jack     |                                   | ❌    |
| Microphone           |                                   | ❌    |
| GPU                  |                                   | ❌    |
| Camera               |                                   | ❌    |
| Mobile Data          |                                   | ❌    |
| Display              |                                   | ✅    |
| Vibration            |                                   | ❌    |

</td></tr>
</table>

</details>

</details>

</details>

---

<details>
<summary><b><strong>Tegra Devices</strong></b></summary>

<br>

<details>
<summary><b><strong>Tegra X1/X1+ Devices</strong></b></summary>

<br>

<table>
<tr><td>

> [!IMPORTANT]
> Only 23H2 Windows Builds and Lower are able to Boot.

</td></tr>
</table>

<details>
<summary><b><strong>Nintendo Devices</strong></b></summary>

## Nintendo Switch / Lite / OLED

<img align="right" src="Resources/Pictures/Nintendo-Switch.png" width="500" alt="Preview">

**State:** Inactive <br>
**Codename:** nx <br>
**Models:** 4

**Contributors:** [Robotix](https://github.com/Robotix22/)

### UEFI Status

| Feature            | Description       | State |
|:-------------------|:------------------|:-----:|
| Display            | Wrong Orientation | ⚠️    |
| Internal Storage   |                   | ❌    |
| Joy Cons           |                   | ❌    |
| Side Buttons       |                   | ❌    |
| USB Host Mode      |                   | ❌    |
| USB Device Mode    |                   | ❌    |
| USB Power Delivery |                   | ❌    |
| SD Card            |                   | ❌    |
| Windows Boot       |                   | ❌    |
| Linux Boot         |                   | ❌    |

</details>

---

</details>

</details>
