"""r.py ROW|FILE:ADDR ..: compile src/ROW.cpp, own bytes against Fable.exe, names at the relocation targets against decided.tsv, self_symbols.tsv, names.tsv"""
import sys,os,re,subprocess,struct
L='SCRATCH/lanes/CD2/'; B=L+'x24/'; os.environ['FABLE_EXE']=os.environ.get('FABLE_EXE') or subprocess.run(['bash','-c','source %sht.sh >/dev/null 2>&1; echo $FABLE_EXE'%L],capture_output=True,text=True).stdout.strip()
sys.path.insert(0,L+'x5'); import fn
FL=dict(l.rstrip('\n').split('\t') for l in open(B+'flags.tsv')); NM={}
K={}
for f in ('tree/rebuild/oracles/reloc_bindings.tsv',):
    for l in open(L+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1:
            for i in (0,1):
                m=re.match(r'^(?:0x)?([0-9a-fA-F]{8})$',q[i])
                if m: K.setdefault(m[1].lower(),set()).add(q[1-i])
for l in open(L+'tree/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); K.setdefault(q[0].lower(),set()).add(q[1])
DD=dict(l.rstrip('\n').split('\t')[:2] for l in open(B+'decided.tsv'))
def cc(a):
    q=subprocess.Popen(a,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,start_new_session=True)
    try: return q.communicate(timeout=25)[0]
    except subprocess.TimeoutExpired: os.killpg(q.pid,15); q.communicate(); return 'HANGS'
h=lambda n:re.sub(r'\?A0x[0-9a-f]*@@','?A0x@@',n).replace('??_E','??_G')
for a in sys.argv[1:]:
    r=a[-8:]; p=a.split(':')[0]; p=B+f'src/{r}.cpp' if p==r else p
    t=open(p,encoding='latin-1').read(); s=re.search(r'^// Leaf: *(\S+)',t,re.M); s=DD.get(r) or (s and '@' in s[1] and s[1].endswith('Z') and s[1]) or min(K.get(r,{'?'})); o=B+f'obj/n/{r}.obj' if p.startswith(B+'src/') else p[:-4]+'.obj'
    c=cc(['bash',B+'cc.sh',p,o]+FL.get(r,'/O2 /Oy').split())
    if not os.path.exists(o): print(r,'NO OBJECT\n','\n'.join(x.split('CD2')[-1][:260] for x in c.split('\n')[:4])); continue
    b=open(o,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; Y=[];i=0
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,se,ty,cl,au=struct.unpack_from('<IhHBB',x,8); Y.append((nm,se,cl,ty)); i+=1+au
    own=[y[0] for y in Y if y[1]>0 and y[2] in(2,3) and y[3]==0x20 and h(y[0])==h(s)]
    if not own:
        print(r,'OWN NAME GONE; functions:',*[y[0][:170] for y in Y if y[1]>0 and y[3]==0x20][:12],sep='\n   ',); continue
    d,R=fn.fn(o,own[0]); e=bytearray(fn.rd(int(r,16),len(d)+16)); d0=bytearray(d); e0=bytes(e)
    for q,_,ty in R:
        for z in(d0,e): z[q:q+4]=b'\0'*4
    k=next((i for i in range(len(d0)) if d0[i]!=e[i]),None); tail=e0[len(d):len(d)+4].hex()
    print(r,len(d),'EQUAL' if k is None else 'DIFF +%x'%k,'after',tail,'| defines',sum(1 for y in Y if y[1]>0 and y[3]==0x20 and y[2]==2),c.strip()[:300] if 'warning' in c or 'error' in c else '')
    if k is None:
        for q,nm,ty in R:
            v=struct.unpack_from('<i',e0,q)[0]; ad=struct.unpack_from('<i',d,q)[0]; x=(v-ad)&0xffffffff if ty!=20 else (v+int(r,16)+q+4-ad)&0xffffffff if 0 else (v+int(r,16)+q+4)&0xffffffff if ty==20 else 0
            x='%08x'%x; want={DD[x]} if x in DD else K.get(x,set())
            if nm[0]=='$' or nm.startswith(('.','??_C','__real')): continue
            if not any(h(w)==h(nm) for w in want): print('   ',x,nm[:200],'<>',[w[:200] for w in sorted(want)][:3])
