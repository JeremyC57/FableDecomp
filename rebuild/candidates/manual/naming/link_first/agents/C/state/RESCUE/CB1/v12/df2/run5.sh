source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=C_DISKFILE_2; F=$L/v12/df2; Q=$L/v12/pkl
bash $L/t/ktree.sh $K; bash $F/links.sh; python3 $L/t/thinflags.py $K $L/v12/$K.lst $F/src; bash $L/t/pretrial.sh $K $L/v12/$K.lst
python3 $S/research/clash.py $K 2>/dev/null | tail -2; echo RUN5END
