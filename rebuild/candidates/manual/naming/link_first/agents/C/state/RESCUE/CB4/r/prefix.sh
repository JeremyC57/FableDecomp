# prefix.sh KIT: movfix.py on the last tracker stop, then the pre-check again; BPDONE2 in the chain log
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; K=$1; exec 8> $L/heavy.lock; flock 8
(source $L/cb.sh; python3 $L/tools/movfix.py $K) > $L/$K.mov.log 2>&1 && nice -n 10 bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; echo BPDONE2 >> $L/$K.chain.log
