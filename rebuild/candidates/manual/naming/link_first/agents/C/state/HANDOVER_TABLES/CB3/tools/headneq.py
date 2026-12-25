# headneq.py [-o DIR] ROW|ROW=SRC ...: compile the row (HEAD text of $L/ht, or SRC) with its flags; list the copies that differ from their home, USED when another section of the object refers to them
import os,sys,re,subprocess
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); T=f'{L}/nv/hn'; os.makedirs(T,exist_ok=True); S={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    c=l.rstrip('\n').split('\t'); S.setdefault(c[0],c[1] if len(c)>1 else '')
for a in sys.argv[1:]:
    r,_,q=a.partition('='); s=q or 'rebuild/src/compiled/'+ent[r]['Source']; t=open(s,encoding='utf-8',errors='replace',newline='').read().replace('\r\n','\n'); fl=(ent[r].get('CompilerFlags') or '').split()
    c=f'{T}/{r}.cpp'; o=f'{T}/{r}.obj'; open(c,'w').write(t.replace('"../src/','"'+os.getcwd()+'/rebuild/src/'))
    if os.path.exists(o): os.remove(o)
    e=subprocess.run(['nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py',c,o]+fl,capture_output=True,text=True)
    if not os.path.exists(o): print(r,'NO OBJECT',(e.stdout+e.stderr)[-300:]); continue
    m=re.findall(r'^// Leaf:\s*(\S+)',t,re.M); me=S.get(r) or (m[0] if m else 'x')
    pk=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,r,'--leaf='+me,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.splitlines()
    sc,sy=DC.read(o); ref=set()
    for k,i in DC._key(sc).items():
        if k[1].startswith('.debug'): continue
        for of,j,ty in sc[i]['rel']:
            n=sy[j]['name']; n=n.replace('??_E','??_G',1) if n.startswith('??_E') else n
            if n!=k[2]: ref.add(n)
    z=[l.split('\t') for l in pk if l.startswith('NEQ')]
    print(r,'neq',len(z)); [print('   ','USED' if x[-1] in ref else '-',x[2],x[5],x[6],x[-1][:130]) for x in z]
