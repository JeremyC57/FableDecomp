# noobj.sh: every test linked without the object of its row (an empty object in its place): none may link
S=SCRATCH;L=$S/lanes/CD2; source $L/ht.sh >/dev/null; L=$S/lanes/CD2; cd $L/n3; mkdir -p mut/e; echo 'static int g_nothing;' > mut/e/none.cpp; bash cc.sh mut/e/none.cpp mut/e/none.obj; for r in $(ls tests | sed s,.cpp,,); do cp mut/e/none.obj mut/e/$r.obj; done
OBJD=$L/n3/mut/e bash run7.sh $(ls tests | sed s,.cpp,,) | grep '^00......' > out/noobj.txt; grep PASS out/noobj.txt; awk "{print \$2}" out/noobj.txt | sort | uniq -c; echo NOOBJDONE
