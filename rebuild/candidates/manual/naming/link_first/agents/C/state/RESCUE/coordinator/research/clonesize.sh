#!/bin/bash
# clonesize.sh KIT : A's clone_size.py on the headers of a kit; part of reading a kit
cd $S/wt_coord; FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" timeout 100 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/clone_size.py $S/codex_review/kits/$1/stage/rebuild/include
