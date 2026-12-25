source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/pk1; K=C_PKTABLES_1; H=$(ls -d $L/v12/kt/head_*); cd $W
E=; for h in $(cd $D/inc; ls */*.h); do [ -f $H/rebuild/include/$h ] && E="$E $h"; done; echo "edited:$E"; cat $L/k/$K/newhdr.txt
bash $L/t/mkpatch2.sh $K $L/v12/$K.lst $D $E | tail -n 1; bash $L/t/patchfresh.sh $K | tail -n 1; bash $L/t/pretrial.sh $K $L/v12/$K.lst; echo RUN4END
