## mqdb50q_db_40 – nRF52840 Bluetooth Mesh Vendor Demo

This project targets an nRF52840 development board based on the Raytac MDBT50Q-DB-40 module (`mqdb50q_db_40`).  
It is built on **nRF Connect SDK (NCS)** and is intended to be developed and debugged with **VS Code** and the **nRF Connect for VS Code** extension.

The firmware demonstrates:

- **Custom Bluetooth Mesh vendor model** (client/server) that you provision using the **nRF Mesh** mobile app.
- **Optional UART–Mesh bridge**, using a simple binary protocol.
- **Optional I²C master/slave** and **SPI slave** peripherals for external sensors/MCUs.

All high‑level behaviour is configured in `src/configuration.h`.

---

## 1. Project structure (high level)

- **`src/main.c`**  
  Application entry point. Initializes peripherals and (when enabled) the Bluetooth Mesh stack.

- **`src/configuration.h`**  
  Compile‑time configuration for device, BLE, UART, I²C, and demo SPI behaviour.

- **`src/bluetooth/`**
  - `models/mesh_vendor_model_cli.*` – Vendor **client** model implementation.
  - `models/mesh_vendor_model_srv.*` – Vendor **server** model implementation.
  - `models/mesh_sensor_model.*` – Example of the standard Bluetooth Mesh Sensor Client.
  - `models/mesh_vendor_common.h` – Common vendor model definitions (company ID, model ID, opcodes).
  - `model_client_data.*`, `model_server_data.*` – Simple “register map” style data buffers used by the models.

- **`src/peripheral/`**
  - `uart1.*` – Asynchronous UART1 driver and UART packet parsing.
  - `i2c1_master.*`, `i2c1_slave.*` – I²C master (TWIM) and slave (TWIS) examples.
  - `spi2.*` – SPI2 slave example.
  - `led.*`, `gpio.*`, `helper.*` – Board helper functions.

- **`src/threads/gn_threads.*`**  
  Extra Zephyr threads for background tasks (e.g. periodically dumping client data).

---

## 2. Build and flash with nRF Connect SDK + VS Code

### 2.1. Prerequisites

- nRF Connect SDK installed (via the **nRF Connect for Desktop** Toolchain Manager).
- VS Code with the **nRF Connect for VS Code** extension.
- An nRF52840 board based on **Raytac MDBT50Q-DB-40** (or equivalent custom board definition).
- USB connection and a J-Link or on‑board programmer/debugger.

### 2.2. Open the project in VS Code

1. Start **VS Code**.
2. Use **File → Open Folder…** and select the project root:
   - `nrf_mqdb50q_db_40/`
3. Open the **nRF Connect** view (left side activity bar).
4. Under **Applications**, choose **Add existing application**, and point it to this folder.

### 2.3. Create a build configuration

1. In the nRF Connect view, click **Create build configuration** for this application.
2. Choose your board:
   - Use the board definition that matches this hardware, for example  
     **`raytac_mdbt50q_db_40_nrf52840`** or your custom alias for the MDBT50Q‑DB‑40.
3. Keep **`prj.conf`** as the default configuration file.
4. Click **Build**.

If the build succeeds, you get an `.elf`/`.hex` image in the `build/` directory (VS Code shows it in the nRF Connect view).

### 2.4. Flashing

1. Connect the board via USB.
2. In the nRF Connect view, select the build configuration.
3. Click **Flash** to program the board.
4. Use **Attach debugger** or a serial terminal (UART or RTT) to view log output.

---

## 3. Configuration (`src/configuration.h`)

`configuration.h` provides compile‑time switches that control how the firmware behaves.

### 3.1. Device and BLE modes

- **Device mode**

  ```c
  #define CONFIG_MODE_DEVICE DEVICE_SENSOR   // or DEVICE_SWITCH
  ```

  This flag is reserved for application‑level behaviour (e.g. sensor node vs. switch node).  
  You can use it inside your own code paths to differentiate the role of a given firmware image.

- **BLE mode (mesh client vs server)**

  ```c
  #define CONFIG_MODE_BLE BLE_MODE_CLIENT   // or BLE_MODE_SERVER
  ```

  - `BLE_MODE_CLIENT`  
    - The node runs the **vendor client model**.  
    - It can **publish GET/SET vendor messages** to one or more vendor servers.  
    - Buttons and/or UART can trigger outgoing mesh messages.

  - `BLE_MODE_SERVER`  
    - The node runs the **vendor server model**.  
    - It receives GET/SET from a client and responds with STATUS messages.  
    - Data is stored in a simple in‑RAM register map (`model_server_data.*`).

  In `main.c`, the BLE stack is intended to be enabled like this:

  ```c
  #if CONFIG_MODE_BLE == BLE_MODE_CLIENT
  bt_enable(bt_ready_by_vendor_cli);
  #elif CONFIG_MODE_BLE == BLE_MODE_SERVER
  bt_enable(bt_ready_by_vendor_srv);
  #endif
  ```

  Make sure these calls are **uncommented** in `main.c` when you want to run the mesh example
  (and comment out the pure SPI‑demo loop if you don’t need it).

