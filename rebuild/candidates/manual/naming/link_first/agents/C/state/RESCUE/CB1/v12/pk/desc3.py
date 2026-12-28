"""desc3.py KIT FOLDER: k/KIT/DESCRIPTIVE.tsv and k/KIT.spec.tsv for a libpk list kit; class, function and role from the row's first comment line, table slots read in Fable.exe"""
import os,re,sys,glob,struct
L=os.environ['L']; K,D=sys.argv[1:3]; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
S=[struct.unpack_from('<IIII',b,o+40*i+8) for i in range(ns)]
def rd(a):
    for vs,va,rs,ro in S:
        if va+0x400000<=a<va+0x400000+rs: return struct.unpack_from('<I',b,ro+a-va-0x400000)[0]
T={}   # table -> length: starts of the audio library's tables that code stores, from A's list and the kits' slot lists
for f in glob.glob(L+'/v12/kt/C_PK*.new.txt')+glob.glob(L+'/v12/pk2/tabs.tsv')+glob.glob(L+'/v12/pkl/xtabs.tsv')+[L+'/v12/pk/alltabs.lst']:
    for l in open(f,errors='replace'):
        for x in re.findall(r'\b012[b][0-9a-f]{4}\b',l): T[int(x,16)]=1
st=sorted(T); slot={}
for i,t in enumerate(st):
    e=min(t+72,st[i+1] if i+1<len(st) else t+72)
    for k in range(0,(e-t)//4):
        v=rd(t+4*k); 
        if not v or not 0x401000<=v<0x1229000: break
        slot.setdefault('%08x'%v,[]).append((k,t))
DN={}
for l in open(H+'/rebuild/oracles/descriptive_names.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: DN[q[0].replace('0x','').lower()]=q[1]
own={}
for l in open(L+'/k/%s/HAND.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: own[q[0]]=(q[1],q[2])
de=['action\taddress\tsymbol\tbasis\tnote']; sp=[]; bad=[]
for a in sorted(own):
    ol,n=own[a]
    if a>='01200000' or (ol==n and a in DN and DN[a]==n): continue
    if n.startswith('??_7'): continue
    h=open(D+'/src/%s.cpp'%a,encoding='latin-1').readline().strip(); m=re.match(r'// (.*?) -- (.*)',h)
    if not m and n.startswith('??_G'):
        x=re.match(r"// (.*?)(?:'s deleting destructor|::`scalar deleting destructor'| deleting destructor)",h)
        if x: m=(0,x[1]+'::`scalar deleting destructor\'','calls the destructor and frees the object when bit 0 is set')
    if ol==n and a not in DN: continue
    if not m: bad.append((a,n[:90],h[:80])); continue
    c1=re.sub(r"`\(unsigned int\)$|(?<=')\(unsigned int\)$",'',m[1]); y=re.match(r'(\S.*?): the (deleting destructor|destructor|constructor|default constructor)$',c1)
    if y: z=re.sub(r'<.*','',y[1]).split('::')[-1]; c1=y[1]+'::'+{'deleting destructor':"`scalar deleting destructor'",'destructor':'~'+z}.get(y[2],z)
    m=(0,c1,m[2])
    c,role=m[1],re.sub(r'\s+',' ',m[2])[:170].rstrip(); f=re.sub(r'\(.*','',c) if '`' not in c else c; i=f.rfind('::'); cl,fn=(f[:i],f[i+2:].replace('scalar deleting destructor','scalar_deleting_destructor')) if i>0 else ('global',f)
    sl=', '.join('slot %d of table 0x%08X'%x for x in slot.get(a,())[:4])
    x='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d; '+(sl+'; ' if sl else '')+role; old=DN.get(a)
    if re.search(r'Unproven|_00c[0-9a-f]{5}',n+role): bad.append((a,'ADDRESS OR UNPROVEN',n[:90],role[:80]))
    de.append('\t'.join(('replace' if old else 'add',a,n,'style',x+('; was:'+old if old else '')))); sp.append('\t'.join((a,cl,fn,x[:230]+'; the compiled name of the row is '+n)))
ct=open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r','')
def cat(a): i=ct.find("Address = '%s'"%a); m=re.search(r"CompilerFlags = '([^']*)'",ct[i:ct.index('\n    }',i)]); return m[1] if m else '-'
fw=lambda a:' '.join(['/O2','/Oy','/W3']+[y for y in open(D+'/flags/'+a).read().split() if y not in('/O2','/Oy','/W3')])   # 2026-12-28: what the draft was compiled with
fl=['%s\t=flags\t%s\t%s'%(a,cat(a),fw(a)) for a in sorted(os.listdir(D+'/flags')) if fw(a).split()!=(cat(a) if cat(a)!='-' else '/O2 /Oy /W3').split()] if os.path.isdir(D+'/flags') else []
open(L+'/k/%s/DESCRIPTIVE.tsv'%K,'w').write('\n'.join(de)+'\n'); open(L+'/k/%s.spec.tsv'%K,'w').write('\n'.join(sorted(sp+fl))+'\n'); print(K,'lines',len(de)-1,'replace',sum(x.startswith('replace') for x in de),'flags',len(fl)); [print('LOOK',*x) for x in bad]
