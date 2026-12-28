# hobj.sh: HEAD objects of rows.txt against the plain headers of commit.txt (x/ = include tree without the changes)
source $S/lanes/CD2/tools/own.sh
own $S/lanes/CD2/s3/x/rebuild/include $S/lanes/CD2/s3/obj/h
L=$S/lanes/CD2; cd $L/s3; [ -d x/rebuild/include ] || { mkdir -p x; cp -rP t/. x/; rm -rf x/rebuild/include; git -C /home/user/FableDecomp archive $(cat commit.txt) rebuild/include | tar -x -C x; }
sed 's#T=$L/s3/t#T=$L/s3/x#' cc.sh > cch.sh
for r in $(cat rows.txt); do fl=$(awk -F'\t' -v r=$r '$1==r{print $2}' hflags.tsv); bash cch.sh head/$r.cpp $L/s3/obj/h/$r.obj ${fl:-/O2 /Oy}; done | grep -v built
