# hobj.sh: HEAD objects of rows.txt against the plain headers of commit.txt (x/ = include tree without the changes)
source SCRATCH/lanes/CD2/tools/own.sh
own SCRATCH/lanes/CD2/x24/x/rebuild/include SCRATCH/lanes/CD2/x24/obj/h
L=SCRATCH/lanes/CD2; cd $L/x24; [ -d x/rebuild/include ] || { mkdir -p x; cp -rP t/. x/; rm -rf x/rebuild/include; git -C /home/user/FableDecomp archive $(cat commit.txt) rebuild/include | tar -x -C x; }
sed 's#T=$L/x24/t#T=$L/x24/x#' cc.sh > cch.sh
for r in $(cat rows.txt); do fl=$(awk -F'\t' -v r=$r '$1==r{print $2}' hflags.tsv); bash cch.sh head/$r.cpp $L/x24/obj/h/$r.obj ${fl:-/O2 /Oy}; done | grep -v built
