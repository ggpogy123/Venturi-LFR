---
title: "LFR"
github: "https://github.com/ggpogy123/Venturi-LFR"
description: "A high speed competition line follower and maze solver using a custom 4 layer pcb. It uses an esp32, a curved 16 channel ir wing and a 34mm suction fan duct. Made this as i was very fascinated with lfrs and wanted to make a medium level bot for college level competitions. I will make a v2 real soon with even better components and design."
created_at: "2026-12-25"
total_time: "30h 30m"
---

# December 25, 2026: Researched parts, pcb fabrication and sourcing
<!-- fabricate:entry 7740 -->

i spent time researching the parts and pcb fabrication options for Venturi (my line follower and maze solver) to make sure everything fits under the tier 2 grant and reaches before the jan 31 deadline.

---


For the main parts i decided to go with an esp32-s3 (so i can tune it wirelessly from my phone between runs), 2x pololu 30:1 motors with encoders for good speed and torque on sharp 90 degree turns, and a small brushless motor with an esc for the suction fan in the middle of the bot. I also looked up bare chips on jlcpcb for the motor drivers, imu, voltage regulators and a 16 channel mux so the board doesnt use any breakout modules.

---

Then i compared pcb fabs (Took wayyyy too much time in this as i wanted to have the least customs related issues) in india and abroad because i dont have a hot air gun or hot plate to hand solder the smd components. Indian shops like lioncircuits were way too expensive for 4 layer boards, and pcb power and robu took 15-20 working days which is too slow for the deadline. So i decided to split it into 2 boards on jlcpcb instead, a 4 layer mainboard with single sided pcba (so jlcpcb solders all the small chips) and a simple 2 layer bare pcb for the front sensor wing where i can hand solder the 16 ir sensors myself. Going with ups express shipping keeps the delivery fast and also cuts down the overall cost.

---


