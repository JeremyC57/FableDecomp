# rengate.py <head lvw root> <new lvw root> <rows.txt> <out RENAME_MAP.tsv>: per row, the HEAD->new rename map (base-ctor respell rules) and
# objmap.py's verdict; writes RENAME_MAP.tsv (binder, target, old, new) lines for every renamed symbol the row references or defines.
import sys,os,re,glob,subprocess
A=os.environ['A']; sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI
hr,nr,rows,out=sys.argv[1:5]
def rule(s,nested):
    t=s.replace('??0CModeStandBase@@QAE@PAVCThing@@@Z','??0CModeStandBase@@QAE@AAVCThing@@@Z')
    if os.environ.get('NOBASE'): return t
    t=t.replace('??0CModeBase@@QAE@PAVCThing@@@Z','??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z').replace('??0CModeBase@@QAE@AAVCThing@@@Z','??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z')
    if nested: t=re.sub(r'(?<=[?@_0-9A-Z])CModeBase@@','CModeBase@CTCCreatureModeManager@@',t) if not t.startswith('??0CModeBase@CTCCreatureModeManager') else t
    return t
lines=['binder\ttarget\told\tnew']; res={}
targets={'??0CModeStandBase':'00861e00','??0CModeBase':'0073eac0'}
for a in open(rows).read().split():
    h=glob.glob(f'{hr}/**/{a}/{a}.obj',recursive=True); n=glob.glob(f'{nr}/**/{a}/{a}.obj',recursive=True)
    if not h or not n: res[a]='NOOBJ'; print(a,'NOOBJ'); continue
    nested='class CTCCreatureModeManager { public: struct CModeBase; };' in open(os.environ.get('RUNROWS',A+'/runs/basectors/rows')+f'/{a}.cpp').read()
    _,syms=RI.coff_read(h[0]); mp={}
    for v in syms.values():
        s=v['name']; t=rule(s,nested)
        if t!=s: mp[s]=t
    r=subprocess.run(['python3',A+'/tools/objmap.py',h[0],n[0]]+[f'{k}={v}' for k,v in mp.items()],capture_output=True,text=True).stdout.strip()
    res[a]=r; print(a,r,len(mp),flush=True)
    for k,v in sorted(mp.items()):
        tg=next((t for p,t in targets.items() if k.startswith(p+'@@')),'-')
        lines.append(f'{a}\t{tg}\t{k}\t{v}')
open(out,'w').write('\n'.join(lines)+'\n')
