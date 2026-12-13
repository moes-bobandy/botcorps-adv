# LOCKED - Dojo rev7.3b (BOTcyd landscape Adv mock)

Mobandy's picks: smaller pillar spread so the left pillar is not cut; locked scan tower rev7.2d left exactly as is.

- Pillar spread: LV_RD_LAND_SPREAD = 1.154 (mock-only; rev7.3 was 1.3333333). Pillar sizes unchanged.
- EXT 320x240 full-screen Dojo, firmware banner unchanged, no touch deck/controls. INT 240x135 = LOGbot rev7.0h terminal readout.

Known items left as-is:
- bottom 7 firmware rows (240-246) cut: clips 1-5 px border on scroll 3 / option sheet.
- right ~45 px of EXT empty when a pillar is open (folders/option sheet/search bar stay at portrait x).
- scan-state words and L/R pick highlight only lived on the dropped deck.
- no Dojo INT in firmware, so INT is the terminal readout.
- pillar 1 is partly off the left edge in push-in, closing and AIR TAG states: the firmware camera moves it there (also at spread 1.0).
- example data (sim EX.DATA / live finds / log lines).
