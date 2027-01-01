# pre5.sh : moves as the pre-check measured them, then the steps of finish2.sh that stopped (pk with the debt emitters, pre-check)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; KD=$S/codex_review/kits/C_ONE_LEFT2; L=$S/lanes/ED2; export W=$S/wt_ed2; F=$L/fin_C_ONE_LEFT2.log
python3 $K/expmoves.py C_ONE_LEFT2 00440c40:split_fixable:agree_pdb 004498c0:split_fixable:agree_pdb 004507a1:split_unknown:agree_std 00453554:split_fixable:agree_descriptive 0049c770:split_fixable:agree_pdb 0138cba8:split_unknown:agree_unverified || exit 1
cp $L/kit_C_ONE_LEFT2/extra/EXPECTED_MOVES.tsv $KD/
bash $S/keep/ED2/pkgate.sh C_ONE_LEFT2 > $L/pk.txt 2>&1; tail -1 $L/pk.txt
python3 - $F $L/pk.txt <<'Q'
import sys,re
F,P=sys.argv[1:]; t=open(F).read(); i=t.index('== pk'); j=t.index('\n',t.index('PKGATE',i)); t=t[:i]+'== pk (run again with the landed emitters of PK_DEBT.tsv compiled, step 0d of the gate)\n'+open(P).read().rstrip('\n')+t[j:]; open(F,'w').write(t)
Q
bash $K/L2/pre4.sh
rm -f $S/wt_ed2/ghidra_out/labels_kits_C_ONE_LEFT2_2026-12-31.tsv $S/wt_ed2/ghidra_out/labels_kits_C_ONE_LEFT2_2027-01-01.tsv; git -C $S/wt_ed2 status --porcelain | head -3; echo PRE5 END
