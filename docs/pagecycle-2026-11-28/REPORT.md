# Page-cycle lag diagnosis (v1.2.31 base c504f91) - SIM / DEVICE-MODEL ONLY, NOT board-tested
Model: tools/livescan/dev_model.h, SIM_DEV_K=120.7, 40 MHz SPI. Script: tools/livescan/scripts/pagecycle_dev.txt (3 runs each, medians). Tables: table_base_vs_fix.txt.
Root cause (HACKbot/MORPHEUS): lv_pager.h:562 lv_pg_scene_row composes row y of page A then row y of page B; both call lv_c17_row (lv_pager_term17.h:155),
which owns ONE shared 152x71 buffer keyed by page (:158 page!=lastpg re-key, :166 need, :169 lv_c17_render). Slide between two panel pages
(BOTpheus<->GIBSON, TERMINAL<->HACKbot) re-rasters the panel 142x in the first slide frame (~180 ms model) -> frame 230-260 ms > 100 ms slide -> animation skipped, one hitch.
Fix (scratch branch): lv_pg_scene_2pass = compose the band page by page. 142 -> 8 renders. Frame diff vs v1.2.31: 0 px (pixdiff_result.txt).
