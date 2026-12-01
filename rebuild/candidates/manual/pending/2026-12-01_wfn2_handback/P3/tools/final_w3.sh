#!/usr/bin/env bash
# final_w3.sh: 8-row W3 batch-level rerun after the 0x00850410 pull: target census compile, definer link, tracker base + W3, /Zs of 0x0083AF30.
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; P=$S/w22/wfn2/P3; B=$P/batches/W3
[ -e $S/LANDING_IN_PROGRESS ] && { echo LANDING; exit 3; }
bash $P/tools/census569.sh tgt8 0082e780 0082fb90 006d5d30 0084d2f0 0085d0a0 00686f60 00872af0 00746ec0
source $S/wine/env.sh >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1; cd $P/work
mkdir -p lk8; for a in $(cat $B/rows.txt); do cp $(find wd_W3h -name "$a.obj") lk8/h_$a.obj; cp $(find wd_W3n -name "$a.obj") lk8/n_$a.obj; done
cp lk8/h_00873030.obj lk8/h_00873030_plant.obj; cp lk8/n_00873030.obj lk8/n_00873030_plant.obj
T=$(find cen_tgt8 -name '*.obj' ! -name '*.t.obj' | tr '\n' ' ')
W='CScriptedMapBrush|ThingsToMove|map@_K|UpdateAI|IsCameraOcclusionFromTo|CThingMap|FindRegisteredTCInfo|GetPTCInfo|GetCameraPosition|GetPositionToMoveToForStabOn'
timeout 900 python3 $P/tools/nf.py link W3 "$W" lk8/h_*.obj $T -- lk8/n_*.obj $T > /dev/null 2>&1; cp $P/evidence/link_W3.txt $B/evidence/link_W3.txt
bash $P/tools/job_trk.sh base8 -; bash $P/tools/job_trk.sh w3b $P/tracker/spec_W3.json
export FABLE_ROOT=$P/work/rsroot
timeout 900 python3 $P/tools/zs.py $P/drafts/0083af30.cpp > $P/evidence/zs_0083af30_noov.txt 2>&1
timeout 900 python3 $P/tools/zs.py $P/drafts/0083af30.cpp $P/ov/hitbase > $P/evidence/zs_0083af30_ov.txt 2>&1
echo FINAL_DONE
