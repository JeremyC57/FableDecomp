#!/bin/bash
# gatefull_4w.sh KIT TREE ADDR: second half of t/gatet.sh (the full gate) for a kit with DATUM_WITNESSES.tsv, whose short pre-check stops only because it leaves out step 4w.
# Starts only if the pre-check's one UNEXPECTED line is ADDR agree_std -> standin and ADDR stands in the kit's DATUM_WITNESSES.tsv. The full gate runs all steps, 4w and 8 included.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; T=${2:?}; A=${3:?}; P=$L/$N.precheck.log
[ "$(grep '^UNEXPECTED' $P)" = "UNEXPECTED $A ('agree_std', 'standin')" ] && [ "$(grep -E '^(CHAIN_)?STOP' $P)" = "CHAIN_STOP tracker" ] && grep -q "^$A	" $KITS/$N/DATUM_WITNESSES.tsv || { echo "PRE STOP: another stop than the one of step 4w"; exit 1; }
cd $T || exit 1; export TREE=$T FABLE_ROOT=$T FABLE_REPO=$T; D=$T/rebuild/candidates/manual/naming/link_first/agents/C/kits/$N; bash $L/t/stagesha.sh $N
git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include; rm -f ghidra_out/labels_kits_${N}_*.tsv; git rev-parse HEAD > $KITS/$N/logs/GATED_AT.txt
[ -z "$(git status --porcelain | grep -v agents/C/kits)" ] || { echo "tree not clean"; git status --porcelain | grep -v agents/C/kits | head; exit 1; }
python3 $L/t/mirror.py $KITS/$N $D; bash $L/t/gate.sh full $N; cp $L/$N.land_check.log $KITS/$N/logs/land_check.log; bash $L/t/cleanlogs.sh $N; echo FULL END
