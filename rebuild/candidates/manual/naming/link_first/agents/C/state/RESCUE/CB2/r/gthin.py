# gthin.py KIT.. : adds the slot-0 homes of gthin.tsv to the kits as thin rows (e/ROW.cpp, in.txt, HAND0.tsv, new_names.tsv)
import sys,os,re,subprocess,shutil
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2/'; G=S+'/wt_cb2_g'; done=set(sys.argv[1].split(',')) if ',' in sys.argv[1] else set()
F={l.strip()[-12:-4]:l.strip() for l in open(L+'r/files.txt') if l.strip().endswith('.cpp') and '/src/compiled/' in l}
git=lambda *a:subprocess.run(['git','-C',G,*a],capture_output=True).stdout.decode('latin-1').replace('\r\n','\n')
self_={q[0]:q[1] for q in (l.split('\t') for l in git('show','HEAD:rebuild/oracles/self_symbols.tsv').split('\n')) if len(q)>1}
pdb={}
for n,f in (('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv'),('Ego_d.pdb','egod_carved_names.tsv')):
    for l in open(L+'tt/act2/vt/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        for x in q[1:]:
            if x.startswith('??_G'): pdb.setdefault(x,[]).append(n)
seen=set(); nopdb=[]
for K in sys.argv[1:]:
    R=L+'r/%s/'%K; tab={}
    for l in open(R+'slot0.log'):
        m=re.search(r'\?\?_7(\S+?)@@6B@ retail (\w{8})',l)
        if m: tab[m[1]]=m[2]
    TR=dict(re.findall(r'(?m)^([0-9a-f]{8}) EQUAL (\S+)',''.join(open(R+f).read() for f in ('try.out','tall.out') if os.path.exists(R+f))))
    H=open(R+'HAND0.tsv').read(); I=set(open(R+'in.txt').read().split()); N=open(R+'new_names.tsv').read(); n=0
    for l in open(R+'gthin.tsv'):
        a,p,leaf,ok,bad=l.rstrip('\n').split('\t'); c=leaf[4:leaf.index('@@')]
        if a in seen: print(K,a,'already in another kit'); continue
        seen.add(a); ok=ok.split()
        if '006f5c10' in ok: p='006f5c10'
        src=open(R+'e/%s.cpp'%p,encoding='latin-1').read(); pl=(re.search(r'^// Leaf: (\S+)',src,re.M) or [0,None])[1] or dict(l.split('\t')[:2] for l in N.split('\n') if l).get(p) or self_.get(p) or TR[p]; pn=re.match(r'// (.*?)(?: --|\()',src); assert not re.search(r'^#include "\.\./src/compiled',src,re.M),(a,p)
        m=re.match(r'\?\?0(\w+)@@',pl); m2=re.match(r'\?(\w+)@(\w+)@@',pl)
        what='the constructor' if m and 'ABV0@@Z' not in pl else 'the copy constructor' if m else '%s::%s'%(m2[2],m2[1]) if m2 else 'the row'
        o=subprocess.run(['python3',L+'tools/eqretail.py',R+'e/%s.obj'%p,a,'^'+re.escape(leaf)],capture_output=True,text=True).stdout; sz=int(re.search(r' (\d+) EQ',o)[1])
        sets=sorted(set(pdb.get(leaf,[])),reverse=True); assert leaf in pdb or nopdb.append(a) is None
        t='''// %s::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the destructor, then operator delete when bit 0 of flags is set; returns this
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall, `ret 4`; slot 0 of the class table 0x%s (RTTI .?AV%s@@). Name: %s.
// Unit (account C, 2026-12-25): the file of %s 0x%s, whose object emits the class table and with it this function (no code of its own).
#include "..%s"
'''%(c,leaf,a.upper(),sz,tab[c].upper(),c,', '.join(sets) if sets else 'the class name of the RTTI',what,p.upper(),F[p][len('rebuild'):])
        open(R+'e/%s.cpp'%a,'w').write(t)
        if a not in I: I.add(a); H+='\t'.join((a,self_.get(a,'?'),leaf,a))+'\n'; N+='%s\t%s\n'%(a,leaf); n+=1
        if a not in self_: print('NO SELF',a)
    open(R+'in.txt','w').write('\n'.join(sorted(I))+'\n'); open(R+'HAND0.tsv','w').write(H); open(R+'new_names.tsv','w').write(N); print(K,'added',n,'rows now',len(I))
print('no PDB',len(nopdb),' '.join(nopdb))
