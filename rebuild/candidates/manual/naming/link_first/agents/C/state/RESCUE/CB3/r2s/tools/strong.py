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
