# neqold.py KIT [readme]: the copies that differ from their landed home in HEAD's object and in the kit's object alike (gate step 5: "owners' NEQ copies their HEAD objects also have, unchanged"); `readme` writes the table before ## Landing
import sys,os,subprocess,collections,re; L=os.environ['L'];K=sys.argv[1];O=f'{L}/b/{K}';D=f"{os.environ['KITS']}/{K}";os.chdir(os.environ['W'])
PK=os.environ['LT']+'/pk_all/pk_all.py'; DB=os.environ['LT']+'/coordinator/kit/debt_changed.py'; own=[l.split('\t')[:2] for l in open(O+'/OWNERS.tsv').read().splitlines()[1:]]
def pk(a,leaf,w):
    r=subprocess.run(['nice','python3','-I','-B',PK,f'{O}/_work/obj/{a}.{w}.obj',a,'--leaf='+leaf,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables','--class-tables'],capture_output=True,text=True)
    if not r.stdout.strip(): sys.exit(f'PK_ALL FAILED {a} {w}: '+r.stderr[-300:])
    return [l.split('\t') for l in r.stdout.splitlines() if not l.startswith('#')]
T=collections.OrderedDict(); n=0
for a,leaf in own:
    N={r[-1]:r for r in pk(a,leaf,'new') if r[0] in('NEQ','NEQ_AMBIG')}
    if not N: continue
    H={r[-1] for r in pk(a,leaf,'head') if r[0] in('NEQ','NEQ_AMBIG')}; old=sorted(set(N)&H); od=f'{O}/_work/debtcmp'; os.makedirs(od,exist_ok=True)
    j=subprocess.run(['python3',DB,D,a,f'{O}/_work/obj/{a}.new.obj',f'{O}/_work/obj/{a}.head.obj',od],input='\n'.join(old)+'\n',capture_output=True,text=True); ch=set(j.stdout.split('\n'))
    for s in old:
        if s in ch: continue
        n+=1; T.setdefault((s,N[s][2]),[]).append(a)
    print(a,[(s[:60],N[s][2],N[s][1:8]) for s in N][:4])
print(K,n,'unchanged differing copies')
if 'readme' in sys.argv:
    h='## Copies that differ from their landed function at HEAD already\n'; b=h+'\n'+(f'The kit changes none of these {n} copies. They come from classes in the rows that this kit does not touch; what they do differently was not run.\n\n| Copy | Landed function | Rows |\n|---|---|---|\n'+''.join(f"| `{s}` | 0x{t.upper()} | {len(r)}: {' '.join('0x'+x.upper() for x in r)} |\n" for (s,t),r in T.items()) if n else 'None in the rows of this kit.\n')+'\n'
    p=D+'/README.md'; t=open(p).read(); t=re.sub(re.escape(h)+r'.*?(?=^## )','',t,flags=re.S|re.M); i=t.index('## Landing'); open(p,'w').write(t[:i]+b+t[i:])
