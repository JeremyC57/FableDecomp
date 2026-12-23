#!/bin/bash
# run.sh <folder with the game> <exe> <log>: starts one game exe in its own Wine folder, on the virtual screen :77
cd "$1"; nice -n 5 timeout 45 wineboot -i > /dev/null 2>&1
export WINEDEBUG=err+all,fixme-all,+seh,+loaddll
exec nice -n 5 timeout 240 wine explorer /desktop=fable,1024x768 "$2" > "$3" 2>&1
