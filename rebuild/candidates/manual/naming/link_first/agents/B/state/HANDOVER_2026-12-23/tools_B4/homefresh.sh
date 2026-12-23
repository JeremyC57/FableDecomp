# homefresh.sh KDIR.. : HEAD objects of the kits' homes for copies.py, compiled again when older than the newest FullDecomp (xh, tools/syncxh.sh)
cd LANEROOT/p9_b4; source ../p9_b4.env; export S LT FABLE_EXE=/opt/fable_retail/Fable.exe
git -C w2 fetch -q origin; bash tools/syncxh.sh
for k in "$@"; do M=$(for h in $(cat $k/homes.txt); do o=k10/g/${h}_h/$h.obj; [ -f $o ] && [ $o -nt xh/REF ] || echo $h; done); [ -n "$M" ] && python3 tools/headobj.py $M | grep -v "MATCH"; echo "HOMEFRESH $k compiled $(echo $M | wc -w)"; done
