"""make_edits.py: writes EDITS, USES, GROUPS (counts), OPEN, FOR_B, PROVEN and asserts the balance"""
from decide_calls import *
from decide_calls import D as CD
from varusers import V,U
from varunits import incl
import pickle
IP=cstate.IP
TYPED={'01238c6c':'??_7?$CIntelligentPointer@VCThing@@@@6B@'}
for r,v in IP.items():
    for o,n in (v[2] or {}).items(): pass
rel=lambda a: os.path.relpath(src[a],W) if a in src else a
D5=lambda i:'C%d'%i
E=[]   # group method file old new addr evidence closes entries patch
def add(g,m,f,o,n,a,ev,ent=(),patch=''): E.append([g,m,f,o or '',n or '',a or '',re.sub(r'[\t\n]+',' ',ev or ''),'',ent,patch])
G=lambda g,a:('NE4: ' if '00c00000'<=a<='00c1ffff' else '')+g
sidx={n:i for i,(n,_,_) in enumerate(SH)}
# which entries a row patch belongs to
ce=collections.defaultdict(set)
for i,v in CD.items():
    if v[0] in('auto','hand'):
        for r in CA[i][5].split(): ce[r].add(i)
# ---- 1. patches of calling rows
done=set()
def rowpatches():
    for (g,a),v in sorted(PV.items()):
        if g not in('dtor','visit','lists') or v[2]!='equal': continue
        gg={'dtor':'own destructors','visit':'libpk visitors','lists':'libpk typed lists'}[g]
        yield gg,a,v[4],v[3] if g!='lists' else 'every list destructor in the object equals retail\'s'
    for a,v in sorted(IP.items()):
        if v[0]=='auto': yield 'pointer tables',a,'patches/%s.iptr.diff'%a,'table of the row\'s pointer type; own function equal'
fb=[]
MAP={}
for gg,a,p,ev in rowpatches():
    if a in BLINE: fb.append((a,'row patch ready: '+p,ev)); continue
    ol,nw='',''
    if gg=='pointer tables':
        m=IP[a][2]; ol=' '.join(m); nw=' '.join(m.values())
    else:
        es=[i for i in ce[a] if CD[i][1] in(gg,'base tables')] or [i for i in ce[a] if CD[i][1]=='calls']
        ol=' '.join(dict.fromkeys(CA[i][1] for i in es)); nw=' '.join(dict.fromkeys(CD[i][3] or Q[i][5] for i in es))
        if gg=='libpk visitors': nw=' '.join(dict.fromkeys('??_7%s@@6B@'%VIS[a][1] for _ in(0,))); ol='??_7%s@@6B@'%VIS[a][0]
    add(G(gg,a),'auto_respell',rel(a),ol,nw,a,('patch, proven by compile: '+ev)[:400],[D5(i) for i in ce[a] if CD[i][1]==gg],p)
# ---- 2. rows that take another name
RN={}
for s,(nm,k,rs) in enumerate(SH):
    for a in rs:
        st_,n,ev=rowstate(a,nm)
        if st_=='forB': fb.append((a,('proposed name '+n) if n else 'one of several rows named '+nm,ev)); continue
        if st_ in('keep','open'): continue
        if not n: n='(see evidence)'
        g='retail destructors' if n.startswith('??1') else 'deleting destructors' if re.match(r'\?\?_G|\?ScalarDel',n) else 'link-only names' if re.search(r'_%s'%a,n) else 'typed names'
        pf=''
        if a in TR and os.path.exists(ME+'/rows/%s.cpp'%a): pf='rows/%s.cpp'%a
        elif os.path.exists(ME+'/patches/%s.shared.diff'%a): pf='patches/%s.shared.diff'%a
        if st_=='auto' and not pf: g='done at HEAD'
        add(G(g,a),'auto_respell' if st_=='auto' else 'hand',rel(a),selfn[a],n,a,ev if st_=='auto' else 'write the row with this name (model: a landed row of the same template or class). '+ev,['S%d'%s],pf if st_=='auto' else '')
        if g!='done at HEAD' and n!='(see evidence)': RN[a]=n
for a,(o,n,v) in SIM.items():
    if a not in snm: add(G('class of the table',a),'auto_respell',rel(a),selfn[a],simnew(a),a,'the table it stores belongs to that class (compiled: equal)',[D5(i) for i in CD if CD[i][1]=='class of the table' and a in CD[i][4]],'patches/%s.shared.diff'%a); RN[a]=simnew(a)
    else:
        for e in E:
            if e[5]==a and e[4]==simnew(a): e[8]+= [D5(i) for i in CD if CD[i][1]=='class of the table' and a in CD[i][4]]
