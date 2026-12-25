# copycmp.sh KIT: logs/*_COPIES.tsv of a header-switch kit from the build's object pairs (hdrcmp.py --pairs): one table per home
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/ht.sh; K=$1; D=$KITS/$K/logs; mkdir -p $D; cp $L/tools/hdrcmp.py $D/; export WORK=$L/nv/hc_$K
c() { rm -f $D/$4; nice -n 10 python3 $L/tools/hdrcmp.py $W/rebuild/include/engine/$1 "$2" $3 $D/$4 --pairs=$L/b/$K/_work/obj --rows=$KITS/$K/rows.txt | cut -c1-400; }
case $K in C_STHINGDTOR*) c CScriptThing.h '??_GCScriptThing@@UAEPAXI@Z' 004ab170 STHING_COPIES.tsv; c CScriptThing.h '?IsAlive@CScriptThing@@UBE_NXZ' 004ab130 ISALIVE_COPIES.tsv;; esac
case $K in C_SPAWNEDHDR*|C_STHINGDTOR_1) c CSpawnedFuncBase.h '??1CSpawnedFuncBase@@UAE@XZ' 00cdd4c0 SPAWNED_COPIES.tsv;; esac; rm -rf $WORK