### 3.2. UART1 enable

```c
#define CONFIG_UART1_ENABLE ON   // or OFF
```

- When `ON`, `uart1_init()` sets up UART1 in **asynchronous DMA mode** and starts a dedicated RX thread.
- Incoming UART packets are parsed and either:
  - Forwarded into the mesh as vendor GET/SET messages (client mode), or
  - Written into the server register buffer (server mode).

### 3.3. I²C mode

```c
#define CONFIG_MODE_I2C I2C_SLAVE   // or I2C_MASTER
```

- `I2C_MASTER` → `i2c1_master.c` uses **TWIM** to communicate with external I²C slaves.  
  Received data is queued and printed by a consumer thread.
- `I2C_SLAVE` → `i2c1_slave.c` uses **TWIS** so this board behaves as an I²C slave device, echoing
  and logging data from an external master.

Make sure only one of these roles is enabled at a time, as both share the same I²C hardware instance.

### 3.4. Main loop and SPI demo

- **Main task sleep**

  ```c
  #define MAIN_TASK_SLEEP_TIME_MS 3000
  ```

  Used as a base delay for main‑loop style tasks.

- **SPI test flag**

  ```c
  #define TEST_SPI_FUNC 1
  ```

  `main.c` includes an SPI2 slave example that continuously performs `spi_transceive()` with a master
  (for example, an ESP32) and prints RX data.  
  If you want to focus on Bluetooth Mesh only, you can comment out the SPI demo code.

---

## 4. Bluetooth Mesh behaviour

### 4.1. Vendor model overview

The project uses a **vendor model** identified by:

- **Company ID**: `VENDOR_COMPANY_ID` (set in `mesh_vendor_common.h`)
- **Model ID**: `VENDOR_MODEL_ID`

Vendor opcodes:

- `VENDOR_OPCODE_SET` – Write data to the server.
- `VENDOR_OPCODE_GET` – Request data from the server.
- `VENDOR_OPCODE_STATUS` – Server’s reply to a SET/GET.

The payload layout inside these messages is application‑defined. In this project it is aligned with
the UART frame format (see section 5).

#### Client node

Implemented in `mesh_vendor_model_cli.c`:

- Publishes vendor messages from:
  - **Buttons** (via `dk_buttons_and_leds`).
  - Periodic timers (optional, commented in code).
  - UART packets that are converted into vendor GET/SET.
- Receives STATUS messages from the server, decodes them, and writes the data into the
  client buffer (`model_client_data.*`).

#### Server node

Implemented in `mesh_vendor_model_srv.c`:

- Handles incoming vendor GET/SET:
  - **SET** → writes data into the server buffer (`srv_write_bytes()`).
  - **GET** → reads data from the server buffer (`srv_read_bytes()`).
- Replies with a STATUS message that contains the same payload it received (so the client
  can verify what the server saw/wrote).

---

## 5. UART protocol and Mesh bridge

When `CONFIG_UART1_ENABLE` is `ON`, `uart1.c` implements an asynchronous RX pipeline and a
simple binary protocol.

### 5.1. Frame format

A single UART frame has the following layout (indices are byte positions):

- **[0] `client`** – Logical client ID (0…`MAX_PORTS-1`). On the mesh client, this selects which
  element/model instance to use; on the server, it can be used for routing.
- **[1] `op`** – Operation:
  - `0` → GET
  - `1` → SET
- **[2] `start_reg`** – Start register index inside the server/client data buffer.
- **[3] `data_len`** – Number of data bytes.
- **[4..(4+data_len-1)] `data[]`** – Payload bytes.
- **[last-2, last-1] `crc16`** – CRC‑16 over all previous bytes.

`uart_parse_packet()` validates the CRC and fills a `UART_MSG_t` structure.  
`uart_build_packet()` does the reverse: builds a frame and appends a CRC.

### 5.2. Bridge behaviour

- **In BLE client mode**
  - Valid UART frames are forwarded into the mesh:
    - `op == GET` → vendor GET message.
    - `op == SET` → vendor SET message.
  - The **client ID** selects which vendor model element is used on the client.

