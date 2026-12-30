# after the trial: 009b02e0 without FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR (coordinator, 30 Dec 22:03), both copies of the text; then this row and its thin row 009b9270 again
cd SCRATCH/swarm/names1d; source ./e8.sh; export PYTHONPATH=$PWD
for f in w/$K/rebuild/src/compiled/00/9b/*_009b02e0.cpp in/$K/src/009b02e0.cpp; do python3 - $f <<'P'
import sys
p=sys.argv[1]; t=open(p,'rb').read(); l=b'#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n'; assert t.count(l)==1; e=t.endswith(b'\n'); u=t.replace(l,b''); assert u.endswith(b'\n')==e; open(p,'wb').write(u); print(p[-20:],len(t),len(u),'newline at end',e)
P
done
cmp w/$K/rebuild/src/compiled/00/9b/*_009b02e0.cpp in/$K/src/009b02e0.cpp && echo same text
cat >> fz.py <<'P'
E('009b02e0',('#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n',''),head=False)   # no effect in this object (measured, 30 Dec)
P
printf '009b02e0\n' > w/two.rows; python3 -B sample.py w/two.rows w/$K w/$K/one | tail -1; cp w/$K/one/obj/009b02e0.obj w/thin/obj/009b9270.obj 2>/dev/null
cat w/thin.txt | tr ' ' '\n' | grep 9b9270; bash ../tool/retail.sh $K w/$K/one/src w/$K/one/obj w/two.rows chk/NAMES.anon.tsv chk/NAMES.anon.tsv.sym | tail -2
python3 -B testchk.py w/two.rows w/$K/one/obj w/two.tests w/$K | tail -1; python3 -B usednow.py w/$K w/two.rows | tail -2; python3 -B usedeq.py w/$K w/two.rows | tail -1; echo FIX2E0DONE
