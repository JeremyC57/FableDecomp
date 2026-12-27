# heads.sh : HEAD objects of all landed definers of the 174 constructors into r/AIS/hd (wt_cb2_g, read only)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; cd $S/wt_cb2_g; export HT=$S/wt_cb2_g W=$S/wt_cb2_g FABLE_ROOT=$S/wt_cb2_g LT; O=$L/r/AIS/hd; mkdir -p $O
python3 - $O $(cat $L/r/AIS/def_rows.txt) <<'P'
import sys,os
R=sys.argv[2:]; sys.argv=sys.argv[:2]; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools')
import cmpcopies as C
n=0
for a in R:
    try: o=C.cc(a,'head')
    except Exception as e: o=None; print(a,'ERR',e)
    n+=bool(o and os.path.exists(o))
print('HEADS',n,'of',len(R))
P
