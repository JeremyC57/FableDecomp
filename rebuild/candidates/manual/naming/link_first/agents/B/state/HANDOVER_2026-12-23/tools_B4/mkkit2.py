"""mkkit2.py: as mkkit.py, but both lists are complete (every change has its KIT and its HAND line; sr/kitlists.py). KDIR ROWS.txt HOMES.txt FAMILY : aligns the leaf relocations of HEAD's object (k10/g/<a>_h) and the new one (k10/f/<a>), reads each target in the
retail image, writes KDIR/KIT.tsv (selves of HOMES, binder lines whose target is in HOMES) and KDIR/HAND.tsv (every other respelt callee)."""
import os,re,sys,struct,collections
S=os.environ['S'];R=os.environ.get('BT',S+'/p9_b4/w2')+'/';K=S+'/p9_b4/k10/'; sys.path.insert(0,R+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
kd,rf,hf,fam=sys.argv[1:5]; rows=open(rf).read().split(); homes=set(open(hf).read().split())
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SE=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(ns)]
def rd(va):
    r=va-0x400000
    for vs,v,rs,rp in SE:
        if v<=r<v+rs: return struct.unpack_from('<I',E,rp+r-v)[0]
NZ=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)   # the hash of an anonymous namespace is the compiled file's own
def leaf(p,pre):
    pre=NZ(pre)
    secs,syms=coff(p); c=[x for x in syms.values() if x['sec']>0 and x['cls']==2 and NZ(x['name']).startswith(pre)]; c=[x for x in c if NZ(x['name'])==pre] or c
    if not c: c=[x for x in syms.values() if x['sec']>0 and x['cls']==2 and (x['name'].startswith('?'+pre+'@') or x['name'].startswith('??$'+pre+'@'))]
    if not c: c=[x for x in syms.values() if x['sec']>0 and x['cls']==3 and x['name']==pre]   # an atexit thunk is static
    if not c and pre.startswith('?'):   # HEAD's Leaf line names another class than HEAD's object (0x008D1440)
        c=[x for x in syms.values() if x['sec']>0 and x['cls']==2 and x['name'].startswith(pre[:pre.index('@')+1])]; c and print('LEAF LINE DIFFERS',p.split('/')[-1],pre,c[0]['name'])
    if len(c)!=1: raise SystemExit('leaf %s %s %s'%(p,pre,[x['name'] for x in c][:5]))
    s=secs[c[0]['sec']-1]; return c[0]['name'],[(o-c[0]['value'],syms[i]['name'],t) for o,i,t in s['rel']]
sel={l.split('\t')[0]:l.split('\t')[1] for l in open(R+'rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
own={};kit=[];hand=[];bind=collections.defaultdict(list)
for a in rows:
    n=re.search(r'^// Leaf: (\S+)',open(K+'src/%s.cpp'%a).read(),re.M)[1]
    ho=K+'g/%s_h/%s.obj'%(a,a); no=K+'f/%s/%s.obj'%(a,a)
    ht=open(K+'g/%s_h/%s.cpp'%(a,a),errors='replace').read(); m=re.search(r'^// Leaf: (\S+)',ht,re.M); hl=sel.get(a) or (m[1] if m else '')
    hn,hr=leaf(ho,hl); nn,nr=leaf(no,n); own[a]=(hn,nn)
    if len(hr)!=len(nr) or [x[0] for x in hr]!=[x[0] for x in nr]: print('RELOC MISMATCH',a,len(hr),len(nr)); continue
    seen=set()
    for (o,x,t),(o2,y,t2) in zip(hr,nr):
        if NZ(x)==NZ(y) or (x,y) in seen or x.startswith('$L') or y.startswith('$L'): continue
        seen.add((x,y)); v=rd(int(a,16)+o); v=(v+int(a,16)+o+4)&0xffffffff if t==20 else v; tg='%08x'%v
        if tg!=a and re.fullmatch('[0-9a-f]{8}',tg): bind[(tg,y)].append(a)
        hand.append((a,x,y,tg))
hand+=[(a,own[a][0],own[a][1],a) for a in rows if a in own and NZ(own[a][0])!=NZ(own[a][1]) and (a,own[a][0],own[a][1],a) not in hand]; hand.sort()
touched={x[0] for x in hand}|{r for v in bind.values() for r in v}|{a for a in rows if NZ(own[a][0])!=NZ(own[a][1])}
for a in rows:
    if a not in touched:   # the source changes but no name does: an identity pair keeps the row in the kit
        d=[{x['name'] for x in coff(q)[1].values() if x['cls']==2 and x['name']!=own[a][1] and x['name'][:1] in '?_'} for q in (K+'g/%s_h/%s.obj'%(a,a),K+'f/%s/%s.obj'%(a,a))]; c=sorted(d[0]&d[1],key=lambda n:(n!='??2@YAPAXIPAX@Z',n)); c=c or [own[a][1]]; print('identity',a,c[:1]); hand.append((a,c[0],c[0],'-'))
for a in sorted(rows): 
    if NZ(own[a][0])!=NZ(own[a][1]): kit.append((a,fam,'self','self','hand_port',own[a][1],a,''))
for (t,y),r in sorted(bind.items()):
    if (own[t][1] if t in own else sel.get(t))!=y: print('SPELLING CLASH',t,y,r)
    kit.append((t,fam,'binder','binder','hand_port',y,','.join(r),''))
open(kd+'/KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('\t'.join(x)+'\n' for x in kit))
open(kd+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in hand)); open(kd+'/own.tsv','w').write(''.join('%s\t%s\t%s\n'%(a,*own[a]) for a in rows)); print(len(kit),'kit lines',len(hand),'hand lines')
