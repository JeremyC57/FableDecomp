# stale.py gNN : is the group still built on HEAD? rows whose landed source / test changed since the group's HEAD payload, and shared
# headers changed since the commit recorded at its gates. Prints STALE lines; exit 1 when stale.
import os,sys,json,subprocess,glob
S=os.environ['S']; g=sys.argv[1]; G=f'{S}/naming/{g}'; R='/home/user/FableDecomp'; bad=0
for e in json.load(open(G+'/head/payload.json'))['result']['authored']:
    a=e['address']; f=glob.glob(f'{R}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')
    if len(f)!=1 or open(f[0],encoding='utf-8').read()!=e['source_cpp']: print('STALE row',a); bad+=1
h=open(G+'/HEAD_AT_GATES.txt').read().strip()
d=subprocess.run(['git','-C',R,'diff','--name-only',h,'HEAD','--','rebuild/include'],capture_output=True,text=True).stdout.split()
if d: print('STALE headers since',h[:10],':',' '.join(d[:6]),f'({len(d)} files)'); bad+=1
print('fresh' if not bad else 'STALE'); sys.exit(1 if bad else 0)
