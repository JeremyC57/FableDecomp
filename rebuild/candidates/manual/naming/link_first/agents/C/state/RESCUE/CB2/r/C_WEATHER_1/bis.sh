# bis.sh ROW LO HI [SRC]: smallest N in (LO, HI] that is equal (HI is known equal, LO not)
S=/tmp/claude-0/s/912842151751/scratchpad; R=$S/lanes/CB2/r/C_WEATHER_1; a=$1; lo=$2; hi=$3
while [ $((hi-lo)) -gt 1 ]; do m=$(((lo+hi)/2)); bash $R/tscan.sh $a ${4:-x} $m | grep -q "differing 0 " && hi=$m || lo=$m; done; echo "$a smallest N $hi ($lo is not equal)"
