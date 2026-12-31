"""dryin.py KIT : the input of swarm/names1/dry.sh out of a lane 2 folder: dry/KIT/in (src tests hdr rows.txt HAND.tsv KIT.tsv HDRPATH.tsv NEW BASE.tsv and the tables of extra/KIT) and dry/KIT/obj/obj (trial objects of copychk.sh).
The names come from r/AH_KIT (ahead.sh runs first). BASE.tsv = r/KIT/DRYBASE.tsv: sha1 of every source and header of the kit at the head it was last laid on; `dryin.py KIT base` writes it for the present head."""
import sys,os,shutil,subprocess,hashlib,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; C=S+'wt_coord'; K=sys.argv[1]; R=L+'r/%s/'%K; Q=L+'r/AH_%s/'%K; O=L+'dry/%s/'%K; I=O+'in/'; X=L+'extra/%s/'%K
sh=lambda *c:subprocess.run(c,cwd=C,capture_output=True).stdout
rows=open(R+'in.txt').read().split(); src={l[-12:-4]:l for l in sh('git','ls-files','rebuild/src/compiled').decode().split('\n') if l.endswith('.cpp')}
hd=sorted(os.path.relpath(d+'/'+f,R+'inc') for d,_,fs in os.walk(R+'inc') for f in fs if f.endswith('.h')); P=[src[a] for a in rows]+['rebuild/include/'+h for h in hd]
def blob(p):
    r=subprocess.run(['git','show','HEAD:'+p],cwd=C,capture_output=True); return r.stdout if r.returncode==0 else None
B={p:blob(p) for p in P}; now={p:hashlib.sha1(b).hexdigest() if b is not None else '-' for p,b in B.items()}
if sys.argv[2:]==['base']: open(R+'DRYBASE.tsv','w').write(''.join('/%s\t%s\n'%x for x in now.items())); print('DRYBASE',K,len(now),'files at',sh('git','log','-1','--format=%h').decode().strip()); sys.exit()
if not os.path.exists(R+'DRYBASE.tsv'): sys.exit('DRYIN STOP no DRYBASE.tsv: read what moved since the kit was laid, then `dryin.py %s base`'%K)
shutil.rmtree(O,ignore_errors=True)
for d in ('src','tests','hdr'): os.makedirs(I+d)
os.makedirs(O+'obj/obj'); os.makedirs(O+'obj/src'); N=lambda b:b.replace(b'\r\n',b'\n')
for a in rows:
    t=open(R+'e/%s.cpp'%a,'rb').read() if os.path.exists(R+'e/%s.cpp'%a) else B[src[a]]
    open(O+'obj/src/%s.cpp'%a,'wb').write(t)
    if N(t)!=N(B[src[a]]): open(I+'src/%s.cpp'%a,'wb').write(t)
    if os.path.exists(R+'cc/new/%s.obj'%a): shutil.copy(R+'cc/new/%s.obj'%a,O+'obj/obj/')
    else: print('DRYIN no trial object',a)
for f in glob.glob(R+'et/*.cpp'): shutil.copy(f,I+'tests/')
for h in hd:
    b=os.path.basename(h)
    if os.path.exists(I+'hdr/'+b): sys.exit('DRYIN STOP two headers named '+b)
    shutil.copy(R+'inc/'+h,I+'hdr/'+b)
w=lambda f,t: open(I+f,'w').write(t)
w('HDRPATH.tsv',''.join('%s\trebuild/include/%s\n'%(os.path.basename(h),h) for h in hd)); new=['rebuild/include/'+h for h in hd if B['rebuild/include/'+h] is None]; new and w('NEW','\n'.join(new)+'\n')
w('rows.txt','\n'.join(rows)+'\n'); shutil.copy(R+'DRYBASE.tsv',I+'BASE.tsv')
ss={q[0]:q[1] for q in (l.split('\t') for l in open(C+'/rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
ren=dict(l.rstrip('\n').split('=',1) for l in open(Q+'ren.txt') if '=' in l); own={q[0]:q[1] for q in (l.rstrip('\n').split('\t') for l in open(Q+'HAND0.tsv',errors='replace')) if len(q)==4 and q[0]==q[3]} if os.path.exists(Q+'HAND0.tsv') else {}
pr=[l.rstrip('\n') for l in open(Q+'b_pairs.tsv',errors='replace') if l.strip()]; H=[(a,own.get(a) or ss.get(a,''),n,a) for a,n in sorted(ren.items()) if (own.get(a) or ss.get(a,''))!=n]
w('HAND.tsv','owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in H)+''.join(x+'\n' for x in pr))
w('KIT.tsv','address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\t%s\tself\tself\thand_port\t%s\t%s\t\n'%(a,K,ren.get(a) or ss.get(a,''),a) for a in rows))
# 2026-12-31 (C_ONE_13): the own names that go, and their table lines, so that orph.sh sees them; spellings that go in a respelled call only are known after the pack (TABLE_CHANGES.tsv), so the orphan check runs on the packed kit too
G={o:a for a,o,n,_ in H if o}; w('RENAMED.tsv','old_symbol\ttarget\n'+''.join('%s\t%s\n'%x for x in G.items())); w('SELF_SYMBOLS.tsv',''.join('%s\t%s\n'%(a,ren.get(a) or ss.get(a,'')) for a in rows))
w('TABLE_CHANGES.tsv','action\tsymbol\ttarget\twitness\tnote\n'+''.join('delete\t%s\t%s\t%s\tdraft: the own name goes\n'%tuple(q[:3]) for q in (l.rstrip('\n').split('\t') for l in open(C+'/rebuild/oracles/reloc_bindings.tsv',errors='replace')) if len(q)>2 and G.get(q[0])==q[1]))
for f in (glob.glob(X+'*.tsv')+glob.glob(X+'*.txt') if os.path.isdir(X) else []): shutil.copy(f,I)
print('DRYIN',K,'rows',len(rows),'texts',len(os.listdir(I+'src')),'tests',len(os.listdir(I+'tests')),'headers',len(hd),'own names',len(H),'pairs',len(pr))
