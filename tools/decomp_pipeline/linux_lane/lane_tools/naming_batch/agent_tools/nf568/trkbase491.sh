#!/usr/bin/env bash
# trkbase491.sh: the tracker baseline for trackdry489.sh: work/trk tables reset from the repo, naming_status.py --dump-rec into
# work/trk_base / work/trk_base_rec.json. Launch with nohup.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; R=/home/user/FableDecomp; cd $W/work; export PYTHONDONTWRITEBYTECODE=1
cp $R/rebuild/oracles/reloc_bindings.tsv trk/rebuild/oracles/reloc_bindings.tsv
cp $R/rebuild/oracles/self_symbols.tsv trk/rebuild/oracles/self_symbols.tsv
timeout 1800 python3 trk/tools/decomp_pipeline/naming_status.py --out $W/work/trk_base --dump-rec $W/work/trk_base_rec.json > $W/work/trk_base.log 2>&1
echo done > $W/work/trk_base.done
