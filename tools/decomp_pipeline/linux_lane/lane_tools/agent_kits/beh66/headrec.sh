#!/bin/bash
# headrec.sh: naming_status --dump-rec on a symlink shadow of the worktree HEAD -> $A/trk/rec.json (git shim on PATH)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
SH=$A/shadow_head; python3 $A/tools/mkshadow.py $SH $W rebuild/oracles/self_symbols.tsv=$W/rebuild/oracles/self_symbols.tsv rebuild/oracles/reloc_bindings.tsv=$W/rebuild/oracles/reloc_bindings.tsv
mkdir -p $A/trk; cd $SH && python3 tools/decomp_pipeline/naming_status.py --out $A/work/trk_head --dump-rec $A/trk/rec.json >/dev/null 2>&1; echo rc=$?; rm -rf $SH
