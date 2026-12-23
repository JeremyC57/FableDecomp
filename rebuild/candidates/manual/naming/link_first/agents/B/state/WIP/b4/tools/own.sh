# own.sh ROWS : trial sources of Option S owners into $W (thin rows include them)
source /opt/fable_lane/p9_b4.env; cd $W; for a in $(cat $1); do grep -q 'include "../src/compiled' $S/p9_b4/k10/r/$a.cpp || cp $S/p9_b4/k10/r/$a.cpp $(git ls-files rebuild/src/compiled | grep _$a.cpp); done; git status --short | wc -l
