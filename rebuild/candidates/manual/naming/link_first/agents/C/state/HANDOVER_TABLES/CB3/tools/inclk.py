# inclk.py KIT 'thin:parent ...': rows that include an edited unit of KIT, HEAD's text against the kit's: every section but debug data, and differing copies
import os,re,subprocess,sys
L=os.environ['L'];LT=os.environ['LT'];W=os.environ['W'];os.chdir(W); sys.path[:0]=[LT+'/naming_batch']
import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); K=sys.argv[1]; ST=os.environ['KITS']+'/'+K+'/stage/rebuild/'; O=L+'/nv/inc_'+sys.argv[1]+'/'
PAR=dict(x.split(':') for x in sys.argv[2].split()); os.makedirs(O,exist_ok=True)
S={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); S.setdefault(c[0],c[1] if len(c)>1 else '')
def comp(r,tag):
    t=open('rebuild/src/compiled/'+ent[r]['Source'],encoding='utf-8',errors='replace',newline='').read(); p=PAR[r]; inc='../src/compiled/'+ent[p]['Source']; assert t.count('"'+inc+'"')==1
    t=t.replace('"'+inc+'"','"'+(ST if tag=='n' else W+'/rebuild/')+'src/compiled/'+ent[p]['Source']+'"')
    c=O+f'{r}.{tag}.cpp'; o=O+f'{r}.{tag}.obj'; open(c,'w',newline='').write(t); env=dict(os.environ)
    if tag=='n': env['FABLE_HDR_OVERLAY']=ST+'include'
    if os.path.exists(o): os.remove(o)
    e=subprocess.run(['nice','-n','12','python3','-I',LT+'/c32x/fx/cc.py',c,o]+(ent[r].get('CompilerFlags') or '').split(),capture_output=True,text=True,env=env)
    assert os.path.exists(o),(r,tag,e.stdout[-600:],e.stderr[-300:]); return o
def secs(o):
    sc,sy=DC.read(o); d={}
    for k,i in DC._key(sc).items():
        if k[1].startswith('.debug') or k[1]=='.drectve': continue
        s=sc[i]; b=next(s[x] for x in('data','raw','bytes') if x in s); d[k[1:]]=(bytes(b),tuple((of,re.sub(r'^(\$[A-Z]+)\d+$',r'\1',sy[j]['name']),ty) for of,j,ty in s['rel']))
    return d
def neq(o,r):
    return sorted(l.split('\t')[-1] for l in subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,r,'--leaf='+S[r],'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.splitlines() if l.startswith('NEQ'))
for r in PAR:
    h,n=comp(r,'h'),comp(r,'n'); a,b=secs(h),secs(n); me=[k for k in b if k[1]==S[r]]
    print(r,S[r],'own','same' if me and a.get(me[0])==b[me[0]] else 'DIFF',len(b.get(me[0],(b'',))[0]) if me else '-')
    print('   gone',[k for k in a if k not in b]); print('   new',[k for k in b if k not in a]); print('   changed',[(k,len(a[k][0]),len(b[k][0])) for k in b if k in a and a[k]!=b[k]])
    for k in b:
        if k in a and a[k]!=b[k] and k[1].startswith('?Read'): print('   ',a[k][0]==b[k][0],[(x,y) for x,y in zip(a[k][1],b[k][1]) if x!=y])
    print('   differ from home: HEAD',neq(h,r),'now',neq(n,r))
