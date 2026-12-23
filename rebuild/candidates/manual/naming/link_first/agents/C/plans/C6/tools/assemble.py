"""assemble.py : EDITS.tsv, GROUPS.tsv, OPEN.tsv, FOR_OTHERS.tsv from copies/flagtest/clusters/canon/s2. Every listed copy gets exactly one end state; the sum is checked."""
import sys,os,glob,collections,json,re;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from probe import *
from held import held
from canon import PDB
import rs4
beh=lambda n,a:{'not decided':'not_decided'}.get((rs4.BEH.get((n,a)) or ['']*5)[4],(rs4.BEH.get((n,a)) or ['']*5)[4]) or 'not in RS4'
FAM=re.compile(r'^\?\?(_G|1)(CEngineSubPrimitiveBase|C3DAnimation\w*|CVertexBufferWin32)@@')
EXE=open(os.environ['FABLE_EXE'],'rb').read()
rd=lambda f:[l.split('\t') for l in open(ME+'/tmp/'+f).read().splitlines()]
ALL=[(q[0],q[2],q[1],q[3]) for q in rd('copies.tsv')[1:]]            # function holder home verdict
FL={(q[0],q[2]) for q in rd('flagtest.tsv') if len(q)>3 and q[3].startswith('FLAGS')}
KL={(n,a):k for k,n,a,h in rd('clusters.tsv')}; CSZ=collections.Counter(KL.values())
REF={(q[0],q[2]):q[4] for q in rd('refs.tsv')[1:] if len(q)>4}
CAN=collections.defaultdict(list)
for q in rd('canon.tsv')[1:]: CAN[(q[0],q[2])].append(q)
J={os.path.basename(f)[:-5]:json.load(open(f)) for f in glob.glob(ME+'/tmp/s2/*.json')}
row=lambda a:'rebuild/src/compiled/'+CAT[a][0]
who=lambda a:held(a)
def calls(a,n,h):
    f=funcs(opath(a)); o=own(a,f)
    if not o: return ''
    r=[]
    for x in f[o].rel:
        if x[2]==n and x[1]==20:
            va=int(a,16)+x[0]; t=(struct.unpack_from('<i',EXE,va-0x400000)[0]+va+4)&0xffffffff; r.append(t==int(h,16))
    return '' if not r else 'retail call at the use = home' if all(r) else 'RETAIL CALL AT THE USE IS NOT THE HOME'
def kindgroup(kind,note,n):
    fn=T[n][0][-1]+'::'+T[n][1] if T[n][0] else T[n][1]
    if kind=='macro': return 'M:'+(note.split()[0] if len(note.split())==1 else note.split()[0]+'+%d'%(len(note.split())-1))
    if kind=='shared_header': return 'H:'+note.split()[0]
    return {'specialization_decl':'S:','declare_local':'D:','body_of_home':'B:','declare_local_ctors':'D:','dtor_inline':'I:','dtor_implicit':'I:','pragma_after_includes':'P:','pragma_before_function':'P:','row_end_reset':'P:'}[kind]+fn
def ngroup(q):
    x=q[6] if q[6]!='?' else q[4]
    if q[3] in('0129aaf4','0129a8e0','013bd800'): return 'N:empty-string data'
    if q[3].startswith('014') or q[3].startswith('013'): return 'N:global data '+q[3] if not q[3].startswith('01436e') else 'N:NEngineInternal globals'
    if x.startswith('??1CBaseClass'): return 'N:base destructor '+q[3]
    return 'N:'+q[3]
