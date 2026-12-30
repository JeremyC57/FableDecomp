# tt.sh : tt/tests, tt/src = test and text of every row as the kit leaves them (HEAD's where the input has no file)
source SCRATCH/lanes/CD2/nm24/env.sh; cd $X; rm -rf tt; mkdir -p tt/tests; cp -r out/ksrc tt/src
for a in $(cat $I/rows.txt); do t=$I/tests/$a.cpp; [ -f $t ] || t=$(ls $T/rebuild/tests/${a:0:2}/${a:2:2}/*_${a}_test.cpp); cp $t tt/tests/$a.cpp; done; ls tt/tests | wc -l
