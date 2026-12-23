#!/bin/bash
# clerr.sh SRC [flags] : compiler messages for a trial source in hw
source LANEROOT/p9_b7/env2; cd $S/p9_b7/hw; mkdir -p $S/p9_b7/clerr/src/a/b; cp $1 rebuild/src/compiled/00/00_clerr_tmp.cpp; shift
FABLE_ROOT=$S/p9_b7/hw python3 - "$@" <<'P'
import sys,os,subprocess
sys.path[:0]=['tools/decomp_pipeline']; import verify_and_land as V
from pathlib import Path
e=V.env(); F=V.BASE_FLAGS+sys.argv[1:]; r=V.cl(['/nologo','/c']+F+V.row_defines(F)+['/FoLANEROOT/p9_b7/clerr/x.obj',os.getcwd()+'/rebuild/src/compiled/00/00_clerr_tmp.cpp'],e); print(getattr(r,'stdout',r)); print(getattr(r,'stderr','') or '')
P
rm -f rebuild/src/compiled/00/00_clerr_tmp.cpp
