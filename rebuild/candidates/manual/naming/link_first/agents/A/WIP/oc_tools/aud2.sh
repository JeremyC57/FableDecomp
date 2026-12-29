S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/lanes/LK2/root5; . $S/lanes/LK2/chainenv.sh; export S FABLE_ROOT=$S/lanes/LK2/root5 PYTHONDONTWRITEBYTECODE=1 FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
while pgrep -f "aud_0.txt" >/dev/null; do sleep 5; done; rm -rf /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/oc/audw_0
LANDVERIFY_WORK=$S/oc/audw_2 nice -n 12 python3 $S/oc/audfast.py fast --addrs $S/oc/aud_2.txt --out $S/oc/aud_out2.tsv > $S/oc/aud_log2.txt 2>&1
while pgrep -f "aud_1.txt" >/dev/null; do sleep 5; done; wc -l $S/oc/aud_out[012].tsv; tail -qn1 $S/oc/aud_log[012].txt | cut -c1-200
