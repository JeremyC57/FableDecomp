# refresh.sh LANE: include trees t (with the lane's headers) and x (plain) and the plain src link of LANE at the own tree's BASE; HEAD drafts are taken again from it
S=SCRATCH; L=$S/lanes/CD2; T=$L/tree; A=$L/$1; source $L/tools/own.sh; own $A/t/rebuild/include $A/x/rebuild/include $A/head
cp $T/BASE $A/commit.txt
for v in t x; do [ -d $A/$v ] && [ ! -L $A/$v ] || { mkdir -p $A/$v/rebuild; }; rm -rf $A/$v/rebuild/include; cp -r $T/rebuild/include $A/$v/rebuild/include
  for f in $(ls -A $T); do [ $f = rebuild ] || [ -e $A/$v/$f ] || ln -s $T/$f $A/$v/$f; done; for f in $(ls -A $T/rebuild); do [ -e $A/$v/rebuild/$f ] || ln -s $T/rebuild/$f $A/$v/rebuild/$f; done
  if [ -L $A/$v/rebuild/src ]; then rm $A/$v/rebuild/src; else rm -rf $A/$v/rebuild/src; fi; ln -s $T/rebuild/src $A/$v/rebuild/src; done
if [ -f $A/mkhdr.py ]; then python3 $A/mkhdr.py; else (cd $A/hdr && find . -name '*.h') | while read h; do cp $A/hdr/$h $A/t/rebuild/include/$h; done; fi
for r in $(cat $A/rows.txt); do f=$(ls $T/rebuild/src/compiled/${r:0:2}/${r:2:2}/*_$r.cpp 2>/dev/null | head -1); [ -n "$f" ] && { cmp -s $f $A/head/$r.cpp || echo "HEAD text changed: $r"; cp $f $A/head/$r.cpp; } || echo "no source $r"; done
diff -rq $T/rebuild/include $A/t/rebuild/include | cut -c1-200; echo "REFRESHED $1 $(cut -c1-10 $A/commit.txt)"
