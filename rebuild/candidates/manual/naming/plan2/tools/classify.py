#!/usr/bin/env python3
"""PLAN2 classifier: one work category per open address (first match wins), blockers as overlay columns.
Reads rec.json (naming_status.py --dump-rec). Writes INVENTORY.tsv, OUTSIDE.tsv, counts.json."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from common import *
import fam_base
r=rec()
# ---- overlays
_,t3m=fam_base.t3_mentions()
holds=set()
for x in tsv(P+"/2026-11-29_research/HOLDS.tsv"):
    holds|={m.lower() for m in re.findall(r"0x([0-9a-fA-F]{8})",x['address'])}
debt=collections.Counter(); debt_addr=set()
for x in tsv(N+"/DEBT_BY_CLASS.tsv"):
    debt[x['class']]+=1; debt_addr|={m.lower() for m in re.findall(r"0x([0-9a-fA-F]{8})",x['address'])}
hdrs={f[:-2] for f in os.listdir(R+"/rebuild/include/engine") if f.endswith('.h')}
hby=collections.defaultdict(list)
for h in hdrs: hby[h.split('_',1)[-1] if re.match(r'N[A-Z]',h) else h].append(h); hby[h].append(h)
def header_of(sc):
    """engine header of a class scope (innermost first), '' if none"""
    if not sc: return ''
    k=sc[0]
    if k.startswith('?$'): k=k[2:]
    full='_'.join(reversed([s for s in sc if not s.startswith('<')]))
    if full in hdrs: return full
    if k in hdrs: return k
    c=[h for h in hby.get(k,[]) if h.endswith('_'+k)]
    if len(c)==1: return c[0]
    for o_ in sc[1:]:
        if o_ in hdrs: return o_
        c=[h for h in hby.get(o_,[]) if h.endswith('_'+o_)]
        if len(c)==1: return c[0]
    return ''
inc_re=re.compile(r'#\s*include\s*"engine/([A-Za-z0-9_]+)\.h"')
def includes(src):
    try: return set(inc_re.findall(open(R+"/rebuild/src/compiled/"+src,errors='replace').read()))
    except Exception: return None
slot={}
for x in tsv(P+"/2026-11-30_hp28_handback/SLOT_PDB_CLASSES.tsv"): slot.setdefault(x['target'],x['kind'])
hp30={}
for x in tsv("/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r29/HEADER_LANE_SCREEN_hp30.tsv"): hp30.setdefault(x['target'],x['declared'])
ps={}
for x in tsv("/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF525/PORT_SCREEN.tsv"):
    ps.setdefault(x.get('target',''),x.get('verdict',''))
t1c=collections.defaultdict(set)
for x in tsv(N+"/recipes/T1_BINDER_RESPELL.tsv"): t1c[x['target']].add(x['screen522'])
slot_other={}
for l in open(P+"/2026-11-30_hp27_handback/evidence/i3/p12/trkdiff_ot.txt").read().splitlines()[1:]:
    p=l.split('\t'); slot_other[p[1]]=p[3]
STAND=re.compile(r'_[0-9a-fA-F]{8}\b|_Methods\b|_Calls\b|Slot\d+|\bv\d\d\b|Unknown|Stub|Thunk|^\?[A-Za-z]+_[0-9a-f]{6,8}@@')
COMPGEN=re.compile(r'^_\$E\d+$|Catch_|Unwind|EHepilog|^\$L\d+|__ehhandler|_\$E\d|atexit|DynamicInit|Thunk',re.I)
STLSTAND=re.compile(r'CRetailTree|list_T_|CRetailVector|VecDel|Dest_val|Sort_SElement|Buynode|Fill_SElement|CRetailList|CRetailMap|CRetailDeque|_Rb_|RbTree|\\?Find_[0-9a-f]{8}@@|Uninit|CopyBackward|InsertUnique')
FK=json.load(open(W+'/funclet_kind.json'))
def category(t,v):
    st,tier=v['status'],v['tier']; self_,pdb,rt=v['self_leaf'],v['pdb_spelling'],v['rtti']
    a=int(t,16); k=v['klass'] or ''
    if st=='split_pdb_multi': return 'G1_pdb_multi_ruling'
    if st=='rtti_conflict':
        return 'G2_rtti_conflict_fold_proof' if (pdb and scope(self_)!=scope(rt)) else 'G3_rtti_conflict_class_unit'
    if tier=='T2': return 'A2_self_letters'
    if tier=='T1':
        if v['landed']=='n': return 'A1v_vftable_binder_models' if pdb.startswith('??_7') else 'A1d_unlanded_fn_or_data_callers'
        return {'access':'A1a_caller_access','signature':'A1s_caller_signature','standin_alias':'A1c_caller_standin_class'}.get(v['fix'],'A1o_caller_other')
    if st=='rtti_identified':
        ss=scope(self_); rs=scope(rt)
        dt=rt.startswith('??_G') or rt.startswith('??_E')
        if ss and rs and ss==rs: return 'B1_emit_same_class_'+('dtor' if dt else 'member')
        return 'B2_emit_class_move_'+('dtor' if dt else 'member')
    if st=='split_fixable':
        ss=scope(self_); ps=scope(pdb)
        if ps and ps[0].startswith('?$') or pdb.startswith('??$'): return 'E3_self_template_instance'
        if ss==ps: return 'E1_self_retype_same_name' if basename(self_)==basename(pdb) else 'E1_self_rename_same_scope'
        return 'E2_self_class_move'
    # no PDB target
    if fam_base.CODA[0]<=a<fam_base.CODA[1]: return 'F_libpk_coda'
    if re.match(r'^_\$E\d+$',self_ or '') or 'GlobalMethodTailThunk' in (self_ or '') or 0x01210000<=a<0x0122d000: return 'D1a_static_initializer_E' if re.match(r'^_\$E\d+$',self_ or '') else ('D1b_tail_thunk' if 'GlobalMethodTailThunk' in (self_ or '') else ('D1c_eh_unwind_funclet' if FK.get(t,'').startswith('funclet') else 'D1a_static_initializer_E'))
    if k.startswith('CCountedPointer'): return 'C1_countedpointer_instance'
    if fam_base.is_stl(v): return 'C2_stl_instance'
    if k in fam_base.INVENTED: return 'C3_invented_template'
    if v['landed']=='n': return 'D0_unlanded_vftable_or_datum'
    if STLSTAND.search(' '.join(v.get('names') or [])): return 'C2s_stl_standin'
    if k in fam_base.PLACEHOLDER or re.search(r"_[0-9a-fA-F]{8}$",k): return 'D2_placeholder_class'
    if any(s.startswith("??$") for s in (v.get("names") or [])) and k and not k[0]=="C": return 'C4_engine_fn_template'
    return 'X_real_class_unknown_member'
def is_stl_sym(s): return '@std@@' in s.split('@@')[0]+'@@' and ('?$' in s) and re.search(r'@\?\$[a-z_A-Z]+@.*@std@@',s.split('Q')[0] if False else s[:s.find('@@')+2] if '@@' in s else s) is not None
htext={}
def declares(h,tgt):
    if not h or not tgt: return ''
    if h not in htext: htext[h]=open(R+"/rebuild/include/engine/"+h+".h",errors='replace').read()
    b=basename(tgt)
    if b in('?0',): return 'y'
    if b in('?1','?_G','?_E'): return 'y' if re.search(r'~\s*[A-Za-z_]',htext[h]) else 'n'
    if b.startswith('?'): return 'op'
    return 'y' if re.search(r'\b'+re.escape(b)+r'\s*\(',htext[h]) else 'n'
wb=json.load(open(W+'/wrong_binders.json'))
hq=set()
for x in tsv(N+'/HEADER_QUEUE.tsv'): hq|={m.lower() for m in re.findall(r'\b[0-9a-fA-F]{8}\b',x['addresses'])}
SENS=re.compile(r'_[0-9a-fA-F]{6,8}\b|_Methods\b|_Calls\b|_Retail\b|Slot\d+|@v\d\d@|Unknown|Stub|Thunk|@[TSM]@@|^\?[MF]@|CVtable|CElement\d|SElement\d|list_T_|CRetail')
rows=[];out=[]
for t,v in sorted(r.items()):
    if v['status'] not in OPENST:
        if v['status'] in('agree_unverified','unmeasured') or t in slot_other:
            out.append((t,v['status'],slot.get(t,''),hp30.get(t,''),slot_other.get(t,''),v['klass'],v['self_leaf']))
        continue
    cat=category(t,v)
    tgt=v['pdb_spelling'] or v['rtti']
    tsc=scope(tgt) if tgt else scope(v['self_leaf'])
    h=header_of(tsc)
    inc=includes(v['source']) if v['landed']=='y' and v['source'] else None
    if cat.startswith('A1'): er=wb.get(t,[])
    elif v['landed']=='y': er=[t]
    else: er=wb.get(t,[])
    infl=('NF527' if ps.get(t,'').startswith('candidate') else 'NF525screen:'+ps.get(t,'')) if t in ps else ('NF526' if hp30.get(t) in('yes','opt-in') else ('HEADER_QUEUE' if t in hq else ''))
    nm=v.get('names') or []
    sens=[n for n in nm if not SENS.search(n)]
    rows.append(dict(target=t,category=cat,in_flight=infl,edit_rows=','.join(er),sensible_spelling=('y' if sens else 'n') if not tgt else '',status=v['status'],tier=v['tier'],landed=v['landed'],klass=v['klass'],
        target_class='::'.join(reversed(tsc)),header=h,row_includes_header=('' if inc is None else ('y' if h and h in inc else 'n')),
        row_any_engine_include=('' if inc is None else ('y' if inc else 'n')),
        t3='y' if t in t3m else '',hold='y' if t in holds else '',debt='y' if (t in debt_addr or (tsc and tsc[0] in debt)) else '',
        hdr_declares=declares(h,tgt),stream498=fam_base.stream_of(t,v),slot_kind=slot.get(t,''),hp30=hp30.get(t,''),t1_census='|'.join(sorted(t1c.get(t,[]))),slot_other=slot_other.get(t,''),
        n_spellings=v['n_spellings'],has_pdb_target=('multi' if cat.startswith('G1') else ('y' if tgt else 'n')),pdb_target=tgt,self_leaf=v['self_leaf'],source=v['source']))
assert len(rows)==len({x['target'] for x in rows})
cols=list(rows[0].keys())
with open(W+"/INVENTORY.tsv",'w') as f:
    f.write('\t'.join(cols)+'\n')
    for x in rows: f.write('\t'.join(str(x[c]) for c in cols)+'\n')
with open(W+"/OUTSIDE.tsv",'w') as f:
    f.write("target\tstatus\tslot_kind\thp30\tslot_other_status\tklass\tself_leaf\n")
    for x in out: f.write('\t'.join(x)+'\n')
er=collections.defaultdict(list)
for x in rows:
    for e in x['edit_rows'].split(','):
        if e: er[e].append(x)
with open(W+"/ROWS.tsv",'w') as f:
    f.write("edit_row\tn_closes\tn_pdb_target\tcategories\theaders\tt3_on_row\ttargets\n")
    for e,xs in sorted(er.items(),key=lambda z:-len(z[1])):
        f.write('\t'.join([e,str(len(xs)),str(sum(1 for x in xs if x['has_pdb_target']!='n')),'|'.join(sorted({x['category'] for x in xs})),'|'.join(sorted({x['header'] for x in xs if x['header']})),'y' if e in t3m else '',' '.join(x['target'] for x in xs)])+'\n')
print('edit rows',len(er))
c=collections.Counter(x['category'] for x in rows)
print(len(rows)); 
for k,n in sorted(c.items()): print(n,k)
json.dump({'open':len(rows),'cat':c},open(W+"/counts.json",'w'),indent=1)
