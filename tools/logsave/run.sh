#!/bin/bash
# usage: tools/logsave/run.sh [REV]  - cuts r_log_save() out of src/live/lv_ui.cpp (working tree, or REV) and runs fakefs_test.cpp on it
set -e; cd "$(dirname "$0")/../.."; O=$(mktemp -d)
if [ -n "$1" ]; then git show "$1":src/live/lv_ui.cpp > $O/lv_ui.cpp; else cp src/live/lv_ui.cpp $O/lv_ui.cpp; fi
python3 - "$O" <<'PY'
import sys,re; o=sys.argv[1]; s=open(o+'/lv_ui.cpp').read()
i=s.index('static int r_log_save('); j=s.index('\n}\n',i)+3; open(o+'/r_log_save.inc','w').write(s[i:j])
PY
g++ -std=gnu++17 -O1 -Wall -Wno-format-truncation -DR_LOG_SAVE_SRC="\"$O/r_log_save.inc\"" -o $O/t tools/logsave/fakefs_test.cpp
$O/t
