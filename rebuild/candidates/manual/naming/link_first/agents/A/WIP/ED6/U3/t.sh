# t.sh ROW.. : writes the rows with mk1.py into w/U3t, compiles, prints own function and differing copies
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; rm -rf w/U3t; mkdir w/U3t; OUT=w/U3t python3 $K/U3/mk1.py "$@"; bash $K/L1/tc.sh w/U3t | cut -c1-300
for a in "$@"; do [ -f w/U3t/on/obj/$a.obj ] || bash $K/U3/err.sh U3t $a 6; done
python3 $K/UI/ownfull.py w/U3t -v > w/U3t/own.txt; for a in "$@"; do grep "^$a strong\|^$a STRONG\|^$a copy .* $a " w/U3t/own.txt | cut -c1-230; done; python3 $K/UI/tab.py w/U3t > w/U3t/tab.tsv; grep "^own\|^data\|^unused" w/U3t/tab.tsv | cut -c1-210
