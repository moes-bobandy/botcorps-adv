# LOGbot SAVE fix (field report Mobandy 2026-11-29 3:06 PM ET: "the save for log bot doesnt work")

Sim/host only. No bin, no SD, no flash, no merge (build on hold).

## Root cause
`src/live/lv_ui.cpp` r_log_save (since fd3f103, v1.2.26, never changed after): the read-back check took
`const size_t wrote = f.size();` while the file was still open for write. On ESP32 Arduino 3.3.8, `File::size()` of a written
file is `stat(path).st_size` (libraries/FS/src/vfs_api.cpp VFSFileImpl::size -> _getStat), and ESP-IDF `vfs_fat_stat` is FatFs
`f_stat`, which reads the directory entry. FatFs only writes the size into the directory entry on `f_sync`/`f_close`, and the data is
still in the stdio buffer anyway. So `wrote` was 0, `ok` was false, SAVE returned -1 and the chip read SD ERR every time. The file
itself was written and closed, so `/logs/logbot_<n>.txt` files are probably on the card anyway (one per tap).
The sim never caught it: tools/livescan/sim_live.cpp has its own host SAVE stand-in with no size read-back.
Not the cause: SAVE chip rect (147,255)-(192,285) is the same rect drawn and tapped, and it does not overlap the v1.2.32 left pin-strip Back
zones (x <= 44 on the panel band). The mount (cyd_sd_open, VSPI CS5/18/19/23, touch re-init) is the same one HACKbot slots and the SD health cell use.

## Fix
Count the bytes `f.printf` returns, close, then compare against the size of the file reopened for read (a closed file's dir entry is right).
3 lines in r_log_save. Firmware-only file; the sim does not compile lv_ui.cpp.

## Gates
- host_test.txt: tools/logsave/run.sh (fake FatFs: size() = dir entry, updated only on flush/close). ceae9db: FAIL 3 (ALL save, WIFI save, EMPTY all return -1 although the file is on the fake card). Fix: PASS 0 fail (8 lines SAVED, filtered 3 lines, empty -> EMPTY, no card -> SD ERR, card full -> SD ERR).
- Firmware compile of lv_ui.cpp (cyd_livescan flags, xtensa g++): 0 errors, object only, no link, no bin.
- Pixel: sim_live built from ceae9db and from this branch with the v1.2.32 fw flags is byte-identical (sha256 9811103e...), and tour.txt
  (35 themes x p0..p7, logsub, logsub after SAVE tap, logsub left-pin Back, rsub, rsub Back = 455 frames) diffs 0 px.
