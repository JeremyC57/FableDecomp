# leaf.sh ADDR.. : compile in w2 (tt compiles) and compare the row's Leaf symbol
for a in "$@"; do bash $L/tools/try2.sh $a >/dev/null 2>$L/leaf.err; s=$(grep -m1 "^// Leaf:" $(ls rebuild/src/compiled/*/*/*_$a.cpp) | tr -d '\r' | awk '{print $3}'); python3 $L/tools/dcmp.py $L/try/$a.obj "$s" $a 2>&1 | head -2 | cut -c1-160; done
