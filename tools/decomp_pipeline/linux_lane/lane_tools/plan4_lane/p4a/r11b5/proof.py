# proof.py ROWS_TSV : R11B_PROOF lines for base-anchored signature rows (R11b tests 1/2/3/4 + R11d items b/c)
# ROWS_TSV: addr old_self new_self ; anchor from r12/pass_kinds.tsv col 8 (first 'base' clause)
import json, collections, sys, re
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a14'
rec=json.load(open(S+'/p4a/r12/rec.json'))
st=lambda a:(rec.get(a) or {}).get('status','')
occ=collections.defaultdict(list); vt=collections.defaultdict(dict)
for l in open(S+'/p4a/tv/rtti.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class': continue
    cls,v,slot,f,col,td=q[:6]
    if f=='00646e45': continue
    occ[f].append((v,int(slot),int(col),td,cls)); vt[(td,int(col))][int(slot)]=f
bases={}; tdc={}
for l in open(W+'/ghidra_out/rtti_bases.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='typedesc': continue
    tdc[q[1]]=q[0]; bases[q[0]]=[(x.rpartition('@')[0],x.rpartition('@')[2]) for x in (q[4].split(';') if len(q)>4 and q[4] else [])]
selfs={a for a,v in rec.items() if v.get('landed')=='y'}
def meth(f):
    d={}
    for l in open(S+'/p4a/r12/'+f):
        q=l.rstrip('\n').split('\t')
        if len(q)>=5: d.setdefault((q[0],q[1]),[]).append((q[2],q[4]))
    return d
ME,MF=meth('meth_egor.tsv'),meth('meth_fw.tsv')
PK={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p4a/r12/pass_kinds.tsv')}
def virt(d,c,m):
    v=d.get((c,m))
    if not v: return 'absent'
    return ' / '.join(('virtual ' if x[0] in '1456' else 'non-virtual ')+x[1] for x in v)
def real(a): return a+('=landed' if a in selfs else '=purecall' if a=='00bfea08' else '=UNKNOWN')
CAL=[l.rstrip('\n').split('\t') for l in open(S+'/p4a/r12/CALIB.tsv')][1:]
print('address\tclass\tvftable\tslot\tanchor_kind\tanchor_address\tanchor_symbol\tcommon_base\tcommon_base_slot_body\tbases_slot_bodies\taddresses_real\tpdb_virtual\ttpi_witness\tnote')
kitaddrs={l.split('\t')[0] for l in open(sys.argv[1])}
for l in open(sys.argv[1]):
    a,old,new=l.rstrip('\n').split('\t')[:3]
    o=occ[a]; ok=True; notes=[]
    if len(o)!=1: ok=False; notes.append('T1 FAIL: %d slots'%len(o))
    if not o: print(a+'\tNO SLOT'); continue
    v,slot,col,td,cls=o[0]
    if col!=0: ok=False; notes.append('col %d'%col)
    m=re.search(r'sibling/(\S+) \S+ ([0-9a-f]{8})=\S+(?: \[(\w+))?',PK[a][7]); bcls,anc,kind=m.groups(); asym=rec[anc]['self_leaf']
    bl=[]; reals=[real(a)]
    for n,off in bases[td]:
        btd=tdc.get(n); f=vt.get((btd,0),{}).get(slot) if btd else None
        if f is None: bl.append('%s:-'%n); continue
        bl.append('%s:%s(%s)'%(n,f,st(f))); reals.append(real(f))
        if f==a: ok=False; notes.append('T2 FAIL base %s'%n)
    if st(anc)!='agree_pdb': ok=False; notes.append('anchor not agree_pdb')
    if anc in kitaddrs: ok=False; notes.append('anchor inside kit')
    if kind and kind!='exact': notes.append('anchor match '+kind)
    mn=new.split('@')[0][1:]; an=asym.split('@')[0][1:]; sc=asym.split('@@')[0].split('@')[1:]; ac='::'.join(reversed(sc))
    pv='Ego_r %s::%s: %s; FableWin: %s; anchor %s::%s Ego_r: %s, FableWin: %s'%(cls,mn,virt(ME,cls,mn),virt(MF,cls,mn),ac,an,virt(ME,ac,an),virt(MF,ac,an))
    if 'virtual' not in virt(ME,cls,mn).split(' / ')[0].replace('non-virtual','x') or 'virtual' not in virt(MF,cls,mn).replace('non-virtual','x'): ok=False; notes.append('hint not virtual in both PDBs')
    if not virt(ME,ac,an).startswith('virtual') or not virt(MF,ac,an).startswith('virtual'): ok=False; notes.append('anchor not virtual in both PDBs')
    if any(r.endswith('UNKNOWN') for r in reals+[real(anc)]): ok=False; notes.append('function-start check failed')
    btd=tdc.get(bcls); cb=vt.get((btd,0),{}).get(slot)
    if cb is None: ok=False; notes.append('R11c1 FAIL: slot not in common base vftable')
    else: reals.append(real(cb))
    if cb and real(cb).endswith('UNKNOWN'): ok=False; notes.append('common base body not a function start')
    offs=dict(bases[td]); 
    if offs.get(bcls)!='0': ok=False; notes.append('R11c2 FAIL: common base offset %s in hint class'%offs.get(bcls))
    ao=[x for x in occ[anc] if x[1]==slot]
    if not ao or any(x[2]!=0 for x in ao): ok=False; notes.append('anchor not at slot %d col 0'%slot)
    else:
        atd=ao[0][3]; aoffs=dict(bases[atd])
        if aoffs.get(bcls)!='0': ok=False; notes.append('R11c2 FAIL: common base offset %s in anchor class'%aoffs.get(bcls))
    cl=[c for c in CAL if c[1]==str(slot) and (c[0]==bcls or c[0] in offs or c[0]==cls)]
    cv=';'.join('%s@%s:%s'%(c[0],c[1],c[5]) for c in cl) or 'no calib family'
    if any(c[5]!='AGREE' for c in cl): notes.append('CALIB '+cv)
    pv=pv+'; R11c calib: '+cv
    print('\t'.join([a,cls,v,str(slot),'sibling',anc,asym,bcls,vt.get((tdc.get(bcls),0),{}).get(slot,'-'),' '.join(bl),','.join(dict.fromkeys(reals+[real(anc)])),pv,'- (sibling anchor, R11c)',
        ('PASS' if ok else 'FAIL '+'; '.join(notes))+'; rec status %s'%st(a)]))
