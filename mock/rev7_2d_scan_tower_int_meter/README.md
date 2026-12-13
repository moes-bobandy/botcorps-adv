# rev7.2d scan tower - INT meter (MOCK ONLY: no flash, no merge, no bin)

Base: rev7.2c (203deff). EXT is rev7.2c, 0 px different in every frame. Only the INT (240x135) locked/hunting screen is new.

Three INT variants, each in 4 states x VAPOR (slot 0) / slot 27 / slot 38:
- A needle dial: 270-degree dial of the 14 firmware thermometer bands (LV_RD_HM_*), needle at the signal, data panel on the right.
- B signal history graph: dB over time, 76 reads, newest right, columns in the thermometer colours.
- C hot/cold rings: the lit ring closes in on the target as the signal rises (cold cyan -> greens -> hot red).
Data on all: tower name (header, lv_label / lv_rd_col), dB, WARMER / COLDER / STEADY (+Ndb) with the lv_radar.h:1322-1324 wording, READ n, WIFI/BLE.
Track alert: replaces the header line with "TRACK ALERT: <NAME> WARMER +6DB" (MOCKED string, not in v1.2.37; rev7.2b banner colours).
No HUNT/IGNORE/WATCH folders, no on-screen controls. Before a tower is locked INT = the rev7.2c terminal readout (0 px).

Real renderer: all drawing is firmware b_fill / b_pix / b_line / b_frame / b_text / b_text35, pad_via chrome, the code-streak rain loop from lv_radar.h:1153-1157, theme re-ink via lv_theme_ink. No Pillow lookalike, nothing scaled or blended by the mock (the 4x is only the sheet zoom).

EXAMPLE data: states use the rev7.2c HUNT tour. weak = the sim's real -88 dBm read of the target; its COLDER -3DB, and the mid (-64, WARMER +3, READ 11), strong (-43, STEADY, READ 16) and alert (-58, WARMER +6, READ 12) values are mock example reads. The B history series is generated, not recorded. Because EXT must stay 0 px, the EXT hunt card keeps showing the sim's real -88 read in every state.

Build (tree74 = rev7.2c patched firmware tree, firmware headers unchanged):
g++ -O1 -std=c++17 $(cat sim_flags.txt) -DLV_LAND66=1 -DLV_RD_LAND_W=1 -DLV_RD_LAND_NODECK=1 -DLV_RD_LAND_SPREAD=1.3333333f -w tools/adv_land66/radmock5.cpp -o radmock5 -lz
(radmock5.cpp = radmock3.cpp + #include "int_meter72d.inc" in the RM_INT branch). Driver run72d.py, gates gate72d.py + gates/*.
