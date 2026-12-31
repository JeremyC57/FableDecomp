"""censuspre.py KIT: step 3b (residual binders) before the build: for every respelt symbol of k/KIT/HAND.tsv the landed rows outside the kit whose object still binds the old spelling (census cache, binders.py),
and the text hits of its Class::member outside the kit. A line BINDER stops the gate; LINE STAYS: a callee is respelt here and other rows keep the old binding line; TEXT without a binder gets its RESIDUAL_OK line from the packer."""
import os,re,subprocess,sys
L=os.environ['L'];S=os.environ['S'];K=sys.argv[1]; T=S+'/wt_coord'
kit=set(open(L+'/v12/%s.lst'%K).read().split()); todo={}
for l in open(L+'/k/%s/HAND.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]!=q[2] and re.fullmatch(r'[0-9a-f]{8}',q[3]): todo.setdefault((q[1],q[3]),set()).add(q[0])
b={}; n=0
tab=[l.rstrip('\n').split('\t') for l in open(T+'/rebuild/oracles/reloc_bindings.tsv')]
for (old,tgt),rows in sorted(todo.items(),key=lambda x:x[0][1]):
    if tgt not in b: r=subprocess.run([sys.executable,L+'/v12/one03/t/binders.py',tgt],capture_output=True,text=True); b[tgt]=r.stdout.split('\n')[1:] if r.returncode==0 else sys.exit('CENSUSPRE STOP: binders.py %s rc %d: %s'%(tgt,r.returncode,r.stderr.strip()[-300:]))
    out=[l.split()[0] for l in b[tgt] if len(l.split())>1 and ' '.join(l.split()[1:])==old and l.split()[0] not in kit]
    line=[q for q in tab if q[0]==old and len(q)>1 and q[1].lower()==tgt]
    dm=subprocess.run(['llvm-undname',old],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    m=re.search(r'(\w+)::(~?\w+)\(',dm) or re.search(r'(\w+)::(\w+)$',dm); pat=r'\b%s::%s\b'%m.groups() if m else re.escape(old)
    hits=[h for h in subprocess.run(['grep','-rlE',pat,'rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True,cwd=T).stdout.split() if not re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',h) or re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',h)[1] not in kit]
    own=tgt in rows            # the home itself is renamed: RENAMED.tsv has it, so the gate looks; else the old line simply stays for its other users
    if out and own: n+=1
    if out or hits: print(('BINDER' if own else 'LINE STAYS') if out else 'TEXT',tgt,old[:90],'outside binders',out,'table line' if line else 'no table line','text hits',len(hits),' '.join(os.path.basename(h) for h in hits[:3]))
print('# %d respelt symbols, %d with a binder outside the kit'%(len(todo),n)); sys.exit(1 if n else 0)