For the rest of the parts i compared fab.to.lab, robu.in and electronicscomp and grouped items by store to keep costs low (motors and encoders from fab.to.lab, suction fan and sensors from robu, and the lipo battery, charger and wheels from electronicscomp). The total comes out to around $160-$192 which stays comfortably under the limit. I will finalize the exact bom and pinout next.
![](https://fabricate.hackclub-assets.com/a4e879fcb2875841be94e81504549f20dcd1b3389f970957026daa26a5a6aaa5/image-png/image.png)
![](https://fabricate.hackclub-assets.com/4bacde8ebeb5b31ffc113a07ed76436e8e17607de7efd135f2bdc302608f34f4/image-png/image.png)
![](https://fabricate.hackclub-assets.com/395925597fb3a160f3c7a9d2fc3bdf6adba095b27471af0be520c60b7f85031d/image-png/image.png)

**Total time spent: 3h 12m**

# December 25, 2026 (entry 2): Finalized the BOM and made the carts
<!-- fabricate:entry 7749 -->

I finalized the exact bom for Venturi and added all the parts to live carts on fabtolab, robu.in and electronicscomp to verify stock, gst and shipping.

I found the 16 ir sensors on electronicscomp along with the 2 lipo batteries, a b3 charger, wheels and motor brackets so I got free shipping (came out to rs 3085.70 with gst). On robu.in i added the emax 1404 brushless motor, dys 20a esc, 0.96 inch i2c oled, right angle pcb connector, 20 pin ribbon cable, double row headers, 120 ohm resistors and m2 bolts (also made the header strip qty to 2 because robu gave a warning about their rs 10 minimum per item). That came out to rs 3277.40 with free delivery.

On fabtolab i added 2x pololu 30:1 hpcb 6v motors and the top entry magnetic encoder kit (picked top entry so the connector points up toward the mainboard instead of touching the suction duct in the middle). After applying the shipping estimate and 18% gst the total came to rs 6313.35. Converted everything at rs 92.87 per usd and wrote the BOM.csv with an estimated $51.50 for the 2 jlcpcb boards and ups shipping, bringing the full total to around $188. I will start on the kicad schematics next.

![](https://fabricate.hackclub-assets.com/e4721e0aac940ff78f1c304e70f4c77996d534aabacdb6258596e4726efe5a4c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/029abc9ebb50573ae13a52600d6f6ca748d877c0e48b02fe983b97f990ad90a6/image-png/image.png)
![](https://fabricate.hackclub-assets.com/60255ee766b1869878b5398aea2fc7ae0a061bb6509c755245b1e7c6da29dace/image-png/image.png)
![](https://fabricate.hackclub-assets.com/85b1034cf9aaf4a495c932e7ae3c579e73f090588621ddba52731ec8aa9b2e0a/image-png/image.png)

**Total time spent: 2h 6m**

# December 27, 2026: Started the mainboard schematic in kicad
<!-- fabricate:entry 8017 -->

Spent the last 4 hours starting the schematic for the mainboard in kicad. I set up the project on an a3 sheet so i have ample space to add all the components and started with the power system first since everything else depends on it.

As this bot runs on a lipo battery (around 9.9v to 12.6v), i needed to step it down to 5v and then 3.3v for the esp32-s3 and sensors. I used ai to help me read through the datasheets, double check the schematic connections and help me with the resistor and capacitor math so i didnt accidentally mess up anything.

The first thing i wired was the xt30 battery input with a tvs diode (protects against voltage spikes) and a big 220uf capacitor. i also added a battery voltage divider using a 100k and a 22k resistor so the esp32-s3 can read how much battery is left. The calculations are as follows: 

12.6v x (22/122) = 2.27v at full charge

which stays below the 3.3v limit of the chip.

![](https://fabricate.hackclub-assets.com/c9a017759199eba45ac4a763b7111ddffa944e1671b5f37abb0e0a3fa739dbde/image-png/image.png)


For the 5v rail I used a tps54302 buck converter (steps 12v down to 5v). To set its output to 5v, the datasheet formula uses a 0.596v reference with two feedback resistors, so with 100k and 13.7k resistors  it gives 0.596 x (1 + 100/13.7) = 4.95v. i also left its enable pin unconnected with a no connect flag because the datasheet says that pin can only handle 7v max, so wiring it straight to the 12.6v battery would have killed it. An ams1117 regulator is used to drop it down to 3.3v.
![](https://fabricate.hackclub-assets.com/6d25b6693aca55d6fe4127e4f8aabcbc0d88ec348bbd71d90ee9eb792bb25ccf/image-png/image.png)



Next i added the usb-c port with two separate 5.1k resistors on the cc pins (so laptops send 5v power), a tiny esd protection chip for the data lines and a schottky diode between usb 5v and the main 5v rail which lets me power and code the board over usb without power going backwards into my laptop when the battery is plugged in if in case i mess up anytime.
![](https://fabricate.hackclub-assets.com/68808b8b1a15ca333269481459105accede4e42cfb26073243d984e3b29b6e1f/image-png/image.png)



Running kicad erc and checking my connections caught a few dumb mistakes. I had accidentally wired a few capacitors in series instead of parallel, made the big 220uf capacitor backwards and connected the usb diode to ground instead of 5v. I then fixed all of those and got the whole power section to 0 errors.

After that I started placing the esp32-s3 module and wired up its decoupling capacitors, the reset button circuit (10k resistor and 1uf capacitor on the enable pin) and the boot and start buttons. Didnt add resistors on the buttons as they already have inbuilt pullup resistors instead of adding extra parts.

![](https://fabricate.hackclub-assets.com/1b8d2b0672a9497c35d00ce1e016a87215855eac8fccfbfdcc95a611aed4b609/image-png/image.png)

**Total time spent: 4h 12m**

# December 27, 2026 (entry 2): Finished the mainboard and ir wing schematic
<!-- fabricate:entry 8040 -->

Finished wiring the rest of the mainboard schematic and also built the second board (the curved ir sensor wing). Both schematics pass erc with 0 errors and 0 warnings and all the footprints and lcsc part numbers are assigned.

On the mainboard i finished all the esp32-s3 pin labels, the status led and the 4 pin oled header with 4.7k resistors. I decided to skip the buzzer and the mode button as the oled and status led already give me enough info.
![](https://fabricate.hackclub-assets.com/76ea00267524d3ec8a9508a760c0937585013400fb0ca9ae9eb8859fafecfe8c/image-png/image.png)

Next i wired the two at8236 motor drivers (one for left and other for right) and the two 6 pin pololu motor encoder headers. To protect the motors if they stall, the at8236 sets its current limit at 3.3v by a 0.15 ohm resistor. The calculation is as follows:

3.3v / (10x0.15) = 2.2a limit per motor
![](https://fabricate.hackclub-assets.com/6efaf4f7867915921161b1754afb88555ba4ab77971ab647c571d1abbe877b66/image-png/image.png)

I also added the signal header (with a 100 ohm protection resistor) and power pads for the 20a suction fan esc,the icm-42688-p imu over spi (making sure to ground its reserved ground pin from the datasheet).
![](https://fabricate.hackclub-assets.com/360103671195e17a0cdd9d659000579cb621b513c581417c9039b68caf4c54c8/image-png/image.png)

For the 16 ir sensors, i wired the cd74hc4067 16 channel mux on the mainboard so it only takes up 1 analog pin on the esp32-s3. Instead of placing 16 separate 10k pullup resistors, i used four 4-resistor array packs which cut 16 parts down to 4 and saves a bunch of board space. I also added a ao3400a mosfet so the esp32-s3 can pulse the ir leds on and off and wired everything out to a 2x10 pin header.
![](https://fabricate.hackclub-assets.com/cf555f62c4e35c3d32ae9c61ebb1b2a11f683b5b9e39b9c002674945f9450d38/image-png/image.png)
![](https://fabricate.hackclub-assets.com/0544622d8c3833520c996a2b87af98af8045290fdeba0c78397ecb98f8257a9e/image-png/image.png)
![](https://fabricate.hackclub-assets.com/de947d9bc45dbb1b7e5049656a7dc3667416cba91b4c8a96fde89edbc19cbe91/image-png/image.png)

After that i made the second kicad project for the curved ir wing board. It has all 16 through-hole tcrt5000 sensors wired as 8 pairs of 2 ir leds in series powered by 5v with a 120 ohm resistor per pair. The calcs come as:

(5v - 2.5v) / 120 = 20.8ma per pair

All 16 sensor outputs go into a 2x10 header (with 2 m2 mounting holes on the ends) so a flat ribbon cable connects both boards cleanly.
![](https://fabricate.hackclub-assets.com/284dc77006eb8e15f0421c72dd9077b523ace0f812c2e72b5020222bcf62d140/image-png/image.png)

I then used ai to help double check all my netlists, footprints and lcsc part numbers against the actual datasheets and it caught a few issues that kicad erc didnt catch. The battery connector footprint in kicad actually has pin 1 as negative and pin 2 as positive, so my battery polarity was reversed and would have burned the board instantly on power up. It also found a few wrong lcsc part codes that were mistakenly mixed up by me. I have fixed all of these issues now.

**Total time spent: 3h 30m**

# December 28, 2026: Curved IR Wing PCB design and routing complete
<!-- fabricate:entry 8232 -->

I finished placing components and routing the curved 2-layer ir wing pcb.

First i imported all 27 through-hole parts from the schematic and drew the curved wing outline using two concentric arcs on the edge.cuts layer. As the 16 tcrt5000 sensors need to face down toward the track while the header and 120 ohm resistors sit on top, i flipped all 16 sensors to the back side (b.cu).

I also checked the weight balance with ai too, the estimated center of mass came out within 0.25 mm of center so it wont pull the bot sideways at high speed.

Manual routing hit one big issue: each tcrt5000 footprint has two big 2.5 mm mechanical holes right through the middle and the gap between pads 1 and 2 underneath is only 0.54 mm. With my starting 0.2 mm clearance and 0.3 mm tracks, kicad wouldnt let me add the led resistor traces through. Lowering the clearance rule to 0.15 mm let them pass cleanly through each sensor. i routed the +5v rail thicker at 0.6 mm, added a bold pin 1 (5v) silkscreen label next to the header so i dont plug the ribbon cable in backwards and poured a gnd copper zone on both the zones(f.cu and b.cu).

When i ran drc, it flagged 3 starved thermal errors on the bottom gnd pour around u1, u2 and u7 because the default 0.5 mm zone clearance and thermal gap were too wide to flow between the sensor pins. Dropping the zone clearance and thermal gap to 0.25 mm and refilling cleared all 3 errors immediately. Exported the jlcpcb gerber zip and the 3d step model for cad. I'll make the mainboard pcb next

![](https://fabricate.hackclub-assets.com/b5e6fc5fbb1cef9fb23d2ebc6cd17486ed2b95f70e981b30ac21aad7847d0f0d/image-png/image.png)
![](https://fabricate.hackclub-assets.com/b4dd845dd06a71414508f49e0a4df0a6e4ad42e9a2a9b6c3a67fa0a90bde22c8/image-png/image.png)
![](https://fabricate.hackclub-assets.com/32c675d773762260bb9d950b0c55a64c34d1a929b6ea34434f568f45faac8457/image-png/image.png)
![](https://fabricate.hackclub-assets.com/128815fee2255f383b7c46b4ad599da70b502177ec02f543bc2de4bdf750fc3d/image-png/image.png)

**Total time spent: 3h 42m**

# December 29, 2026: Routed the mainboard pcb
<!-- fabricate:entry 8416 -->

I placed the items and manually routed the 4 layer mainboard (95 x 95 mm with a 34 mm circular center cutout for the suction fan duct) in kicad had 0 drc errors and 0 unconnected nets at the end and verified the assembly quote on jlcpcb.

For the 4 layer stackup i used f.cu and b.cu for signals and high current paths, in1.cu as a gnd plane, and in2.cu as a +3v3 power plane. Keeping all 68 parts on the top side makes it eligible for jlcpcb single sided economic pcba so i did that. i placed the two motor drivers (at8236) and motor headers symmetrically on the left and right of the 34 mm duct, the imu close to the board center away from the buck inductor, the 2x10 ir header and 16-channel mux right at the front edge and the esp32-s3 at the rear edge so its builtin antenna keepout zone hangs cleanly over the edge.
![](https://fabricate.hackclub-assets.com/7328e9530fbc6a4bfcb0213fa594f22c5e2d55c0cd9a8d119bb320626b0b8871/image-png/image.png)

Using ai to check for placement issues caught a few mistakes. On the first check it caught that my horizontal xt30 battery connector was rotated 180 degrees facing inward toward the middle of the board instead of outward and that a decoupling cap was partially inside the esp32 antenna keepout zone. It also flagged that the esp32 and motor driver footprints had builtin 0.2 mm thermal vias for which i adjusted the min drill constraint 0.3 mm to 0.2 mm while keeping my own routing vias at 0.3 mm. After fixing those, i routed the 1.5 mm vbat and 1.0 mm motor traces first. Then i poured the in1.cu gnd and in2.cu +3v3 planes, routed +5v (0.8 mm) and vbus (0.5 mm) and manually routed all remaining signals on f.cu and b.cu and also added a bold silkscreen label next to the ir header.
![](https://fabricate.hackclub-assets.com/ac55e56be01710eac49ecfe29b319fec96c66a3329e3bdf985e00ae3cc63545b/image-png/image.png)
![](https://fabricate.hackclub-assets.com/a7dd8b59fed40fe9b704346348d51bd6a8caf8187b8fd92a4566784ef8650979/image-png/image.png)
![](https://fabricate.hackclub-assets.com/f249dabcbc3af853cffa03dd9eea85e9aa4bc34548f8b40bf0b095c5d37d063d/image-png/image.png)

![](https://fabricate.hackclub-assets.com/2957bf8401469afd458152a1eae87dbfd8ef2d2481fac94f1725615d7d07dee8/image-png/image.png)

I then uploaded the gerbers, bom and cpl to jlcpcb. The live bom check caught a wrong lcsc code on r2 (it had matched an out-of-stock 0201 8.06k resistor instead of a 0603 22k basic part), two out-of-stock parts (green leds and 0.15 ohm sense resistors) and an overpriced imu ($22/chip instead of an instock icm-42688-p variant at $2.23/chip). Switching pcba qty from 5 down to 2 (with 3 other bare boards) and swapping those parts brought the mainboard pcb + pcba + shipping total down to $73.36 after coupon. Finally, checking the jlcpcb 3d placement preview caught some rotation offsets on d1, d2, u1, u2, u3, u5, u7, u8, q1 and the usb port so i rotated them in the 3d preview by lining up every pin 1 dot and cathode bar cleanly.  Next ill move to the cad part
![](https://fabricate.hackclub-assets.com/b753431f6723862d0b4b177cc4358e9a12ccfd4d27f823a711698debe1e92507/image-png/image.png)

![](https://fabricate.hackclub-assets.com/0193360adfd5dc4822a266c3741a7378e6c71e2321f926a4adc9202ac3d8c660/image-png/image.png)
![](https://fabricate.hackclub-assets.com/1740795d7d5daa3c0158c28d36cbd4478d376d0c1bcb162fb04efa871cb01aeb/image-png/image.png)
![](https://fabricate.hackclub-assets.com/85be625cdcb14145fe8479f702689b953b1a772f57fb124f914b89daabda52aa/image-png/image.png)
![](https://fabricate.hackclub-assets.com/1219a8c766a1d66502b367360b6963e648dcd001df0038cbd65b0c894938255e/image-png/image.png)

**Total time spent: 5h**

# December 30, 2026: Finished making the CAD
<!-- fabricate:entry 8528 -->

Finally finished the full 3d cad assembly for venturi in onshape and rendered the final bot in fusion. For the dimensions, I imported both kicad pcb step files (the mainboard and the curved ir wing) directly into one part studio and centered the 34 mm suction hole on the origin and built every 3d printable part around the real boards with ~0.2mm clearances.

![](https://fabricate.hackclub-assets.com/b6837110a8370ec0d6d537937917da403e6d7551d1cec3f7dec04ae60c6749a8/image-png/image.png)
First part i designed was the suction shroud. I revolved a single funnel profile that goes inside into the 34 mm mainboard cutout with 0.2 mm clearance and seats against the bottom of the pcb with a 40 mm collar. its angled at 45 degrees down to a 2 mm hover gap above the track. Inside the straight barrel i added a 3 spoke motor hub with the 9x9 mm m2 bolt and 5 mm center clip hole for the emax brushless motor.
![](https://fabricate.hackclub-assets.com/ba1f608eeb981527d3f15906b49fec843a5d67490bd37eb5d0430c58996e694e/image-png/image.png)
![](https://fabricate.hackclub-assets.com/d594873ec7484dfe4234e9d537c45d0618c1f32996b6ae00ddce29fcedd11568/image-png/image.png)
Next i built the drive system mounts for the two pololu n20 gearmotors and 34 mm wheels. I did some of the calculations with ai for the clearances: the n20 plus rear magnetic encoder is almost 30 mm long, so i kept the upper suction barrel slim and placed the mirrored U shaped motor cradles from 24 mm to 48 mm out from center and I left an air gap between the encoders and the shroud while putting the 34 mm wheels on the ground plane.

![](https://fabricate.hackclub-assets.com/c10d6b5c1a55148e83f3859d572e16eff69c70422e198e8e5daf58f773d4961b/image-png/image.png)
For the curved ir wing, i modeled a front fork boom with two arms at +-42 mm (matching the 84 mm m2 mounting hole spacing on the wing). It drops down from the underside of the mainboard so the tcrt5000 sensors sit about 4 mm above the track and  it has a cross brace with a front skid touching the ground plane right behind the sensor array.

![](https://fabricate.hackclub-assets.com/059d040562b4def2a9ed8cc196a25563b0063cf2aeb565eebf698343026491af/image-png/image.png)
![](https://fabricate.hackclub-assets.com/605bcb957665436caa8986dac2392abf52ff8b3c80bed0c299ce5511582cfd67/image-png/image.png)
On top of the mainboard i added an elevated battery bridge tray (12 mm up) so the lipo sits near the center of gravity without blocking the fan exhaust,capacitors, the front ribbon header or the esp32 antenna at the back. I also added a mount on the rear-left side of the pcb for the dys esc, shifting it a couple millimeters after checking clearances against nearby smd resistors and chips.

![](https://fabricate.hackclub-assets.com/ba0b4cc5536d43193a650993ee8b9c8ef0bae70b504ccc52fbfe0c8a6b7e7b9a/image-png/image.png)
![](https://fabricate.hackclub-assets.com/83cdca21441c00b65cebb117e3183bff32943baaa58a0624b29205ca1e702675/image-png/image.png)
Finally i ran a full interference detection in onshape which came out to have zero structural collisions and only untrimmed TH header pin tips that get clipped when soldering). I then exported all 6 printable stl and step files and after that I rendered front, rear, bottom and side views in fusion as they look much better and realistic on that. Final size came out to 118.5 x 140.5 x 43.0 mm.

![](https://fabricate.hackclub-assets.com/a610386668e85f995bfc9477a189e185b0267cc1bce36b0aee8fb008ecdb520d/image-png/image.png)
![](https://fabricate.hackclub-assets.com/889382f26be4b4aec27f2c775e7469d12db022760dd6a3baf4e21817bdaabca8/image-png/image.png)
![](https://fabricate.hackclub-assets.com/b96b2540068a3ee93682ad7014cd052bdfa2e7495ccc1b1df8587fdebd73867d/image-png/image.png)
![](https://fabricate.hackclub-assets.com/c1c2dbdb87cb0b8dc3ac9dd2d35cc48739e445145d30e5a5f2f7de46be721038/image-png/image.png)


Here is the link for [Onshape Document](https://cad.onshape.com/documents/1fdc5a284983d8eb584cbcbe/w/a498cb517054fa9aad60d7d8/e/5e87c361d0549f8b9fa3e399?renderMode=0&uiState=6b34dec1542bd9e0937c3572)

**Total time spent: 5h 18m**

# December 30, 2026 (entry 2): Wrote the basic firmware
<!-- fabricate:entry 8542 -->

Instead of trying to code every sensor and maze feature at once, i kept it more focused on the core first: the start/stop button, 16 channel ir scan, dual motor drivers, suction fan esc control and basic pd line following.

First i set up all the 12 pin definitions and added a simple debounced toggle on gpio 42 so pressing sw3 swaps the running state on and off without triggering multiple times from a single press if the button is held.

![](https://fabricate.hackclub-assets.com/49bbb017713d5b59fde04862324cdc77ca67b3d94c8256ba429fbdc87d538dc7/image-png/image.png)

Next i added the 16 channel ir sensor scan. In setup i turn on the mosfet on gpio 15 to power the tcrt5000 ir leds, and then a loop toggles the 4 select pins (gpio 4 to 7) on the mux and reads each sensor through the single analog pin on gpio 1. Each sensor that sees the line adds (ch - 7.5) to a weighted average so the line error stays centered around 0 and if the line is lost it returns the last error so the bot keeps turning back toward the line.

![](https://fabricate.hackclub-assets.com/80e2ad7149ee89687bf8bffcc43d3ce76e9a019497652be32cbdb632221ad85e/image-png/image.png)


After that i wrote the motor driver functions for the two at8236 chips (gpio 16 and 17 for left, gpio 18 and 8 for right). Since the at8236 takes two pwm inputs instead of a separate direction pin, positive speed drives in1 and negative speed drives in2 and the stopBot function makes both motors' speed 0.

![](https://fabricate.hackclub-assets.com/8665d8cf7f86f0e241926365de59d7e8dd0580f9e4bb645b7e091474197f2be1/image-png/image.png)
![](https://fabricate.hackclub-assets.com/a2102a1bb10e44f6745803768e01efacf41d4fbf7e9ba3288def0ba3cb98a650/image-png/image.png)

Then i added the suction fan esc control on gpio 9 for the brushless esc using the built in 50 hz pwm on the esp (so it doesnt need any external servo library). On boot it holds a 1000 us idle pulse for 2 seconds so the esc starts safely without spinning the fan then it ramps up to 1300 us when running is true and drops right back to 1000 us whenever stopBot is called.

![](https://fabricate.hackclub-assets.com/7e61f0c8fac660e66286f711e3ed5f75e96f24720ea4e4ed4824ea0e95ebcd4a/image-png/image.png)
![](https://fabricate.hackclub-assets.com/759173fbd8fd3d3dba5e6c347e617f235b0488b89efa4092cebfcecf5bcce920/image-png/image.png)
![](https://fabricate.hackclub-assets.com/11b9d2f2907b6714e6853307e70cf6beb8f688bfb18896795354663f1226f279/image-png/image.png)

Finally i added the pd steering math in loop (turn=kp * error + kd * (error - lastError)) driving the left and right motors at base speed +- turn. i checked the code by verifying and it gave 0 errors.
![](https://fabricate.hackclub-assets.com/ca658800ef2369a98c1abb09dfea04967800d333792dec33926efa8f1eaabc6c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/ccd8d24f1099de2cbd34dcb633bd9eb554b4a975106c6c1a79a322896b4e4a3c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/bd01ac0aedcd4926b29942424b9c96a6ed9f97291433066f881d90fe0a06fcab/image-png/image.png)
![](https://fabricate.hackclub-assets.com/ffcfa672b33968906a32f4843371f4622c0b8b1b429bd19619d9abf0c472a199/image-png/image.png)

**Total time spent: 2h**

# December 30, 2026 (entry 3): made the final bom and readme
<!-- fabricate:entry 8556 -->

I found out yesterday that electronicscomp doesnt work with us visa cards, so i remade BOM.csv to remove electronicscomp completely. I moved the tcrt5000 sensors (4x pack of 5), 34mm wheels and imax b3 balance charger to robu, added the pololu motor brackets to fab.to.lab and switched the 3s batteries to two compact cnhl 350mah 3s 70c packs plus two xt30-u female connectors from zbotic. I also uploaded the curved ir wing gerbers to jlcpcb alongside the 4-layer mainboard + 2x economic pcba and applied the $10 coupon ($79.51 total on jlcpcb).
![](https://fabricate.hackclub-assets.com/51cc2d4d25934c41811dbdfb55f668591bdea4c0f71792b4ec985aa6955d1e4b/image-png/robu-cart-2.png)
![](https://fabricate.hackclub-assets.com/6e91c0050459a3163d22fb2b96edd668e33ac3d8bb3247b3d4ac9b9a8bce5444/image-png/robu-cart-3.png)
![](https://fabricate.hackclub-assets.com/21a168c87230837e7e40cb2ad5d52d878d275372403fb32d8b60c70c0607312d/image-jpeg/zbotic-cart.jpg)
![](https://fabricate.hackclub-assets.com/bdb353d50351e718692400853008a54b63251aead8f8e47da6596cd7fba9b489/image-jpeg/fabtolab-cart.jpg)
![](https://fabricate.hackclub-assets.com/2051b36f896d951f2960ad0ada6f5f59202204134174db2c2a998fddc87bbb71/image-jpeg/jlcpcb-cart.jpg)
![](https://fabricate.hackclub-assets.com/e6e4c45d5ddb2fe7a204dc1473bafe27f0ccc0e4330be72ef7b38956c851b76f/image-jpeg/robu-cart-1.jpg)

**Total time spent: 1h**

# December 30, 2026 (entry 4): Minor change to pcb fab vendor and made the repo.
<!-- fabricate:entry 8560 -->

Changed jlcpcb to lioncircuits for the ir wing board as id have less issue with customs in that.
![](https://fabricate.hackclub-assets.com/7f5f9b2741ee4f65ab7eaf6a7513ca02d59525937b7b18d0f318ac2ae39b7a10/image-png/image.png)
Also the repo has been made and ive comitted all the files. finally the design phase is over :)
![](https://fabricate.hackclub-assets.com/9bdc084e3200a20443ce51c15d0b02c6d1184a4304f38f5e56e3a5272b675969/image-png/image.png)

**Total time spent: 30m**
