# Parking Sensor

A flat sensor that you can print and build yourself. It sits on the kerb or wheel stop at the head of a parking bay and tells you whether the bay is taken or free. It feels the steel of the car above it, so it takes no pictures and needs no wires in the ground.

It is meant for car parks of offices, malls, hospitals, hotels, housing societies, campuses, factories, railway stations and cities.

![Seen from above: three parked cars, each with a sensor on its wheel stop, and what to keep away from](docs/images/where_it_goes.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

> [!CAUTION]
> - **Never let it move a gate, a barrier or a bollard.** It can miss a car, and it does not notice people at all.
> - **It is information, not protection.** News takes 10 seconds or more to arrive and can fail to arrive. Do not use it to protect machines, for an emergency stop or as a certified alarm.
> - **Not where vapour or gas can catch fire,** such as beside fuel pumps, gas filling points or tank covers. It is not made for explosive areas.
> - **Not where wheels pass.** There is a lithium battery inside. A car wheel that strays onto it once is covered by a calculation only, and lorries and buses are not covered at all.

## What it does

- **Tells you when a bay is taken and when it is free again,** after about 10 seconds, so a car that only turns there does not count.
- **Counts the cars** that have used the bay.
- **Remembers the empty bay,** also when its battery is changed while a car stands above it.
- **Works in the dark, in rain and in basements,** as far as the radio reaches.
- **Runs about a year on one charge,** by our [calculation](#battery). It has no solar panel, because the car would shade it and a wheel could crush it.
- **Checks itself,** and says so when its magnetic sensor fails.
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  C[Car in the bay] -. bends the Earth's magnetic field .-> S[Parking sensor on the wheel stop]
  S -- LoRa --> R[Receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it notices a car](#how-it-notices-a-car) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Putting it together](#putting-it-together) · [Fitting it in the bay](#fitting-it-in-the-bay) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery) · [Limits](#limits) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the parking sensor on a kerb, with the cover cut open: circuit board, radio, magnetic sensor and battery lie side by side](docs/images/cutaway.png)

![Exploded view of the parking sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and your sensor board may look different. The antenna and the seal are not drawn.

The case is 124 × 114 mm and 36 mm high. Its sides slope, so that shoes, brooms and a stray wheel ride over it. The cover is solid, with 10 mm of roof over the electronics and more over the battery, which has 3 mm of room to swell.

## How it notices a car

A car is more than a tonne of steel, which bends the Earth's magnetic field around it. The sensor knows the field of the empty bay, looks at it every 2 seconds, and says "taken" when it differs by more than a limit in five looks in a row. It says "free" when the difference is below 60% of the limit. Slow changes over the day are followed, but never further than 40% of the limit from the empty bay that you set. A car that is parked for weeks therefore stays "taken".

Our computer test uses the strength that [a study from 1978](https://scholarsmine.mst.edu/ele_comeng_facwork/4942/) found for a typical American car (200 A·m²), split over engine, middle and rear. It gives:

| What stands where | Change |
|---|---|
| Front axle right above the sensor | about 1,600 mG |
| Car at the wheel stop, nose in | about 500 mG |
| Car at the wheel stop, backed in | about 550 mG |
| Car that stops half a metre too early | about 120 mG |
| Car that stops a metre too early | about 40 mG, **not noticed** at the first setting |
| Cars in both next bays, 2.5 m wide | about 13 mG |
| Cars in both next bays, 2.2 m wide | about 19 mG |

The Earth's field is about 250 to 650 mG (milligauss). **These are calculated. No real car has been measured,** and cars differ a lot. The limits are:

| `sensitivity` | 1 | 2 | 3 | 4 | 5 | **6, the first** | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| "Taken" from (mG) | 200 | 160 | 125 | 100 | 80 | **65** | 50 | 40 | 30 | 22 |

## Parts and cost

About **₹2,960** for one hand-wired sensor, before delivery. Prices were seen in search results for Indian shops in December 2026, and those marked "est." are our estimates. We have not opened every shop page, so check price, size and stock before you order. The receiver is separate and costs about ₹3,100. One receiver serves up to 64 sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MMC5983MA magnetic sensor board with I2C, up to 26 × 26 mm ([Robocraze](https://robocraze.com/products/7semi-mmc5983ma-3-axis-mini-magnetometer-sensor-breakout-module), few in stock) | 459 |
| LiPo cell 103450, 3.7 V 1800 mAh, **with protection board, at most 51 mm long over everything** ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 39 |
| About 350 g of ASA filament | 350 (est.) |
| Four M6 × 20 mm countersunk screws, stainless A4, and four M6 anchors for concrete with an inside thread | 150 (est.) |
| Four M3 × 10 mm countersunk stainless screws, four M3 brass inserts for a 4 mm hole, 0.4 m of 2 mm silicone cord, foam tape, thin wire | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm, and those over 51 mm do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less. Fill the space that is left with soft foam, so that the cell cannot slide.

The sensor chip has to be an **MMC5983MA**. Boards with an HMC5883L, QMC5883L or MMC5603 look alike but need another program.

## Printing

> [!TIP]
> Measure the battery cell, the sensor board and your brass inserts before you print, because sellers do not state every size. The cell's place is 34.6 × 51.6 mm. **Never press a cell that is too large into it.**

Print in ASA, which stands the sun, with a 0.4 mm nozzle and 0.2 mm layers. PLA softens in the sun. Do not use filament with metal or carbon in it.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls, infill | Weight |
|---|---|---|---|
| `cover_print_upside_down` | 1 | 6, **100%** (solid) | about 257 g |
| `base_plate` | 1 | 6, **100%** (solid) | about 74 g |

The files already lie the right way up: the cover prints on its flat top. By our check nothing needs supports. The strength below is for solid parts only, so do not lower the infill. Large solid ASA parts like to lift at the corners, so use a closed printer and a brim.

[`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) has both parts. [`parking_sensor.step`](hardware/parking_sensor.step) is for changing them in a CAD program.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

**First cut pin D0.** Before the XIAO and the radio board are joined, cut the XIAO's D0 pin flush with its black strip. It is the first pin on the left with the USB socket at the top. The radio board has a resistor and a button on that pin. This sensor does not use D0, but with the cut it stays free, and all our sensors are built the same way. Then check with a meter, with no battery and no USB: there must not be about 10 kΩ between D0 and 3V3.

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Sensor board VCC (or 3V3, VDD) | XIAO 3V3, **not 5V** |
| Sensor board GND | GND |
| Sensor board SCL | D6 |
| Sensor board SDA | D7 |

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

- **Take off the sensor board's light.** Many boards have a power LED, which takes 1 mA or more day and night and would empty the battery in some weeks. Remove it or its resistor, or cut the jumper that is made for it.
- **The board needs its own pull-up resistors** on SCL and SDA. Most have them. Our circuit board below brings its own.

## Circuit board

The pictures of the board are [at the top of this page](#parking-sensor).

The board replaces the wiring. The radio boards are the same bought ones, and the program does not change. The magnetic sensor stays on its own bought board beside it. The radio boards are simplified in the pictures.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/parking_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring:** a transistor keeps a reversed battery away from the XIAO, two 10 kΩ resistors hold up SCL and SDA in case the sensor board has none, and capacitors steady the supply. D0 is not joined to the radio board, so no pin has to be cut.

**Files,** in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `parking_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb`, `lib` | Editing in KiCad 9 |
| [`fabrication/parking_sensor_gerbers.zip`](hardware/pcb/fabrication/parking_sensor_gerbers.zip) | The board maker: 2 layers, 1.6 mm, lead-free finish |
| [`parking_sensor_parts_list.csv`](hardware/pcb/fabrication/parking_sensor_parts_list.csv), `parking_sensor_placement.csv` | Assembly. Shop part numbers are left empty, so fill them in and look at each part's direction in the maker's preview |
| [`parking_sensor_schematic.pdf`](hardware/pcb/fabrication/parking_sensor_schematic.pdf), [`parking_sensor_assembly_drawing.pdf`](hardware/pcb/fabrication/parking_sensor_assembly_drawing.pdf) | Building and reviewing |
| `board.py`, `fit.json` | The short description that the board was made from, and the check that it fits the case |

**The plugs:**

| Socket | What goes in |
|---|---|
| BATTERY, JST PH, 2 pins | The battery |
| SENSOR, JST XH, 4 pins | The magnetic sensor board: 3V to VCC, G to GND, CL to SCL, DA to SDA |

**Build it in this order:**

1. Solder the small parts, or have the board maker do it, and then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch neither each other nor another pad, then solder the 14 pins and the two wires.
3. Solder two rows of seven pins for the radio board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut everything on the underside to 2 mm or less. With a meter, check that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Give it power from USB only at first, without the battery, and load the program.
6. Lay it on 2.5 mm thick foam tape that does not conduct, in the free corner of the base plate, with the XIAO's USB socket at the edge.

The height of the radio kit's sockets is our estimate, so measure a kit before you order boards.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/parking_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

To try the magnetic sensor by itself, load [`firmware/field_meter`](firmware/field_meter) first and open the Serial Monitor. It shows how far the field is from the empty one, in milligauss.

## Putting it together

First load the firmware and try everything on the table. **Finish all the soldering before the battery goes into the case.** If you have to change the plug on the battery, cut and join one wire at a time, so that the two never touch.

1. Press the four brass inserts into the cover's underside with a soldering iron, flush or slightly deeper. Let them cool.
2. Press 2 mm silicone cord into the cover's groove, with its ends cut square and glued together with neutral-cure silicone.
3. Stick the magnetic sensor board flat between its two low fences with foam tape. It must not be able to move.
4. Stick down the circuit board, or the two joined radio boards, in the free corner beside it. The USB socket faces the free edge.
5. Stick the antenna under the cover's roof, in the room of the sensor board, away from the battery. Coat the solder joints with neutral-cure silicone, but keep the USB socket free.
6. Lay the battery in its fence with thin foam tape, its wires at the open corner. Nothing sharp may touch it.
7. **Check the battery's plus and minus with a meter before you plug it in.** They must match the board, because JST plugs are sold with either wire order, and the wrong one can destroy the board or start a fire.
8. Put on the cover without pinching a wire, and drive in the four M3 screws from below, evenly and not hard.

## Fitting it in the bay

1. **Ask the owner of the place** and tell the people who park there what it does. It is not for watching anybody secretly.
2. **Choose the kerb or concrete wheel stop at the head of the bay,** in the middle between the wheels, under the engine of a parked car. It must stand firm: a stop that shifts or tips looks like a car. The car's lowest part must clear the stop and 36 mm more.
3. **Keep 1 m or more from** gates, barriers, steel bins, trolleys, power cables in the ground and car chargers. Do not put it on a walkway, where people can trip over it, and mark it so that it is seen at night.
4. **Try it first.** With `field_meter` loaded and a laptop on a long USB cable, lay the open sensor where it should go and learn the empty field. Let cars park in this bay and then only in the next ones. You want at least 100 mG with the bay's own car and under 30 mG with the others. Also check that its reports arrive with a car above it: steel overhead weakens the radio.
5. **Mark the four holes** through the case. They are 101 × 91 mm apart. Before you drill, make sure that no cable or pipe runs there. Wear eye and dust protection.
6. **Set four M6 anchors** with an inside thread, flush with the concrete, in the hole size and depth that their maker states. The screws reach about 8.5 mm into them. Check the maker's smallest distance to the edge: a narrow wheel stop can split, and resin anchors often need less room than anchors that spread. Tarmac and paving stones do not hold these anchors.
7. **Screw it down** with the four M6 × 20 mm screws until the plate lies flat, and no harder. The printed parts creep under a hard pull.

Look at it now and then. **If a wheel has stood on it, or it is cracked, dented or bulging, take it away at once.** Do not open or charge it indoors. Keep it outside, away from anything that burns, and hand the battery in at a battery collection point.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. Each sensor has its own card there. Open the card's settings to give it the number of its bay.

**Show it the empty bay.** A new sensor sends no `vehicle` at all, because it cannot know what an empty bay looks like. When it is screwed down and the bay is empty:

1. Change `zero_again` from 0 to 1 on the web page. The sensor fetches it with its next report. A new sensor reports every 5 minutes.
2. Keep cars, tools and yourself 2 m away until `vehicle` appears. It needs one minute of stillness.
3. Park a car a few times, and in the next bays too. Change `sensitivity` until it notices every car of its own and no other.

Whenever you have moved the sensor, or taken it off to charge, give `zero_again` a new number, such as 2, while the bay is empty. An hour can pass until a fitted sensor fetches it.

It reports when the bay changes, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `vehicle` | whether the bay is taken. Missing until it has learnt the empty bay, or when the sensor is faulty |
| `count` | how many cars came since the sensor was started |
| `sensor_fault` | whether the magnetic sensor needs checking. The receiver warns when this says yes |
| `battery_mv`, `charging`, `battery_low` | its battery |

At a very busy bay, twelve reports go out in quick succession and after that one every five minutes. The next report always has the latest state and the full count.

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `sensitivity` | 6 | 1 to 10. Higher notices more, also cars in the next bay |
| `zero_again` | 0 | Any new number learns the empty bay again. 0 forgets it |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. A setting sent by radio arrives with the sensor's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. For more than 32 bays this is the better way. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"zero_again": 1}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour, so at a busy bay some reports are late. `count` still has them all.

## Battery

**Expected life: about a year on one charge.** This is a calculation and not a measurement, from about 1,530 usable mAh and a bay with a few to ten changes a day:

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.8 |
| The magnetic sensor, a look every 2 seconds | 0.4 |
| Sleeping | 0.3 |
| The XIAO, awake to read it | 0.25 (est.) |
| 24 hourly reports | 0.25 |
| Changes of the bay | 0.2 to 0.4 |
| **Together** | **about 3.2 to 3.4** |

Sums like these tend to be hopeful, and heat, a busy bay and a weak radio link shorten the life. Below 3.55 V the receiver says that the battery is low. Below 3.3 V the sensor stops until it is charged.

**To charge it,** loosen the four ground screws, take the whole sensor indoors and let it cool and dry. Take off the cover with its four M3 screws, and connect a USB-C cable and any USB charger to the XIAO. A full charge can take a day or more, because the XIAO charges slowly. For many bays, keep one charged spare sensor or cell and swap it. Then close the case carefully, with the seal in its groove.

> [!WARNING]
> - Do not use or charge a swollen, dented, wet or unprotected cell, or one that a wheel has stood on.
> - Charge it on something that does not burn, while somebody is there, and never on site or while it is hot.
> - **Heat:** in full summer sun, measure the temperature inside the case before you leave it there for good. Lithium cells usually must not get hotter than 60 °C, and hot tarmac makes it worse. A shaded or covered car park is the better place.

## Limits

- **It notices steel, not cars.** A steel trolley or a motorcycle close to it can count, and a motorcycle further away is missed. A car with an aluminium body, or one that stops short, can be missed. A strong magnet can fool it.
- **It believes what you show it.** If a car stands there while you set `zero_again`, the empty bay will say "taken" or the car will not be seen. Do it again with the bay empty.
- **Radio.** The antenna lies near the ground with a car above it, which costs much of the range. Test it at every bay, above all in a basement.
- **No receiver, no message.** Messages need the receiver, its power and your internet.
- **Water.** The case has a seal, but it has not been tested. It is not for places that flood, and not for pressure washers.
- **Strength is only a computer simulation, not a physical test.** It was done for the cover, as solid ASA prints. The goal was twice the strength it needs:

  | Load on the cover | Strength against need | Goal of 2 |
  |---|---|---|
  | Car wheel on the top for a moment, 5,000 N (about 500 kg), at 60 °C | 2.9 | met |
  | The same wheel at the end over the circuit board | 2.2 | met |
  | Wheel that rolls up the side, 5,000 N down and 1,000 N sideways | 2.15 | met |
  | Somebody pulls it up with 500 N | 3.75 | met |
  | Car wheel that **stands** on it for 8 hours at 40 °C | 1.67 | **missed** |
  | Thin heel with 1,000 N on a spot of 7 mm | 1.44 | **missed** |

  A stiletto heel meets the goal up to about 70 kg of body weight. For the wheel on the side we assumed that friction on the concrete takes part of the sideways push. The base plate, seal, screws, anchors and concrete were not simulated, and a poor print is weaker. The sensor sits off the wheels' way for these reasons. Lorries and buses will break it.
- **Trip hazard.** It stands 36 mm above the ground.
- **Privacy.** It shows when a bay is used, and with a bay that belongs to one person it shows when that person comes and goes. Tell people, and keep the data no longer than you need it. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the parking sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 235 x 170 x 90 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** everything with a real car: how much small, large and electric cars change the field, at which wheel stops, and cars in the next bays. Also the print, the wiring, the radio range under a car, the battery life, water, summer heat, wheels, and drift of the sensor over the seasons.

**What to improve**

- Record the field of many cars and motorcycles in real bays, also in the next ones, and set the limits from that.
- A second kind of sensor, such as radar or ultrasound, to confirm a car. One magnetic sensor alone can mix up narrow bays.
- A moulded, glass-filled case, potted with resin, that carries lorries and lies flush in the ground.
- A lithium thionyl chloride cell that cannot be charged but stands heat and lasts for years, in place of the lithium polymer cell. The hot road surface is the weak point of this design.
- A chip that wakes the processor by itself when the field changes, in place of looking every 2 seconds.
- One circuit board with its own certified radio module and magnetic sensor, and an antenna made for lying near the ground.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Setting the empty bay from a phone over Bluetooth, software updates by radio, and a display with the number of free bays.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Water and dust | IEC 60529 for the IP rating, IP67 or better |
| Knocks | IEC 62262 for the IK rating, and the road owner's rules for wheel loads |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Personal data | India's Digital Personal Data Protection Act, and GDPR in Europe |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/parking_sensor`](firmware/parking_sensor) | The program. `bay_watch.h` decides whether the bay is taken, `mmc5983.h` reads the magnetic sensor, and `report_pace.h` holds back a busy bay. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`firmware/field_meter`](firmware/field_meter) | A small tool that shows the magnetic change over USB |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` parks pretend cars above a pretend sensor chip |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
