#!/usr/bin/env bash
# after490.sh: the no-lock censuses queued after the b1 / b3 / b4 gate chains (one heavy job at a time): /Zs of 0055bf10's test (D1),
# the R488-2 pilots (self flip) and the R488-4 pilots (field move only, no rename), each through pilotcen490.py (timeout on its own line).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF490; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
T=$(python3 -c "import sys; sys.path.insert(0,'tools'); import nf; print(nf.test_of('0055bf10'))")
timeout 900 python3 tools/nf.py zs zs_0055bf10 $T test > work/zs_0055bf10.out 2>&1
timeout 900 python3 tools/pilotcen490.py work/p2 '008db240:?FrameUpdate@CModeDragonLanded@NCreatureMode@@QAEXXZ:?FrameUpdate@CModeDragonLanded@NCreatureMode@@UAEXXZ' '0075d8f0:?IsLeafCriteriaMet@CTCCameraPointShapeActivationBase@@QAE_NXZ:?IsLeafCriteriaMet@CTCCameraPointShapeActivationBase@@UAE_NXZ' > work/pilot_p2.out 2>&1
timeout 900 python3 tools/pilotcen490.py work/p4 '004e0a4e::' '005db3b0::' > work/pilot_p4.out 2>&1
echo done > work/after490.done
