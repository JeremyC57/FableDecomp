# slotcount.py : R11b no-build count. For each C7 / F1 tier-C row of the r11 proof tables, test R11b's four conditions against the
# retail RTTI vftable slot table (p4a/tv/rtti.tsv), ghidra_out/rtti_bases.tsv and the current tracker record (r12/rec.json).
import json, collections, re, sys, os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a12'
rec=json.load(open(S+'/p4a/r12/rec.json'))
# slot table
occ=collections.defaultdict(list)          # func -> [(vt, slot, col, td, cls)]
vt=collections.defaultdict(dict)           # (td, col) -> {slot: func}   (a class may have several vftables, one per col offset)
vtva={}
for l in open(S+'/p4a/tv/rtti.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class': continue
    cls,v,slot,f,col,td=q[:6]; slot=int(slot); col=int(col)
    occ[f].append((v,slot,col,td,cls)); vt[(td,col)][slot]=f; vtva[(td,col)]=v
bases={}; derived=collections.defaultdict(set); td_of_cls={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='typedesc': continue
    td,cls=q[0],q[1]; td_of_cls[cls]=td
    al=[]
    for x in (q[4].split(';') if len(q)>4 and q[4] else []):
        n,_,off=x.rpartition('@'); al.append((n,int(off) if off.isdigit() else -1))
    bases[td]=al
for td,al in bases.items():
    for n,off in al: derived[n].add((td,off))
cls_of_td={v:k for k,v in td_of_cls.items()}
def scope_of(h):
    # ?Meth@Scope1@Scope2@@sig -> 'Scope2::Scope1' ; ??1Class@@ etc
    m=re.match(r'^\?(\?[0-9A-Z_]|[^@?]+@)((?:[^@?]+@)+)@(.*)$',h)
    if not m: return None,None,None
    meth=m.group(1).rstrip('@'); sc=[x for x in m.group(2).split('@') if x]; return '::'.join(reversed(sc)), meth, m.group(3)
def meth_sig(n):
    s,m,sig=scope_of(n); return (m,sig) if s else (None,None)
def status(a): return (rec.get(a) or {}).get('status','')
def names(a): return (rec.get(a) or {}).get('names') or []
out=[]
for fam,f in (('C7','c7_proof_r11.tsv'),('F1','f1_proof_r11.tsv')):
    hdr=None
    for l in open(S+'/p4a/c7/'+f):
        q=l.rstrip('\n').split('\t')
        if hdr is None: hdr={k:i for i,k in enumerate(q)}; continue
        a,tier,h,sets=q[hdr['address']],q[hdr['tier']],q[hdr['hint']],q[hdr['pdb_sets']]
        if not tier.startswith('C'): continue
        st=status(a)
        H,meth,sig=scope_of(h)
        res=dict(fam=fam,a=a,tier=tier,hint=h,sets=sets,status=st,cls=H or '',verdict='',why='',slot='',vt='',bases='',anchor='')
        def done(v,w): res['verdict']=v; res['why']=w; out.append(res)
        if st=='agree_pdb': done('already','agree_pdb now'); continue
        if not ('R' in sets and 'F' in sets): done('no','t0: not both PDB sets'); continue
        o=occ.get(a,[])
        if not o: done('no','t1: in no vftable'); continue
        Htd=td_of_cls.get(H)
        if not Htd: done('no','t1: hint class %s has no RTTI'%H); continue
        slots=set((s,c) for _,s,c,_,_ in o)
        sl=set(s for s,_ in slots)
        if len(sl)!=1: done('no','t1: several slots %s'%sorted(slots)); continue
        N=sl.pop()
        bad=[cls for _,_,c,td,cls in o if not (td==Htd or any(n==H for n,_ in bases.get(td,[])))]
        if bad: done('no','t1: outside hierarchy %s'%','.join(sorted(set(bad))[:3])); continue
        own=[(v,c) for v,s,c,td,_ in o if td==Htd]
        if not own: done('no','t1: not in %s own vftable (derived only)'%H); continue
        if len(own)>1: res['why']='own vftables %d'%len(own)
        res['slot']=str(N); res['vt']=';'.join('%s+%d'%x for x in own)
        # t2: every RTTI base sharing the vftable has a different body in slot N
        c0=own[0][1]; t2ok=True; bl=[]
        for n,off in bases.get(Htd,[]):
            if off!=c0: continue
            btd=td_of_cls.get(n)
            if not btd: bl.append('%s:nortti'%n); continue
            bf=vt.get((btd,0),{}).get(N)
            if bf is None: bl.append('%s:-'%n)
            elif bf==a: t2ok=False; bl.append('%s:SAME'%n)
            else: bl.append('%s:%s(%s)'%(n,bf,status(bf)))
        res['bases']=' '.join(bl)
        if not t2ok: done('no','t2: a base has the same body'); continue
        # t3: slot meaning anchored by an agree_pdb row outside the unit at the same slot in the hierarchy (bases or derived)
        cand=[]
        for n,off in bases.get(Htd,[]):
            if off!=c0: continue
            btd=td_of_cls.get(n); bf=vt.get((btd,0),{}).get(N) if btd else None
            if bf: cand.append(('base',n,bf))
        fam_roots=[H]+[n for n,off in bases.get(Htd,[]) if off==c0 and td_of_cls.get(n) and N in vt.get((td_of_cls[n],0),{})]
        seen=set()
        for root in fam_roots:
            for dtd,off in derived.get(root,set()):
                df=vt.get((dtd,off),{}).get(N)
                if df and df!=a and df not in seen:
                    seen.add(df); cand.append(('derived' if root==H else 'sibling/'+root,cls_of_td.get(dtd,dtd),df))
        anch=[]
        for kind,n,bf in cand:
            if status(bf)!='agree_pdb': continue
            for nm in names(bf):
                m2,s2=meth_sig(nm)
                if m2==meth and s2[1:]==sig[1:]: anch.append('%s %s %s=%s [exact]'%(kind,n,bf,nm[:80])); break
                if m2==meth: anch.append('%s %s %s=%s [meth]'%(kind,n,bf,nm[:80])); break
        ex=[x for x in anch if x.endswith('[exact]')]
        res['anchor']=' | '.join((ex or anch)[:2])
        if tier=='C!': done('conflict','t1-3 pass; t4: proof row carries a conflict (!)' if (ex or anch) else 't3 unshown; t4 conflict'); continue
        if ex: done('PASS','four tests')
        elif anch: done('PASS_meth','t3 anchor by method name only (signature differs)')
        else: done('t3','t1,t2 pass; t3 unshown (no agree_pdb anchor at the slot)')
with open(S+'/p4a/r12/SLOT_COUNT.tsv','w') as o:
    k=['fam','a','tier','status','verdict','why','cls','hint','sets','slot','vt','bases','anchor']
    o.write('\t'.join(k)+'\n')
    for r in out: o.write('\t'.join(r[x] for x in k)+'\n')
c=collections.Counter((r['fam'],r['verdict']) for r in out)
for x in sorted(c): print(x,c[x])