E=[];O=[];FO=[];st={};PROV={(q[0],q[1],q[2]) for q in rd('respell_proven.tsv') if q[3]=='proven'}
GR=collections.defaultdict(lambda:dict(c=[],rows=set(),m=collections.Counter()))
def grp(g,key,a,m): GR[g]['c'].append(key);GR[g]['rows'].add(a);GR[g]['m'][m]+=1
done_edit=set()
for n,a,h,v in ALL:
    key=(n,a)
    if v=='EQ':
        if not (n in('??1CIndexList@@QAE@XZ','??_GCDataOutputStream@@UAEPAXI@Z','??_GCBufferedFileDataOutputStream@@UAEPAXI@Z') or False): pass
        st[key]='equal';continue
    if key in FL: st[key]='flags';continue
    k=KL[key]; j=J.get(a)
    if who(a):
        st[key]='for_others'; cu=[e for x in J.values() for e in x['edits'] if KL.get((e['for_'],x['addr']))==k][:1]
        t='same cause as '+k.replace('|',' ')+('; cured elsewhere by '+cu[0]['kind']+' '+cu[0]['note'][:200] if cu else '')
        if key in CAN: t='inner name(s): '+'; '.join('0x%s right=%s (%s), edit on %s'%(q[3],q[6],q[7],q[8]) for q in CAN[key])
        FO.append((row(a),who(a),n,h,t)); continue
    if j and j['state'].get(n) in('eq','gone') and j['edits']:
        st[key]='auto'; e=next((e for e in j['edits'] if e['for_']==n),j['edits'][0]); g=kindgroup(e['kind'],e['note'],e['for_'])
        ev='copy '+('equals the home' if j['state'][n]=='eq' else 'no longer emitted; '+(calls(a,n,h) or 'used by: '+REF.get(key,'none'))); grp(g,key,a,'auto_patch')
        E.append([g,'auto_patch',row(a),'diffs/%s.diff'%a,e['kind']+' '+e['note'],'0x'+h,n+' : '+ev,1]); continue
    c=[x for x in (j or {}).get('cond',[]) if x['for_']==n]
    if c:
        c=c[0];st[key]='hand_conditional'; ad=[]
        ad=c['added']; i=[x['for_'] for x in j['cond']].index(n); s0=open(ME+'/tmp/s2/%s.cond%d.cpp'%(a,i)).read(); p='rebuild/src/compiled/'+CAT[a][0]
        open(ME+'/diffs_cond/%s.%d.diff'%(a,i),'w').write(''.join(x if x.endswith('\n') else x+'\n\\ No newline at end of file\n' for x in difflib.unified_diff(source(a).splitlines(True),s0.splitlines(True),'a/'+p,'b/'+p)))
        grp('C:'+kindgroup(c['kind'],c['note'],n)[2:],key,a,'hand')
        E.append(['C:'+kindgroup(c['kind'],c['note'],n)[2:],'hand, conditional',row(a),'diffs_cond/%s.%d.diff'%(a,i),c['kind']+' '+c['note'],'0x'+h,n+' : ADDS '+' '.join(ad)+' ; users of the added copies in COND.tsv',1,(a,i,c)]); continue
    if FAM.match(n):
        st[key]='hand'; g='F:'+FAM.match(n)[2]; grp(g,key,a,'hand'); E.append([g,'hand',row(a),'local base classes','replace together, see GROUPS.tsv','0x'+h,n,1]); continue
    if v=='NAMES':
        Q=CAN[key]
        if Q and all(q[6]!='?' for q in Q) and not any('home' in q[8] and who(h) for q in Q):
            simple=all((re.findall(r'(00[0-9a-f]{6})',row(a if s=='copy' else h))[-1],q[5] if s=='copy' else q[4],q[6]) in PROV for q in Q for s in q[8].split())
            m='auto_respell' if simple else 'hand'; st[key]=m if m=='hand' else 'auto'
            for i,q in enumerate(Q):
                g=ngroup(q); 
                for side in q[8].split():
                    tgt=a if side=='copy' else h
                    E.append([g,m,row(tgt),q[5] if side=='copy' else q[4],q[6],'0x'+q[3],n+' in '+a+' : '+q[7]+(' ; compiled: diffs_names/%s.diff'%tgt if simple else ' ; not compiled'),1 if i==0 and side==q[8].split()[0] else 0])
                if i==0: grp(g,key,a if 'copy' in Q[0][8] else h,m)
                else: GR[g]['rows'].add(a if 'copy' in q[8] else h)
            continue
        if any('home' in q[8] and who(h) for q in Q):
            st[key]='for_others'; FO.append((row(h),who(h),n,a,'home row has the wrong inner name: '+'; '.join('0x%s %s -> %s'%(q[3],q[4],q[6]) for q in Q))); continue
        st[key]='open'; O.append((n,row(a),h,k,'inner name undecided: '+'; '.join('0x%s home=%s copy=%s; %s'%(q[3],q[4],q[5],q[7]) for q in Q if q[6]=='?'),'one name for that address (respell the landed row there first), then both users take it')); continue
    st[key]='open'
    w=(j or {}).get('why',{}).get(n)
    if not w:
        for f in('stage1','stage1b','stage1c'):
            for l in open(ME+'/tmp/%s.jsonl'%f):
                r=json.loads(l)
                if r['key']==k:
                    for x in r['res']:
                        if x.get('why'): w=[(y[0],y[1],y[2]+' (measured on %s)'%x['a']) for y in x['why']]
    s=' | '.join('%s %s => %s'%(y[0],y[1][:70],y[2][:110]) for y in (w or [])[:4]) or ('row not reached or no fitting edit' if j is None or n not in j.get('why',{}) else 'no fitting edit exists')
    own_=any('own changes' in y[2] for y in w or [])
    O.append((n,row(a),h,k,s,'the row\'s own bytes rest on the different copy: refit the leaf with the landed body in the same unit' if own_ else 'the complete shared class/helper set in place of the local model; then one compile'))