import json
IS=json.load(open(ME+'/work/iptr_self.json'))
for e in E:
    if e[0].endswith('pointer tables') and e[5] in IS: e[3]+=' '+selfn[e[5]]; e[4]+=' '+IS[e[5]]; e[6]+='; THE ROW\'S OWN NAME CHANGES with the pointer type'; RN[e[5]]=IS[e[5]]
# ---- 3. the remaining calls by hand
seen=set()
for i,v in sorted(CD.items()):
    q=Q[i]; a,x,p=q[3],q[4],q[5]; rs=CA[i][5].split()
    if v[0]!='hand': 
        if v[0]=='forB' and v[1]!='the 185': fb+= [(a,'call entry C%d: right name %s'%(i,v[3] or ''),v[4])]
        continue
    if v[1]=='calls':
        if v[2]=='X':
            if (a,v[3]) in seen: [e[8].append(D5(i)) for e in E if e[5]==a and e[4]==v[3]]; continue
            seen.add((a,v[3])); add(G('calls by hand',a),'hand',rel(a),selfn.get(a,p),v[3],a,'the row takes the callers\' name: '+v[4],[D5(i)]); RN[a]=v[3]
        else: add(G('calls by hand',rs[0]),'hand',' '.join(rel(r) for r in rs[:6]),x,v[3],a,'the callers change: '+v[4],[D5(i)])
    elif v[1]=='static pairs': add(G('static pairs',a),'hand',rel(a),'_$E2','_$E2',a,E2EV(i) if 0 else 'owner = the initializer row %s: %s'%(rs[0],''),[D5(i)])
    elif v[1]=='one unit': add(G('one unit',a),'hand',rel(a),x,x,a,v[4]+'; rows '+' '.join(rs[:6]),[D5(i)])
    elif v[1]=='pointer tables':
        for r in [r for r in rs if r not in info(q)['pr'] and r not in BLINE]:
            add(G('pointer tables',r),'hand',rel(r),x,{'01238c6c':'??_7?$CIntelligentPointer@VCThing@@@@6B@','0123e7d8':'??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@','01244344':'??_7?$CIntelligentPointer@VCThingBuilding@@@@6B@'}[a],a,'the local pointer model becomes engine/CIntelligentPointer.h with the pointed-to class; the automatic edit did not compile: '+str(IP.get(r,('','not tried'))[1])[:120],[D5(i)])
n81='??$IS_THING_DEAD@PBVCThing@@@@YI_NABQBVCThing@@@Z'
add('calls by hand','hand',rel('006d4ce0'),selfn['006d4ce0'],n81,'006d4ce0','FableWin instance; uncalled, between the functions of CTCFollowed (IsFollower takes a const CThing*); the name it has now belongs to the called 0x005CBDBD',[]); RN['006d4ce0']=n81
# ---- 3b. rows that new names call: same tree or sort, so the row takes the spelling the edited callers now emit (work/companion.json from callees.py)
for a,n in sorted(json.load(open(ME+'/work/companion.json')).items()):
    if who(a)!='free': fb.append((a,'the edited rows of this list call it as '+n,'the same template instance by its callers')); continue
    if a not in RN: add('companion names','hand',rel(a),selfn[a],n,a,'called by edited rows of this list, which spell it this way once their patch is in; same template instance (callers proven); not in a PDB name set: descriptive line or the instance rule',[]); RN[a]=n
REF={'0052e830':'00540e10 005467f0 0054e280 00555cf0 0055c6f0','0055b9d0':'00558d90','0055aef0':'0053d970 0054dcc0 00557880'}
for e in E:
    if e[5] in REF and e[4]: e[6]+='; respell_batch will refuse this name until the wrong uses of it at '+REF[e[5]]+' are corrected (USES or by hand): derived overrides are called by the base name there'
# ---- 4. variables
from e2vars import REAL,E2N
for e in E:
    if e[0].endswith('static pairs'):
        i=int(e[8][0][1:]); nm,why=E2N.get(i,('','')); e[6]='the initializer row 0x%s defines the static as %s; this row becomes an Option S thin row of it (precedent 0x0122A310). %s'%(CA[i][5].split()[0].upper(),nm or 'the class with this destructor inline',why); e[4]=nm or '_$E2'
