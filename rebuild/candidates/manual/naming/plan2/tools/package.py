import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from common import *
I=tsv(W+'/INVENTORY.tsv')
def pkg(x):
    c=x['category']
    if c.startswith('D1'): return 'P0_tracker_rules'
    if x['in_flight']=='NF526': return 'P1_hp30_screened_pairs'
    if x['in_flight']=='NF527': return 'P2_port_onto_header_pairs'
    if c.startswith(('G1','G2')): return 'P3_fold_proofs'
    if c=='A1v_vftable_binder_models': return 'P7_vftable_emitters'
    if c.startswith('A1'): return 'P8_caller_ports'
    if c.startswith('A2'): return 'P9_self_letters'
    if c.startswith(('B','E2','G3')):
        if x['in_flight']=='NF526': return 'P1_hp30_screened_pairs'
        if x['in_flight']=='NF527': return 'P2_port_onto_header_pairs'
        if x['in_flight']=='HEADER_QUEUE': return 'H_header_queue'
        if x['row_includes_header']=='y': return 'P4_included_header_respell'
        if x['header']: return 'P5a_port_onto_existing_header'
        return 'P5b_port_needs_new_header'
    if c.startswith('E1'): return 'H_header_queue' if x['in_flight']=='HEADER_QUEUE' else 'P6_self_retype_rename'
    if c.startswith(('E3','C1')): return 'P11_template_instances'
    if c.startswith('C2'): return 'P10_stl_instances'
    if c.startswith(('C3','C4')): return 'P12_shared_made_up_templates'
    if c.startswith(('D0','D2','X')): return 'P13_research_then_register'
    if c.startswith('F'): return 'P14_libpk_coda'
    raise SystemExit(c)
cols=list(I[0].keys())
if 'package' not in cols: cols.insert(2,'package')
for x in I: x['package']=pkg(x)
with open(W+'/INVENTORY.tsv','w') as f:
    f.write('\t'.join(cols)+'\n')
    for x in I: f.write('\t'.join(x[c] for c in cols)+'\n')
c=collections.Counter(x['package'] for x in I)
o=['| package | open addresses | with a PDB target | T3 on the address | edit rows |','|---|---:|---:|---:|---:|']
for k in sorted(c,key=lambda z:(z[0]!='P',int(re.sub(r'\D','',z.split('_')[0]) or 0),z)):
    X=[x for x in I if x['package']==k]
    o.append(f"| {k} | {len(X)} | {sum(1 for x in X if x['has_pdb_target']!='n')} | {sum(1 for x in X if x['t3'])} | {len({e for x in X for e in x['edit_rows'].split(',') if e})} |")
o.append(f"| **total** | **{len(I)}** | **{sum(1 for x in I if x['has_pdb_target']!='n')}** | **{sum(1 for x in I if x['t3'])}** | |")
open(W+'/pkg_table.md','w').write('\n'.join(o)+'\n'); print('\n'.join(o))

# category x package crosstab
ct=collections.Counter((x['category'],x['package']) for x in I)
pk=sorted({p for _,p in ct},key=lambda z:(z[0]!='P',int(re.sub(r'\D','',z.split('_')[0]) or 0),z))
o=['| category | '+' | '.join(p.split('_')[0] for p in pk)+' | total |','|---|'+'---:|'*(len(pk)+1)]
for cat in sorted({a for a,_ in ct}): o.append('| '+cat+' | '+' | '.join(str(ct[(cat,p)] or '') for p in pk)+' | '+str(sum(ct[(cat,p)] for p in pk))+' |')
o.append('| **total** | '+' | '.join(str(sum(v for (a,pp),v in ct.items() if pp==p)) for p in pk)+' | '+str(len(I))+' |')
open(W+'/crosstab.md','w').write('\n'.join(o)+'\n')
# halves
def half(h): return 'N1' if (h and (h[0]=='N' and h[1:2].isupper() or h.upper()<'CT')) else 'N2'
hc=collections.Counter((x['package'].split('_')[0],half(x['header'])) for x in I if x['package'].startswith(('P4','P5a','P8','P6','P7')))
print(sorted(hc.items()))
X=[x for x in I if x['package'].startswith('P5b')]; print('P5b',len(X),'classes',len({x['target_class'] for x in X}),collections.Counter(x['target_class'] for x in X).most_common(8))
# OUTSIDE with selectors
r=rec(); U={x['target']:x['bucket'] for x in tsv(P+'/2026-11-29_nf498_handback/UNVERIFIED_TRIAGE.tsv')}
FK=json.load(open(W+'/funclet_kind.json'))
O=tsv(W+'/OUTSIDE.tsv'); inc_re=re.compile(r'#\s*include\s*"engine/([A-Za-z0-9_]+)\.h"')
hd={f[:-2] for f in os.listdir(R+"/rebuild/include/engine") if f.endswith('.h')}
with open(W+'/OUTSIDE.tsv','w') as f:
    cols=list(O[0].keys()); 
    for c in('group','package','klass_header','row_includes_it'):
        if c not in cols: cols.append(c)
    f.write('\t'.join(cols)+'\n'); g=collections.Counter()
    for x in O:
        t=x['target']; v=r[t]; a=int(t,16); b=U.get(t,'new'); k='';pkn=''
        if v['status']=='agree_unverified':
            if FK.get(t,'').startswith(('funclet','ehhandler')): k,pkn='funclet_block','P0a'
            elif b.startswith('pdb_'): k=b; pkn='P6' if b!='pdb_scope' else 'P4/P5a'
            elif x['slot_kind'] in('port_onto_header','header_lane','unclassified','same_scope','not_respell'): k,pkn='slot_pdb_name','P1/P2'
            elif 0xC086C0<=a<0xC89C10: k,pkn='coda','P14'
            elif v['landed']=='n': k,pkn='unlanded_datum','P13'
            elif b.startswith(('anniv','fse','sdk')): k,pkn='other_source','P13'
            else: k,pkn='no_hint','P0d'
        elif v['status']=='unmeasured': k,pkn='unmeasured','P0'
        else: k,pkn='hidden_slot_'+v['status'],'P7'
        h=v['klass'] if v['klass'] in hd else ''
        inc=''
        if h and v['landed']=='y' and v['source']:
            try: inc='y' if h in set(inc_re.findall(open(R+'/rebuild/src/compiled/'+v['source'],errors='replace').read())) else 'n'
            except Exception: inc=''
        x.update(group=k,package=pkn,klass_header=h,row_includes_it=inc); g[(k,inc)]+=1
        f.write('\t'.join(x[c] for c in cols)+'\n')
print(sorted(g.items()))
