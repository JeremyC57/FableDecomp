#!/bin/bash
# cc.sh SRC OBJ [cl flags...] : VC7.1 RTM compile against $CCROOT/rebuild/include (default proot_sv), /O2 /Oy /W3 base flags
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wine/env.sh >/dev/null 2>&1
R=${CCROOT:-$S/p9_cx1/proot_sv}; src=$(realpath $1); obj=$(realpath -m $2); shift 2
cd $(dirname $src); nice -n 10 wine $FABLE_VC71/bin/cl.exe /nologo /c /O2 /Oy /W3 /D_USE_ANSI_CPP "$@" /I"Z:$R/rebuild/include" /I"Z:$R/rebuild/src" /Fo"Z:$obj" "Z:$src" 2>&1 | grep -v "^$(basename $src)$" | tr -d '\r'
