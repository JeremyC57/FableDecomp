# sight.py KIT [readme]: copies that differ from a landed home which pk_all.py sees only since 446310fced (the home's name stands in its `// Leaf:` line alone): in the kit's new objects, not changed by the kit. Run in a tree at 3244233fb4 or later with PK_LEAF_INDEX set. With `readme` the list goes into the README.
import sys,os,subprocess,re,collections
L=os.environ['L'];K=sys.argv[1];O=f'{L}/b/{K}';os.chdir(os.environ['W']);PK=os.environ['LT']+'/pk_all/pk_all.py'; sys.path[:0]=[os.environ['LT']+'/naming_batch']
import decl_check as DC
own=[l.split('\t')[:2] for l in open(O+'/OWNERS.tsv').read().splitlines()[1:]]; IX=dict(l.rstrip('\n').split('\t') for l in open(os.environ['PK_LEAF_INDEX']))
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),[(o,y[j]['name']) for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
S=collections.defaultdict(list); ch=[]; eq=0
for a,leaf in own:
    r=subprocess.run(['python3','-I','-B',PK,f'{O}/_work/obj/{a}.new.obj',a,'--leaf='+leaf,'--tsv',f'--nohome={L}/in/{K}/nh.tsv'],capture_output=True,text=True)
    if 'Traceback' in r.stderr or not r.stdout.strip(): sys.exit(f'PK_ALL FAILED {a}: '+r.stderr[-300:])
    r=r.stdout
    R=[l.split('\t') for l in r.splitlines() if l and l[0]!='#']; x=y=None
    for q in R:
        if q[-1] not in IX: continue
        if q[0]=='EQ': eq+=1
        if q[0] in('NEQ','NEQ_AMBIG'):
            if x is None: x,y=g(f'{O}/_work/obj/{a}.head.obj'),g(f'{O}/_work/obj/{a}.new.obj')
            (S[(q[-1],IX[q[-1]])] if x.get(q[-1])==y.get(q[-1]) else ch).append(a if x.get(q[-1])==y.get(q[-1]) else (a,q[-1]))
print(K,len(own),'rows: copies of the newly seen homes: equal',eq,'; differing, unchanged by the kit',sum(map(len,S.values())),'of',len(S),'functions; differing and changed by the kit',len(ch),ch[:10])
for (s,h),v in sorted(S.items(),key=lambda z:-len(z[1])): print('  ',h,s[:120],len(v),' '.join(sorted(set(v)))[:120])
if 'readme' in sys.argv:
    p=f"{os.environ['KITS']}/{K}/README.md"; t=open(p).read(); T='## Copies of homes that gate step 5 sees since 2026-12-23\n'
    t=re.sub(re.escape(T)+r'.*?(?=\n## )','',t,flags=re.S).replace('\n\n\n','\n\n')
    x=T+f'\nGate step 5 did not see the landed homes whose name stands only in the `// Leaf:` line of their source (A, 446310fced). The step was run again on the kit\'s objects with the new `pk_all.py`: {eq} copies of such homes are equal'
    x+=(', none differs.\n' if not S else '. These differ, unchanged by this kit (the object of HEAD has the same copy):\n\n| Copy | Home | Rows |\n|---|---|---|\n'+''.join(f"| `{s}` | 0x{h.upper()} | {len(set(v))}: {' '.join('0x'+a.upper() for a in sorted(set(v)))} |\n" for (s,h),v in sorted(S.items(),key=lambda z:-len(z[1]))))
    assert not ch; i=t.index('\n## Landing'); open(p,'w').write(t[:i].rstrip('\n')+'\n\n'+x+t[i:])
