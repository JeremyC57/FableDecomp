import os; os.environ['FABLE_ROOT']='LANEROOT/p9_b4/xh'  # HEAD texts and headers only (tools/syncxh.sh)
import sys,re; src=open('LANEROOT/p9_b4/x/grade_1.py').read(); src=src[:src.index('def one(a)')]; av=sys.argv[1:]; exec(src)
for a in av:
    h=g(a,'rebuild/src/compiled/'+C[a]['Source'],'h'); o=open(K+'/f/%s/out'%a).read(); n={l.split()[-1] for l in o.split('\n') if re.match(r'\s+NEQ',l)}
    print(a,'head',h[0],'NEQ gained',sorted(n-h[1]) or '-','kept',len(n&h[1]),h[2],flush=True)