VS={}
def vthin(b): return ('thin',b) in PV and (PV[('thin',b)][2]=='equal' or PV[('thin',b)][2].startswith('callee'))
thinrows={}
for k,v in enumerate(V):
    va=v[0]; o=THIN[va]; al=[a for a in re.split('[ ,]+',v[3]) if a in src]
    own=o[0]; rest=[b for b in al if b!=own and not (o[2].get(b) and (vthin(b) or incl(b)==own))]
    if va=='013c5a80': VS[k]='auto'; add('done at HEAD','auto_respell',rel(own),'','?GFontTextureCache@?A0x...@@3VCTexture@@A',va,'done at HEAD: 0x01223EE0 is a thin row of 0x0122A600 and both spell GFontTextureCache',['V%d'%k]); continue
    nm=REAL.get(va)
    if not rest and not nm:
        VS[k]='auto'
        for b in al:
            if b!=own and vthin(b): thinrows.setdefault((b,own),[]).append(k)
    else:
        VS[k]='hand'
        new=nm[0] if nm else v[2].split()[0].rsplit('@',1)[0]
        if nm and nm[2]: own=nm[2]
        add('variables by hand','hand',rel(own),' '.join(dict.fromkeys(bl(s.rsplit('@',1)[0]) for s in v[2].split()))[:400],new,va,'definition in the row %s; %s'%(own,nm[1] if nm else 'one unit with '+' '.join(rest[:12])+': its file must also hold those functions (Option S, retail order), the rows become thin'),['V%d'%k])
for (b,own),ks in sorted(thinrows.items()):
    if b in BLINE: fb.append((b,'thin row ready: thin/%s.cpp (owner %s)'%(b,own),'variable '+V[ks[0]][2].split('@')[0])); 
    add('variables: thin rows','auto_respell',rel(b),selfn[b],PV[('thin',b)][3],b,'new file text: the row includes 0x%s, whose object holds this function equal to retail; compile it with that row\'s flags (%s)'%(own.upper(),rows[own][2]),['V%d'%k for k in ks],'thin/%s.cpp'%b)
# ---- balance
SC={s:shname(n)[0] for s,(n,_,_) in enumerate(SH)}
for s,(n,_,rs) in enumerate(SH):
    if SC[s]=='none': SC[s]='forB'
cc=collections.Counter(v[0] for v in CD.values()); sc=collections.Counter(SC.values()); vc=collections.Counter(VS.values())
assert sum(cc.values())==len(CD)==558 and len(tsv(ME+'/CALLS.tsv'))==558
assert sum(sc.values())==142 and sum(len(r) for _,_,r in SH)==667 and sum(vc.values())==74==len(V)
have={x for e in E for x in e[8]}
miss=[i for i,v in CD.items() if v[0] in('auto','hand') and D5(i) not in have]
# entries closed by a rename of the target: attach them to that row
for i in list(miss):
    a=Q[i][3]; x=Q[i][4]
    ts=[e for e in E if e[5]==a and e[4]]
    if not ts:
        ts=[e for e in E if e[5] in CA[i][5].split()] or [e for e in E if e[8] and x in e[3].split()] or [e for e in E if e[3]==x]
    if not ts and CD[i][1]=='libpk visitors': ts=[e for e in E if e[5] in CD[i][4].split() ]
    if ts: ts[0][8].append(D5(i)); miss.remove(i)
for i in list(miss):
    if CD[i][1]=='done at HEAD': add('done at HEAD','auto_respell',rel(CA[i][5].split()[0]),Q[i][4],CD[i][3],Q[i][3],CD[i][4],[D5(i)]); miss.remove(i)
vm=[k for k in VS if 'V%d'%k not in {x for e in E for x in e[8]}]
smiss=[s for s in SC if SC[s] in('auto','hand') and 'S%d'%s not in {x for e in E for x in e[8]}]
if __name__=='__main__':
    print('CALLS',cc,'SHARED',sc,'VARS',vc); print('without an edit row:',len(miss),[(i,CD[i][1],Q[i][3]) for i in miss][:12],vm,smiss[:9])
    print(len(E),collections.Counter((e[0],e[1]) for e in E))
    pickle.dump((E,fb,CD,SC,VS,RN),open(ME+'/work/edits.pkl','wb'))
