source $L/tools/own.sh; own $L/x24/x/rebuild/include $L/x24/obj/h 2>/dev/null
cd $L/x24; [ -d x/rebuild/include ] || { mkdir -p x; cp -rP t/. x/; rm -rf x/rebuild/include; git -C /home/user/FableDecomp archive $(cat commit.txt) rebuild/include | tar -x -C x; }
sed 's#T=$L/x24/t#T=$L/x24/x#' cc.sh > cch.sh
for r in $@; do fl=$(awk -F'\t' -v r=$r '$1==r{print $2}' hflags.tsv); bash cch.sh head/$r.cpp $L/x24/obj/h/$r.obj ${fl:-/O2 /Oy}; done
