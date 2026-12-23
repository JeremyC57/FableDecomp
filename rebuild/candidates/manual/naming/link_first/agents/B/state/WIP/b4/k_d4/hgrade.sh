cd /opt/fable_lane/p9_b4; exec 8>w2.lock; flock 8; bash tools/throw.sh >/dev/null; source ../p9_b4.env; export S W FABLE_ROOT=$PWD/w2
cat > x/hg.py <<'P'
import sys,re; src=open('/opt/fable_lane/p9_b4/x/grade_1.py').read(); src=src[:src.index('def one(a)')]; av=sys.argv[1:]; exec(src)
for a in av:
    h=g(a,'rebuild/src/compiled/'+C[a]['Source'],'h'); o=open(K+'/f/%s/out'%a).read(); n={l.split()[-1] for l in o.split('\n') if re.match(r'\s+NEQ',l)}
    print(a,'head',h[0],'NEQ gained',sorted(n-h[1]) or '-','kept',len(n&h[1]),h[2],flush=True)
P
git -C w2 log -1 --format=%h; python3 x/hg.py $(cat k10/rows_d4.txt); echo HG_DONE