- **In BLE server mode**
  - Valid UART frames are interpreted as local data writes:
    - `srv_write_bytes(start_reg, data, data_len)` stores the data in the server buffer.
  - Mesh GET/SET operations from a remote client also read/write the same buffer, so UART and Mesh
    see a consistent register map.

This design allows you to connect an external MCU (for example, an ESP32) on UART, and use it as a
controller that talks to remote mesh nodes via the vendor model without having to implement the mesh
stack on the external MCU.

---

## 6. Provisioning with the nRF Mesh mobile app

The project relies on the standard **nRF Mesh** mobile application (Android/iOS) for provisioning
and configuration.

### 6.1. Prepare the nodes

1. Program one board with firmware built as **vendor client**:
   - `CONFIG_MODE_BLE = BLE_MODE_CLIENT`
2. Program one or more boards with firmware built as **vendor server**:
   - `CONFIG_MODE_BLE = BLE_MODE_SERVER`
3. Make sure you have commented/disabled any conflicting demo code in `main.c`
   (e.g. standalone SPI test) and enabled the BLE initialization.

### 6.2. Provisioning steps

On the **nRF Mesh** app:

1. Open the app and make sure Bluetooth is on.
2. Tap **Add Node** (or the `+` icon) to start scanning.
3. Power the board; it should appear as an unprovisioned device (UUID comes from `bt_mesh_dk_prov_init()`).
4. Select the device and follow the provisioning wizard:
   - Create or select a **network key** and **application key**.
   - Keep default security settings unless you have special requirements.
5. After provisioning, the node appears in the app’s node list.
6. Repeat for all client and server nodes you want in the same mesh network.

### 6.3. Binding and addressing

For each node in the app:

1. Open the node, then its **Composition Data** → **Elements**.
2. Locate the **vendor model** (Company ID = your `VENDOR_COMPANY_ID`, Model ID = `VENDOR_MODEL_ID`).
3. **Bind the same application key** to the vendor model on both client and server nodes.
4. Configure addressing:
   - On the **server**:
     - Add a **subscription address** (either its own unicast address or a group address).
   - On the **client**:
     - Set the **publish address** of the vendor model to the server’s unicast address or the
       same group address used by the server.
5. Optionally set a **publication period** if you want periodic (timer‑based) messages;
   otherwise, messages are sent only when triggered (e.g. by button press or UART command).

Once keys and addresses are set, the client can send GET/SET vendor messages to the server,
and the server replies with STATUS messages. You will see the traffic in the app’s log view
and in the board’s UART/RTT logs.

---

## 7. Typical usage scenarios

### 7.1. Simple two‑node mesh (no external MCU)

1. Build and flash:
   - Node A as **client**.
   - Node B as **server**.
2. Provision both nodes with the nRF Mesh app and configure vendor model publish/subscribe.
3. Use the physical buttons on the client board:
   - Button 1 → sends a vendor GET with random payload.
   - Button 2 → sends a vendor SET with random payload.
4. Observe:
   - LEDs blink on client and server when messages are sent/received.
   - Logs show GET/SET/STATUS payloads.

### 7.2. UART–Mesh gateway

1. Enable UART1 and BLE client mode in `configuration.h`:

   ```c
   #define CONFIG_UART1_ENABLE ON
   #define CONFIG_MODE_BLE     BLE_MODE_CLIENT
   ```

2. Connect an external MCU or PC to UART1.
3. Send properly formatted UART frames (see section 5.1).  
   The board forwards them into the mesh as vendor GET/SET messages.
4. Use the server firmware on remote nodes to store or read register data via the mesh.

### 7.3. Using I²C or SPI along with Mesh

You can also enable I²C master/slave or SPI2 slave to attach external sensors or controllers
and then use the vendor model to transport their data across the mesh.  
The provided drivers (`i2c1_master.*`, `i2c1_slave.*`, `spi2.*`) include example threads that log
incoming traffic, which you can adapt to your application.

---

## 8. Notes and tips

- Check `prj.conf` for Bluetooth Mesh and logging configuration (attention timers, provisioning
  behaviour, etc.).
- If provisioning information is stored in **settings**, a previously provisioned node will not
  re‑enter provisioning mode automatically. Erase the flash or clear settings if you need to
  re‑provision.
- The vendor model uses relatively small publish buffers (64 bytes). Keep payloads within this limit.
- When modifying `configuration.h`, always clean and rebuild the project to ensure all flags take
  effect.

