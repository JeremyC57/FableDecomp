# lmpre.sh KDIR : local_models.py on the row texts of k10/src before the build (stage/ made of links in KDIR/lm)
source LANEROOT/p9_b4.env; D=$S/p9_b4/$1; rm -rf $D/lm; cd $S/p9_b4/w2
for a in $(cat $D/rows.txt); do f=$(git --no-optional-locks ls-files "rebuild/src/compiled/*_$a.cpp" | head -1); [ -n "$f" ] || { echo "no HEAD file $a"; continue; }; mkdir -p $D/lm/stage/$(dirname $f); cp $S/p9_b4/k10/src/$a.cpp $D/lm/stage/$f; done
python3 -I tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $D/lm HEAD | sed 's/rebuild.src.compiled.00.//'
