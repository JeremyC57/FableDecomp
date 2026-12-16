# proof.py ADDRS... : R11B_PROOF lines for CTCBase slot-2 OnRemove rows (base anchor CTCBase 0x006867F0), R11b tests 1/2 + R11d item 2 (function starts)
import json, collections, sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a13'
rec=json.load(open(S+'/p4a/r12/rec.json'))
st=lambda a:(rec.get(a) or {}).get('status','')
occ=collections.defaultdict(list); vt=collections.defaultdict(dict); vtva={}
for l in open(S+'/p4a/tv/rtti.tsv'):
    q=l.rstrip('\n').split('\t')
    if q[0]=='class': continue
    cls,v,slot,f,col,td=q[:6]
    if f=='00646e45': continue   # R11d(c): the over-read string "End" (CTCBase slot 28)
    occ[f].append((v,int(slot),int(col),td,cls)); vt[(td,int(col))][int(slot)]=f; vtva[(td,int(col))]=v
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
XR={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'/p4a/r12/fc_xref.txt') if '\t' in l}
def virt(d,c,m): v=d.get((c,m)); return ('virtual '+v[0][1]) if v and v[0][0]=='1' else ('non-virtual '+v[0][1] if v else 'absent')
def real(a): return a+('=landed' if a in selfs else '=purecall' if a=='00bfea08' else '=UNKNOWN')
print('address\tclass\tvftable\tslot\tanchor_kind\tanchor_address\tanchor_symbol\tcommon_base\tcommon_base_slot_body\tbases_slot_bodies\taddresses_real\ttpi_slots\ttpi_witness\tnote')
for a in sys.argv[1:]:
    o=occ[a]; ok=True; notes=[]
    if len(o)!=1: ok=False; notes.append('T1 FAIL: %d slots'%len(o))
    v,slot,col,td,cls=o[0]
    if slot!=2 or col!=0: ok=False; notes.append('not slot 2 col 0')
    bl=[]; reals=[real(a)]
    for n,off in bases[td]:
        btd=tdc.get(n); f=vt.get((btd,0),{}).get(2) if btd else None
        if f is None: bl.append('%s:-'%n); continue
        bl.append('%s:%s(%s)'%(n,f,st(f))); reals.append(real(f))
        if f==a: ok=False; notes.append('T2 FAIL base %s'%n)
    anc='006867f0'
    if st(anc)!='agree_pdb': ok=False; notes.append('anchor not agree_pdb')
    if 'virtual public' not in virt(ME,cls,'OnRemove') or 'virtual public' not in virt(MF,cls,'OnRemove'): ok=False; notes.append('OnRemove not virtual in both PDBs')
    if XR.get(a)!="{'vft': 1}": ok=False; notes.append('direct refs')
    if any(r.endswith('UNKNOWN') for r in reals): ok=False; notes.append('function-start check failed')
    print('\t'.join([a,cls,v,str(slot),'base',anc,'?OnRemove@CTCBase@@UAEXXZ','CTCBase','006867f0',' '.join(bl),','.join(dict.fromkeys(reals+[real(anc)])),
        'Ego_r %s::OnRemove: %s; FableWin: %s; Ego_r FinalCleanup: %s'%(cls,virt(ME,cls,'OnRemove'),virt(MF,cls,'OnRemove'),virt(ME,cls,'FinalCleanup')),'- (CTC chain: editor-build shift, no TPI anchor; base anchor only)',
        ('PASS' if ok else 'FAIL '+'; '.join(notes))+'; rec status now %s; retail refs to this address (E8/E9 + absolute, xref.py): %s'%(st(a),XR.get(a,'?'))]))
