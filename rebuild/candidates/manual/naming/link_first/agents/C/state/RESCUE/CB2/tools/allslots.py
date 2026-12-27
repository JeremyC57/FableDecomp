"""allslots.py KIT.. : every slot of every class table in the draft's objects against the homes (main, 2026-12-27: step 6 names only the first wrong slot). Run vt6.sh KIT first: it finds the tables and
their addresses (r/KIT/vt6/now_ROW.txt). Prints the slots whose function has a home under another name (names of the kit from new_names.tsv or ren.txt), one line per function."""
import os,struct,re,sys,glob,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; x=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def u(v):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r<va+max(vs,rs): return struct.unpack_from('<I',x,rp+r-va)[0]
home={}
for l in open(S+'wt_coord/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); home.setdefault(q[0].lower(),[]).append(q[1])
def tables(obj):
    d=open(obj,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns; T={}
    def name(i):
        o=st+18*i
        if d[o:o+4]==b'\0\0\0\0':
            p=stb+struct.unpack_from('<I',d,o+4)[0]; return d[p:d.index(b'\0',p)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    i=0
    while i<ns:
        v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
        if sec>0 and name(i).startswith('??_7'):
            h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr=struct.unpack_from('<H',d,h+32)[0]
            T[name(i)]={(struct.unpack_from('<I',d,rr+10*j)[0]-v)//4:name(struct.unpack_from('<I',d,rr+10*j+4)[0]) for j in range(nr) if struct.unpack_from('<I',d,rr+10*j)[0]>=v}
        i+=1+aux
    return T
for K in sys.argv[1:]:
    R=L+'r/%s/'%K; new={}
    if os.path.exists(R+'new_names.tsv'): new={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(R+'new_names.tsv') if '\t' in l}
    elif os.path.exists(R+'ren.txt'): new=dict(l.strip().split('=',1) for l in open(R+'ren.txt') if '=' in l)
    bad={}; nt=ns=0; no=set()
    for f in sorted(glob.glob(R+'vt6/now_*.txt')):
        a=f[-12:-4]; par=subprocess.run(['python3',L+'r/thinp.py',K,a],capture_output=True,text=True).stdout.strip(); p=R+'e/%s.obj'%(par if par and os.path.exists(R+'e/%s.obj'%par) else a)
        if not os.path.exists(p): p=R+'cmp/%s.new.obj'%a
        if not os.path.exists(p): continue
        T=tables(p); va=dict(re.findall(r'(\?\?_7\S+) retail ([0-9a-f]{8})',open(f).read()))
        for t,sl in T.items():
            nt+=1
            if t not in va: no.add(t); continue
            for s,fn in sl.items():
                ns+=1; w=u(int(va[t],16)+4*s)
                if w is None: continue
                ad='%08x'%w; h=[new[ad]] if ad in new else [z for z in home.get(ad,[]) if z]
                if fn=='__purecall' or not h: continue
                if fn not in h and fn.replace('??_E','??_G') not in h: bad.setdefault((ad,fn,h[0]),set()).add((t,s,a))
    for (ad,fn,h),w in sorted(bad.items()): t,s,a=sorted(w)[0]; print(ad,fn,'| home',h,'| slot',s,t[:60],'rows',len({z[2] for z in w}))
    print('ALLSLOTS',K,'tables',nt,'slots',ns,'functions with another home name',len(bad),'tables without an address',len(no),sorted(no)[:3])
