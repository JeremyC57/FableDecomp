#!/usr/bin/env bash
# queue3_506.sh: NF506 serial heavy jobs after queue2: the unscoped datum census for D2 (CConsole / CCodeSectionManager singletons), the
# F3 census (_FtoL@8 old, _vorbis_ftoi@8 new), the sandbox catalog flag line for the F3 thin row, then chains D2 and F3. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF507; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh d2 $(cat work/tp_d2.txt) > work/tc_d2.out 2>&1
bash tools/tcensus504.sh f3 $(cat work/tp_f3.txt) > work/tc_f3.out 2>&1
python3 tools/catsandbox506.py $W/work/rsroot/rebuild/build_candidates.ps1 00c89be0 CompilerFlags '/O2 /Oy /W3 /GS' > work/catsandbox_F3.txt 2>&1
bash tools/chainD_506.sh D2 > work/chain_D2.out 2>&1
bash tools/chainF2_506.sh F3 > work/chain_F3.out 2>&1
# RHP8-6 definer links (deflink506 inputs: the planted object's strong definitions are written to evidence/deflink_expect.txt BEFORE
# each link runs, R504-8), one batch at a time
for b in ${DEFLINK_BATCHES:-V3 V4 V5 D1 D2 F2 F3}; do
  [ -f batches/$b/rows.txt ] || continue
  ex=""; unset DL_WATCH
  case $b in
    D1) ex="0121df10 00435530 004feb70 00507650 00507c30"; export DL_WATCH="CTBaseSingleton@VCEngineManager";;
    D2) ex="$(awk -F'\t' '$3 ~ /PClass|Instance/ {print $1}' work/tc_d2/HITS.tsv | sort -u | tr '\n' ' ')"; export DL_WATCH="CTBaseSingleton@VCConsole|CTBaseSingleton@VCCodeSectionManager";;
    F3) export DL_WATCH="_vorbis_ftoi@8|_FtoL@8";;
  esac
  python3 tools/deflink506.py $b $ex > work/deflink506_$b.out 2>&1
  bash tools/deflink504.sh $b "$(head -1 work/deflink_$b.args)" $(tail -n +2 work/deflink_$b.args | tr '\n' ' ') > work/deflink_$b.out 2>&1
  mv evidence/link_${b}_def.txt evidence/link_${b}_plant.txt batches/$b/evidence/ 2>/dev/null
done
echo done > work/queue3.done
