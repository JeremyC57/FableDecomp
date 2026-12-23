#!/bin/bash
# go.sh <game folder> <log> <seconds>: runs Fable.exe of the folder in the test prefix on screen :77
export WINEPREFIX=$S/run_retail/prefix WINEARCH=win32 WINEDLLOVERRIDES="mscoree,mshtml=" LIBGL_ALWAYS_SOFTWARE=1 DISPLAY=:77 WINEDEBUG=${WD:-err+all,warn+seh,+loaddll}
cd "$1"; exec nice -n 5 timeout $3 wine Fable.exe > "$2" 2>&1 < /dev/null
