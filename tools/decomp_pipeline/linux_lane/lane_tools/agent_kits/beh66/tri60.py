# tri60.py: triage of the 60 CCombatSequence ??_G rows -> TSV: addr class vft nslots header vm inl ctor_pdb gname_sets badslots
import os,re,sys,struct
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
W=os.environ['W']; G=W+'/ghidra_out/'
pdb={}
for k,f,c in (('R',G+'egor_pdb_names.tsv',1),('F',G+'fablewin_pdb_names.tsv',1),('D',G+'egod_carved_names.tsv',0)):
    for l in open(f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>c: pdb.setdefault(q[c],set()).add(k)
ss={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); ss.setdefault(q[0],q[1] if len(q)>1 else '')
rv={}
for l in open(W+'/ghidra_out/rtti_bases.tsv',errors='replace'):
    pass
held=open('/home/user/FableDecomp/rebuild/candidates/manual/batches/2026-12-07_landing_beh46_uOC/HELD.tsv').read()
addrs=sys.argv[1:]
for a in addrs:
    s=ss.get(a,'?'); m=re.match(r'\?ScalarDeletingDestructor@(\w+)@@',s); C=m.group(1) if m else '?'
    # vftable: find vtable whose slot0 == a
    vf=None
    exec(open(os.environ['A']+'/tools/vtgate2.py').read().split('bad=0\nfor o in')[0],globals()) if 'retail_vft' not in globals() else None
    v=retail_vft(C+'@@'); vf=v[0] if v else None
    h=f'{W}/rebuild/include/engine/{C}.h'; ht=open(h).read() if os.path.exists(h) else ''
    vm='VM' if '_VIRTUAL_MODEL' in ht else '-'; inl='INL' if '_INLINE_CTOR' in ht else '-'
    ctors=[x for x in pdb if x.startswith(f'??0{C}@@QAE@') and 'ABV0@' not in x]
    g=f'??_G{C}@@UAEPAXI@Z'; gs=''.join(sorted(pdb.get(g,set())))
    bad=[]
    if vf:
        slots=vt(vf)
        for i,x in enumerate(slots):
            if i==0: continue
            n=nm('%08x'%x)
            if isinstance(n,set): n=sorted(n)[0] if len(n)==1 else '|'.join(sorted(n))
            if not pdb.get(n): bad.append(f'{i}:{x:08x}:{n[:60]}')
    print('\t'.join([a,C,'%08x'%vf if vf else '-',str(len(vt(vf))) if vf else '-',os.path.basename(h) if ht else 'NOHDR',vm,inl,'|'.join(c+'('+''.join(sorted(pdb[c]))+')' for c in ctors) or '-',gs or '-',' '.join(bad) or 'ok']))
