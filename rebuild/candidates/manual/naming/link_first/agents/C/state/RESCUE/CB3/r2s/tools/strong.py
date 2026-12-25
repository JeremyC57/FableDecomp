# strong.py: gate step 6b (coordinator/kit/strongdef_check.py) on the objects of the check, before any kit is built: a copy or definition in a new object that cannot be linked beside the landed home.
# Reads out/rows.txt, out/src, out/PAIRS.tsv and obj/{n,h}/<row>.obj (kept by tabver.py); writes out/STRONG.txt; prints the CLASH lines
import os,re,shutil,subprocess,sys
R=os.environ['R2S']; W=os.environ['W']; LT=os.environ['LT']; os.chdir(W); sys.path[:0]=[LT+'/naming_batch']; import census_pairs as CP
ent=CP.catalog('.'); by={v.get('Source'):k for k,v in ent.items()}
rows=[r for r in open(R+'/out/rows.txt').read().split() if os.path.exists(f'{R}/obj/n/{r}.obj')]
K=R+'/kit6b'; X=R+'/out6b'
for d in (K,X): shutil.rmtree(d,ignore_errors=True); os.makedirs(d)
os.makedirs(X+'/own_head'); thin=[]
for r in rows:
    d=f'{X}/lv/{r[:2]}/{r[2:4]}/{r}'; os.makedirs(d); os.link(f'{R}/obj/n/{r}.obj',f'{d}/{r}.obj')
    if os.path.exists(f'{R}/obj/h/{r}.obj'): os.link(f'{R}/obj/h/{r}.obj',f'{X}/own_head/{r}.obj')
    c=[l for l in open(f'{R}/out/src/{r}.cpp',errors='replace').read().splitlines() if l.strip() and not l.strip().startswith('//')]; m=len(c)==1 and re.match(r'\s*#\s*include\s*"\.\./src/compiled/([^"]+)"\s*$',c[0])
    if m and m[1] in by: thin.append((r,by[m[1]]))
open(K+'/OPTION_S.tsv','w').write('thin\tparent\n'+''.join(f'{a}\t{b}\n' for a,b in thin))
P=[l.rstrip('\n').split('\t') for l in open(R+'/out/PAIRS.tsv')] if os.path.exists(R+'/out/PAIRS.tsv') else []
open(K+'/SELF_SYMBOLS.tsv','w').write(''.join(f'{p[0]}\t{p[2]}\tMATCH\n' for p in P if p[0]==p[3]))
q=subprocess.run(['python3',LT+'/coordinator/kit/strongdef_check.py',K,X]+rows,capture_output=True,text=True,env={**os.environ,'GATE_JOBS':'1','CENSUS_CACHE':os.environ['CENSUS_CACHE']})
o=[f'{r} thin of {p}' for r,p in thin]; s=open(X+'/STRONGDEF.txt').read().splitlines() if os.path.exists(X+'/STRONGDEF.txt') else []
c=[l for l in s if l.startswith('CLASH')]
open(R+'/out/STRONG.txt','w').write(q.stdout+q.stderr[-1500:]+'\n'.join(s)+'\n')
print(f'strong definitions (step 6b): {len(rows)} rows, {len(c)} clashes'+('' if 'pre-check:' in q.stdout else ' -- THE CHECK DID NOT RUN: '+q.stderr[-300:]))
for l in c: print('  '+l[:230])
shutil.rmtree(X,ignore_errors=True)

# Homes that turn from strong (NODUPLICATES) to pick-any: landed object against new object, each under its own name. Each needs a line in the kit's HOME_CHANGE.tsv and the word of main before the gate.
import struct
def sel(p,names):
    """selection of the COMDAT section that defines one of the names: 1 = NODUPLICATES, 2 = ANY; 0 = not in a COMDAT section; None = not defined"""
    b=open(p,'rb').read(); n,_,ps,ns,oh,_=struct.unpack_from('<HIIIHH',b,2); st=ps+18*ns; S={}; i=0
    while i<ns:
        q=b[ps+18*i:ps+18*i+18]; v,sc,_,cl,nx=struct.unpack_from('<IhHBB',q,8)
        nm=q[:8].rstrip(b'\0') if q[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0]
        if sc>0 and cl==3 and nx and v==0 and nm[:1]==b'.': S[sc]=b[ps+18*(i+1)+14] if struct.unpack_from('<I',b,20+oh+40*(sc-1)+36)[0]&0x1000 else 0
        elif sc>0 and cl==2 and nm.decode('latin1') in names: return S.get(sc,0)
        i+=1+nx
sys.path[:0]=[LT+'/coordinator/kit']; import home_change as HC
hc=[]; own={}
for l in open(R+'/lanes/LK2/lp4/self.tsv'): c_=l.rstrip('\n').split('\t'); own.setdefault(c_[0],c_[1])
Q=[p for p in P if p[0]==p[3]]; Q+=[[r,own[r],own[r],r] for r in rows if r in own and r not in {p[0] for p in Q}]     # renamed rows, then the rows that keep their name
for p in Q:
    a,b=(f'{R}/obj/{x}/{p[0]}.obj' for x in 'hn')
    if not(os.path.exists(a) and os.path.exists(b)): continue
    x,y=sel(a,{p[1],p[2]}),sel(b,{p[2]})
    if x in(0,1) and y==2 and not HC.kind(p[2]): hc.append((p[0],p[2]))      # deleting destructors and templates are pick-any by nature: home_change.py asks no line for them
open(R+'/out/HOME_CHANGE.tsv','w').write(''.join(f'{a}\tNODUPLICATES\tANY\t{n}\n' for a,n in hc))
print(f'homes from strong to pick-any: {len(hc)}'+(' (out/HOME_CHANGE.tsv; deleting destructors and templates are not listed; send the list to main before the gate): '+' '.join(a for a,_ in hc) if hc else ''))
