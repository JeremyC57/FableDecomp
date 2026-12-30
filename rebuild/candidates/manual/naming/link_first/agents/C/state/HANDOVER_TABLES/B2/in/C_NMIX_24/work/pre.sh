# pre.sh : the pre-check on the input without a build (method of lanes/ahead and n3/simrun.sh, own tree ov/t): assemble(), names left without an address, assemble() again with the lines that stay, land_check.sh LAND_PRE=1. End word PREDONE in ahead/log/PRE
source SCRATCH/lanes/CD2/nm24/env.sh; A=$X/ahead; rm -f $A/log/PRE $A/kit_$K.kept.json; p="nice -n 19 python3 -B $A"
$p/sim.py $K > $A/log/sim.txt 2>&1; $p/orph.py $K > $A/log/orph.txt 2>&1; [ "$(cat $A/kit_$K.kept.json)" = "[]" ] || $p/sim.py $K > $A/log/sim.txt 2>&1
bash $A/pre.sh $K > /dev/null; $p/why.py $K > $A/log/why.txt 2>&1; $p/fin.py $K > $A/log/fin.txt 2>&1; tail -1 $A/log/$K.pre.txt | cut -c1-200 > $A/log/PRE; echo PREDONE >> $A/log/PRE
