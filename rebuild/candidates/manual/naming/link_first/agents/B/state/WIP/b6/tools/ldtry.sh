cd /opt/fable_lane/p9_b6; mkdir -p try/ldsave
for a in 00bdfb50 00bfaa80 00bfac70; do f=$(ls wt3/rebuild/src/compiled/*/*/*_$a.cpp); [ -f try/ldsave/$a.cpp ] || cp $f try/ldsave/$a.cpp; cp k54/thin/$a.cpp $f; done
for a in ${*:-00bdf6d0 00bdf720 00bdfd60 00bdfb50 00bfaa80 00bfac70 00bfbc50}; do [ -f k54/thin/$a.cpp ] || continue; bash tools/tryw.sh k54/thin/$a.cpp $a < /dev/null | tail -4 | cut -c1-300; grep NEQ w2/try/$a/out | cut -c1-160; done
for a in 00bdfb50 00bfaa80 00bfac70; do f=$(ls wt3/rebuild/src/compiled/*/*/*_$a.cpp); cp try/ldsave/$a.cpp $f; done
