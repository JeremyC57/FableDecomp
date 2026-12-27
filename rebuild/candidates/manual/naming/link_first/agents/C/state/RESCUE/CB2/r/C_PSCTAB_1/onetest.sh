# onetest.sh ROW TEST OBJ : one behaviour test with the kit's draft headers, linked with a trial object (verify_and_land.behaviour_of)
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e_g.sh; S=/tmp/claude-0/s/912842151751/scratchpad; cd $S/wt_cb2_g
python3 - "$@" <<'P'
import sys,os,subprocess
from pathlib import Path
a,t,o=sys.argv[1:]; sys.path[:0]=['tools/decomp_pipeline']; sys.argv=['x']; import verify_and_land as V
T=Path('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tmp/onetest'); T.mkdir(exist_ok=True)
os.environ['FABLE_HDR_OVERLAY']='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PSCTAB_1/inc'; e=V.env()
print(a,V.behaviour_of(open(t).read(),a,a+'_TEST PASS',T,e,Path(o)))
P
