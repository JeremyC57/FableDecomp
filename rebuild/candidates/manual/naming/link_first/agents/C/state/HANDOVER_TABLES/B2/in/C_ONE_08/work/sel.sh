# sel.sh : selection changes (strong -> pick-any ...) as swarm/selmeasure.sh does it, for this kit alone; report chk/sel.txt
source ./e8.sh; sed '/^L=\$S\/lanes/,$d' $S/swarm/selmeasure.sh | sed "s,O=\$S/swarm/sel,O=$PWD/chk," > w/sel1.sh; echo 'one $1 $2 $3 $4' >> w/sel1.sh; bash w/sel1.sh $K $PWD/in/$K $PWD/w/$K/headobj/obj $PWD/w/$K/one/obj
