# OpenHornet UFC Main PCB — JLCPCB Manufacturing Requirements

Use these settings when ordering the `UFC_Main` PCB and PCB assembly from JLCPCB. Upload the Gerber ZIP, BOM and component placement (CPL) files from the **same release or revision**. Do not use an older BOM or CPL with newer Gerbers.

The companion `JLCPCB_Order_Config.json` records the same requirements in machine-readable form for future order automation and validation. It is not a native JLCPCB import file.

## 1. PCB fabrication

| JLCPCB setting | Required value |
|---|---|
| Delivery format | Single PCB |
| Copper layers | 2 (double-sided PCB) |
| Base material | FR-4 |
| PCB thickness | 1.6 mm |
| Copper weight | 1 oz |
| Solder mask color | Black |
| Confirm Production File (Confirm PCB) | **Yes** |

Check that JLCPCB has detected the correct board dimensions and two copper layers. Settings not specified here must be reviewed for compatibility with the design; they are not additional mandated options.

## 2. PCB assembly

| JLCPCB setting | Required value |
|---|---|
| PCB Assembly | Enabled |
| Assembly service | Standard |
| Assembly side | Both sides (top and bottom) |
| Confirm Parts Placement | **Yes** |

## 3. BOM and component selection

Upload the supplied BOM and CPL and process them together. Verify that every component included in the BOM has the correct part selected and sufficient quantity. Do not substitute components without checking their compatibility with the design.

### WS2812B-2020 RGB LEDs — manual selection required

The current BOM uses the Worldsemi **WS2812B-2020-V6**, JLCPCB/LCSC part number **C52917434**, package `SMD2020-4P` (96 LEDs per PCB).

JLCPCB may identify these components but leave them unselected. If this occurs:

1. Locate the WS2812B-2020-V6 row on the component matching page.
2. Click **Search** (magnifying glass). No additional search text should be needed.
3. Verify the returned part is `C52917434` (WS2812B-2020-V6).
4. Click **Select** and confirm that the row is checked for assembly.
5. Verify the quantity matches the BOM and the number of assembled PCBs. JLCPCB may include additional components for processing losses.

These RGB LEDs may carry a special-handling warning. Review any additional assembly requirements or charges. The warning is not a reason to leave the LEDs unselected.

## 4. Component placement review

Review both sides of the board in JLCPCB's assembly preview. Check lead-to-pad alignment and polarity against the actual PCB footprints and silkscreen, not solely the body markings displayed by the viewer.

### Front (top)

- Verify **every WS2812B-2020-V6** RGB LED orientation individually. LEDs are not necessarily all mounted at the same angle.
- The **DO (data output) pin must be in the corner of the L-shaped silkscreen marking** on each LED footprint.
- If an LED is incorrectly rotated, correct its placement and verify the DO pin again.

### Back (bottom)

- Verify the rotation and pin alignment of all components, especially polarized components and ICs.
- Correct any misplaced or incorrectly rotated component before approving placement.

## 5. Quote and order

Select the following product-use/category options when quoting or ordering:

| JLCPCB setting | Required selection |
|---|---|
| Category | Research / Education / DIY / Entertainment |
| Subcategory | DIY |
| HS Code (as shown in the order options) | `9023001` |

Verify the category and HS code against the ordering page before submitting. The code above is the requested JLCPCB order selection; this document does not independently determine customs classification.

## 6. Final approval checklist

- [ ] Correct Gerber ZIP, BOM and CPL revision uploaded.
- [ ] PCB fabrication settings match Section 1.
- [ ] Standard, double-sided assembly is selected.
- [ ] All intended BOM components are selected, including the RGB LEDs.
- [ ] Front LED DO pins align with the L-shaped silkscreen corners.
- [ ] Back-side component rotations and pin alignment are correct.
- [ ] Confirm Production File and Confirm Parts Placement are both enabled.
- [ ] Review quote, quantities and product-use/category information.
- [ ] After order submission, review the generated production files and component placement files when JLCPCB requests approval. Do not approve incorrect files; request corrections and recheck before production.