OV={}
if os.path.exists(ME+'/tmp/overlap.tsv'):
    for l in open(ME+'/tmp/overlap.tsv').read().splitlines():
        q=l.split('\t'); OV[(q[0],q[2])]=q
for e in E:
    q=OV.get((re.findall(r'(00[0-9a-fA-F]{6})',e[2])[-1],e[3])) if e[0][:2]=='N:' else None
    if q: e[6]+=' ; ALREADY AN EDIT OF '+q[5]+' ('+q[6]+', '+q[4]+'): take it there'
NE=[o for o in O if beh(o[0],re.findall(r'(00[0-9a-f]{6})',o[1])[-1])=='same']; O=[o for o in O if o not in NE]
for o in NE: st[(o[0],re.findall(r'(00[0-9a-f]{6})',o[1])[-1])]='no_edit'
json.dump([[k[0],k[1],v] for k,v in st.items()],open(ME+'/tmp/final_state.json','w'))
C=collections.Counter(st.values()); print(C,sum(C.values()),'listed',len(ALL)); assert len(st)==len(ALL) and sum(C.values())==len(ALL)
cond=[]
for e in E:
    if len(e)>8:
        a,i,c=e.pop(); cond.append((a,i,c))
json.dump(cond,open(ME+'/tmp/cond.json','w'))
with open(ME+'/EDITS.tsv','w') as f:
    f.write('group\tmethod\tfile_or_row\told\tnew\tretail_address\tevidence\tcloses\tbehaviour\n')
    for e in sorted(E,key=lambda e:(-len(GR[e[0]]['c']),e[0],e[2])): f.write('\t'.join(str(x) for x in e+[beh(e[6].split(' : ')[0].split(' in ')[0].strip(),(re.search(r' in (00[0-9a-f]{6}) : ',e[6]) or re.search(r'(00[0-9a-f]{6})\.cpp',e[2]))[1])])+'\n')
with open(ME+'/OPEN.tsv','w') as f:
    f.write('function\trow\thome\tcause\treason\twhat_would_settle\tbehaviour\n')
    for o in sorted(O,key=lambda o:(-CSZ[o[3]],o[3])): f.write('\t'.join(o)+'\t'+beh(o[0],re.findall(r'(00[0-9a-f]{6})',o[1])[-1])+'\n')
with open(ME+'/NO_EDIT.tsv','w') as f:
    f.write('function\trow\thome\tcause\tmeasured\n')
    for o in sorted(NE,key=lambda o:o[3]): f.write('\t'.join(o[:5])+'\n')
with open(ME+'/FOR_OTHERS.tsv','w') as f:
    f.write('row\taccount\tfunction\tother_row\tfinding\tbehaviour\n')
    for o in sorted(FO): f.write('\t'.join(map(str,o))+'\t'+(beh(o[2],re.findall(r'(00[0-9a-f]{6})',o[0])[-1]) if (o[2],re.findall(r'(00[0-9a-f]{6})',o[0])[-1]) in KL else beh(o[2],o[3]))+'\n')
json.dump({g:dict(c=v['c'],rows=sorted(v['rows']),m=dict(v['m'])) for g,v in GR.items()},open(ME+'/tmp/groups.json','w'))
print(len(E),'edits',len(GR),'groups',len(O),'open',len(FO),'others')
for g,v in sorted(GR.items(),key=lambda t:-len(t[1]['c'])): print(len(v['c']),len(v['rows']),dict(v['m']),g)
