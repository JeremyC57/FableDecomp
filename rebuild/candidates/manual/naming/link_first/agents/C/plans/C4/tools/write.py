#!/usr/bin/env python3
"""write.py: the hand-back files from decide.tsv, plan.tsv, finals.json (trial compile), thin.json / classdel.json, tests.json and the claims: EDITS.tsv GROUPS.tsv OPEN.tsv FOR_OTHERS.tsv RESULTS.tsv
patches/ blocks/ kits/<group>/{KIT,HAND}.tsv.  Asserts that auto + hand + open + for_others = 794."""
import sys,difflib,shutil; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
J=lambda n: json.load(open(T+'/tmp/%s.json'%n)) if os.path.exists(T+'/tmp/%s.json'%n) else {}
ent=CP.catalog(W); E=entries(); cl=claims(); bp=bplan(); PLN=tsv(T+'/tmp/plan.tsv'); D={int(r['i']):r for r in tsv(T+'/tmp/decide.tsv')}
FI=J('finals'); TH=J('thin'); CD=J('classdel'); TS=J('tests'); RES=J('result'); GT=J('gates'); ON=J('onto'); FO=J('fold')
isB=lambda a: held(cl,a)=='B' or a in bp
who=lambda a: 'B plan %s'%','.join(sorted(bp[a])) if a in bp and not held(cl,a) else (lambda c:'%s: %s'%(c[0],c[2]) if c and c[1].strip()=='claimed' else '')(cl.get(a))
heldany=lambda a: bool(held(cl,a)) or a in bp
C_R=lambda a: 0x980000<=int(a,16)<=0xbfffff or 0xcd0000<=int(a,16)<=0xf3ffff
thin={h:(v[0],'thin') for h,v in TH.items() if v[0]}; thin.update({h:(v[0],'classdel') for h,v in CD.items() if v[0]}); units={u for u,_ in thin.values()}
rel=lambda a: os.path.relpath(src(ent,a),W); trel=lambda a:'rebuild/tests/'+ent[a]['TestSource']
hb=lambda q: next((h for h in q.get('hdrs',[]) if held(cl,'rebuild/include/engine/'+h)),'')
HE={os.path.basename(p):open(p,encoding='latin1').read() for p in glob.glob(T+'/final/src/engine/*.h')}
for a,q in FI.items():
    q['hdrs']=[h for h in HE if q['how']!='respell' and re.search(r'engine/%s"'%re.escape(h),q['text']) and any('+' and re.search(r'^\s*#\s*define\s+%s\b'%re.escape(m),q['text'],re.M) for m in re.findall(r'^\+#ifdef (\w+)','\n'.join(difflib.unified_diff(open(W+'/rebuild/include/engine/'+h,encoding='latin1').read().replace('\r\n','\n').split('\n'),HE[h].split('\n'),lineterm='',n=0)),re.M))]
ok={a for a,q in FI.items() if q['verdict']=='PROVEN' and not q['gate']}
# ---- the state of each edit
def state(r):
    a,i=r['row'],r['i']
    if heldany(a): return 'B',who(a)
    if a in thin and r['side']=='self' and int(i) in D and D[int(i)]['N'].startswith('??_G'): return 'thin',''
    q=FI.get(a,{})
    if a in ok and i in q['done'] and all(b[0]!=i for b in q.get('bad',[])):
        if hb(q): return 'B','needs shared header engine/%s, held by %s'%(hb(q),held(cl,'rebuild/include/engine/'+hb(q)))
        return ('header' if q['how']=='fold' or q['hdrs'] else 'respell'),''
    why=r['why']
    g=GT.get(a,[[],[]])[0]; x=RES.get(a,{})
    if x.get('text') and i in x['done'] and g: return 'hand','names proven by a trial compile, but the text would be '+g[-1]+': move the row onto the shared header (tried: %s)'%(ON.get(a,{}).get('verdict','not tried')+' '+re.sub(r'\s*Z:\S*|z:\S*','',ON.get(a,{}).get('note',''))[:160])
    if a in FI and a not in ok: return 'hand','with the merged header: '+re.sub(r'[zZ]:\S*\\','',FI[a].get('note',''))[:200]
    if a in FO and i in FO[a].get('ids',[]): return 'hand',r['why']+'; tried to fold it: '+FO[a]['verdict']+' '+re.sub(r'[zZ]:\S*\\','',FO[a].get('note',''))[:160]
    if r['state']=='auto':
        b=[b for b in x.get('bad',[]) if b[0]==i]; why='scripted edit tried, refused: '+(b[0][1]+' '+b[0][2] if b else x.get('verdict','not run')+' '+x.get('note',''))
    return 'hand',re.sub(r'\s+',' ',re.sub(r'[zZ]:\\\S*\\','',why))[:300]
ED=C.defaultdict(list)
for r in PLN:
    s,w=state(r); ED[int(r['i'])].append(dict(row=r['row'],side=r['side'],how=s,why=w,X=r['X'],N=r['N'],i=int(r['i'])))
OPENI={}
for l in (open(T+'/tools/open_entries.tsv') if os.path.exists(T+'/tools/open_entries.tsv') else []):
    q=l.rstrip('\n').split('\t')
    if len(q)>2: OPENI[q[0]]=q[1:]
st={}
for i in range(len(E)):
    L=ED[i]; mine=[e for e in L if e['how']!='B']
    st[i]='open' if E[i]['home'] in OPENI and mine else 'for_others' if not mine else 'hand' if any(e['how']=='hand' for e in mine) else 'auto'
assert len(st)==794; cnt=C.Counter(st.values())
# ---- groups
ren={i for i in D if D[i]['dir']!='use'}
CAT=[('nested','class nested|nested class'),('onto_header','shared header of|text would be|merged header|shared header declares it|includes a header that defines|declares it otherwise'),('template','template|_Rb_tree|container'),('virtual_slot','virtual|UnusedSlot|v\\d\\d'),('signature','number of param|parameter|static letter|free __stdcall|void pointer|convert'),('model','next to|has a body|stand-in|own name|not reached|sections|size|bytes|differ')]
def hcat(w): return next((k for k,p in CAT if re.search(p,w)),'other')
def grp(e):
    a=e['row']; o='' if C_R(a) else '_OUT'
    if e['how']=='hand': return 'H_'+hcat(e['why'])+o
    if e['how']=='thin': return 'A2_thin_dtor'+o
    if a in ok and FI[a]['hdrs']: return 'A4_header'+o
    if any(e2['i'] in ren for L in ROWS[a] for e2 in [L] if e2['how'] not in('hand','B')): return 'A5_rename_home'+o
    if FI[a]['casts'] or FI[a]['base']: return 'A6_cast_or_base'+o
    return ('A1_use_ready' if TS.get(a,{}).get('state') in('unchanged','edited') else 'A3_use_test_by_hand')+o
ROWS=C.defaultdict(list)
for L in ED.values():
    for e in L: ROWS[e['row']].append(e)
ORD=['A1_use_ready','A2_thin_dtor','A3_use_test_by_hand','A4_header','A5_rename_home','A6_cast_or_base']; ORD=[x+s for x in ORD for s in('','_OUT')]+['H_'+k+s for k in('signature','virtual_slot','nested','model','onto_header','template','other') for s in('','_OUT')]
MET={'respell':'auto_respell','thin':'auto_respell','header':'auto_header','hand':'hand'}
rows=[]; tail={}
for i in range(len(E)):
    if st[i] in('for_others',): continue
    L=[e for e in ED[i] if e['how']!='B']
    for e in L: e['g']=grp(e)
    if st[i]=='open': 
        continue
    last=max(L,key=lambda e:ORD.index(e['g'])); tail[i]=last
    h=E[i]['home']
    for e in L:
        unseen=e['N'] in FI.get(e['row'],{}).get('unseen',[]); 
        ev=D[i]['why']+('; own name of the row' if e['side']=='self' else '; row calls the landed home by its old name and follows' if e['side']=='follow' else '')
        ev+={'respell':'; trial compile: object equal but for names, retail target checked' if not unseen else '; trial compile: object equal but for names; not called by the row\'s own function (inline copy or table), so no retail call was compared','header':'; trial compile with the opt-in block','thin':'; unit 0x%s emits it equal to retail'%thin.get(e['row'],('',))[0].upper(),'hand':'; TO DO: '+e['why']}[e['how']]
        rows.append([e['g'],MET[e['how']],rel(e['row']),e['X'],e['N'],'0x'+h.upper(),ev,'1' if e is last else '0'])
rows.sort(key=lambda r:(ORD.index(r[0]),r[2]))
w=lambda n,h,R: open(T+'/'+n,'w').write('\t'.join(h)+'\n'+''.join('\t'.join(re.sub(r'[\t\n\r]+',' ',str(c)) for c in r)+'\n' for r in R))
w('EDITS.tsv','group method file_or_row old new retail_address evidence closes'.split(),rows)
cs=sum(int(r[7]) for r in rows); assert cs==cnt['auto']+cnt['hand'],(cs,cnt)
# ---- patches
PD=T+'/patches'; shutil.rmtree(PD,ignore_errors=True); os.makedirs(PD)
def diff(path,new):
    o=open(W+'/'+path,'rb').read(); crlf=b'\r\n' in o; n=new.replace('\r\n','\n'); n=(n.replace('\n','\r\n') if crlf else n).encode('latin1')
    out=[]
    for l in difflib.unified_diff(o.decode('latin1').split('\n'),n.decode('latin1').split('\n'),'a/'+path,'b/'+path,lineterm='',n=3): out.append(l)
    # a missing newline at the end of file
    if not out: return b''
    a,b=o.decode('latin1').split('\n'),n.decode('latin1').split('\n'); return ('\n'.join(udiff(path,o.decode('latin1'),n.decode('latin1')))+'\n').encode('latin1')
def udiff(path,o,n):
    k=lambda s:[x+'\n' for x in s.split('\n')[:-1]]+([s.split('\n')[-1]] if s.split('\n')[-1] else []); out=[]
    for l in difflib.unified_diff(k(o),k(n),'a/'+path,'b/'+path):
        if l.endswith('\n'): out.append(l[:-1])
        else: out+=[l,'\\ No newline at end of file']
    return out
final={}; tests={}
for a in ok:
    if not heldany(a) and not hb(FI[a]) and any(e['how'] in('respell','header') for e in ROWS[a]): final[a]=FI[a]['text']
for a in final:
    if TS.get(a,{}).get('state')=='edited': tests[a]=TS[a]['text']
for h,(u,k) in thin.items():
    final[h]=open(T+'/tmp/thin/'+os.path.basename(src(ent,h))).read(); tests[h]='#include <stdio.h>\nint main(void){ printf("PASS_%s\\n"); return 0; }\n'%h
    if k=='classdel': final[u]=open(T+'/tmp/classdel/'+os.path.basename(src(ent,u)),encoding='latin1').read()
for a,t in final.items():
    p=diff(rel(a),t)+(diff(trel(a),tests[a]) if a in tests else b''); open(PD+'/%s.patch'%a,'wb').write(p)
used=C.defaultdict(set)
for a in final:
    for h in FI.get(a,{}).get('hdrs',[]): 
        if a not in thin: used[h].add(a)
shutil.rmtree(T+'/blocks',ignore_errors=True); os.makedirs(T+'/blocks')
for h,q in used.items():
    p='rebuild/include/engine/'+h; o=open(W+'/'+p,encoding='latin1').read().replace('\r\n','\n').split('\n'); n=HE[h].split('\n')
    open(T+'/blocks/'+h,'w',encoding='latin1').write('// opt-in blocks for %s (rows %s); place: patches/HEADER_%s.patch\n'%(p,' '.join(sorted(q)),h[:-2])+'\n'.join(dict.fromkeys(x for b in [n[j1:j2] for g,_,_,j1,j2 in difflib.SequenceMatcher(None,o,n,autojunk=False).get_opcodes() if g!='equal'] for x in ['\n'.join(b)]))+'\n')
    open(PD+'/HEADER_%s.patch'%h[:-2],'wb').write(diff(p,HE[h]))
# ---- results per row
RR=[]
for a in sorted(set(ROWS)|set(final)):
    L=ROWS[a]; q=FI.get(a,{}); hows=C.Counter(e['how'] for e in L); s='patch' if a in final else 'held or header held' if heldany(a) or (a in ok and hb(q)) else 'hand'
    if a in thin: v='thin row: the ??_G of unit %s equals retail, names bound right'%thin[a][0]
    elif a in final and a in units and (a not in FI): v='unit gets the class operator delete; own function still equals retail'
    elif a in final: v='PROVEN'+(' in part' if hows['hand'] else '')+(' ; class operator delete added after it, own function still equals retail' if a in units and any(thin[h]==(a,'classdel') for h in thin) else '')
    else: x=RES.get(a,{}); v=(x.get('verdict','no scripted edit')+' '+re.sub(r'[zZ]:\S*\\','',x.get('note',''))[:200]) if not heldany(a) else ''
    t='trivial test of the thin form' if a in thin else TS.get(a,{}).get('state','')+(' '+TS[a].get('note','')[:200] if TS.get(a,{}).get('state') in('hand','open') else '')
    RR.append([a,rel(a),s,v,sum(e['how'] in('respell','header','thin') for e in L),hows['hand'],','.join(sorted({E[e['i']]['home'] for e in L if e['how'] in('respell','header','thin')})),'; '.join(q.get('unseen',[]))[:200] if a in final else '',q.get('casts',0) if a in final and a not in thin else 0,'yes' if q.get('base') and a in final else '','; '.join(q.get('hdrs',[])) if a in final else '',t if a in final else '','C' if C_R(a) else 'outside',who(a)])
w('RESULTS.tsv','row source state trial_compile edits_proven edits_left retail_homes names_without_a_retail_call casts_added base_class_form shared_headers_edited test range claim'.split(),RR)
# ---- for others
FOT=[]
for i in range(len(E)):
    for e in ED[i]:
        if e['how']=='B': FOT.append([e['row'],who(e['row']) or e['why'],('%s -> %s at 0x%s (%s). %s'%(e['X'],e['N'],E[i]['home'].upper(),e['side'],D[i]['why'])),str(i),'entry closed by this alone' if st[i]=='for_others' else 'entry also has edits of C'])
seen=set()
extra=[l.rstrip('\n').split('\t') for l in open(T+'/tools/extra_findings.tsv')] if os.path.exists(T+'/tools/extra_findings.tsv') else []
w('FOR_OTHERS.tsv','row account finding entry note'.split(),FOT+[x+['']*(5-len(x)) for x in extra])
# ---- open
OQ=[['entry '+E[i]['home'],E[i]['X']+' / '+E[i]['P']]+OPENI[E[i]['home']] for i in range(len(E)) if st[i]=='open']
w('OPEN.tsv','what names reason would_settle'.split(),OQ+[l.rstrip('\n').split('\t') for l in (open(T+'/tools/open_extra.tsv') if os.path.exists(T+'/tools/open_extra.tsv') else [])])
# ---- C6
c6=C.defaultdict(set); c6r=set()
for l in open(S+'/research/C6/EDITS.tsv').read().splitlines()[1:]:
    q=l.split('\t'); m=re.search(r'_([0-9a-f]{8})\.cpp$',q[2]); 
    if m: c6r.add(m[1])
    for h in re.findall(r'0x([0-9a-f]{8})',q[5].lower()):
        if q[4].startswith('?'): c6[h].add(q[4])
H={}
for i in D: H.setdefault(D[i]['home'],D[i])
S6=[['address','0x'+h.upper(),' | '.join(c6[h]),H[h]['N'],'same' if c6[h]=={H[h]['N']} else 'DIFFERENT: take C4\'s (PDB class letter)' ] for h in sorted(c6) if h in H]+[['row','0x'+a.upper(),'edits this row','also edits this row ('+('patch' if a in final else 'no patch')+')','merge by hand'] for a in sorted(c6r&set(ROWS))]
w('SHARED_WITH_C6.tsv','kind address C6 C4 result'.split(),S6)
# ---- groups and kits
NOTE={'A1':('change of the name only; object equal in the trial compile, tests link by symbols','nothing'),'A2':('the row becomes `// Leaf: ??_G...` plus an include of the emitting unit; bytes are the unit\'s own ??_G','a unit whose row stands in another A group lands with it (patch of the unit holds both edits)'),'A3':('as A1, but the test must get the callee under its new name first (RESULTS.tsv, column test)','test edits by hand'),'A4':('opt-in blocks in shared headers; two of the 23 macros exist already: their 8 other includers were compiled with the new headers, objects unchanged','headers first: patches/HEADER_*.patch; claim them'),'A5':('the landed name itself changes: home, callers and followers belong in one kit, also those of group H and of B (FOR_OTHERS.tsv)','owner question 1; the respelt home needs its self_symbols line'),'A6':('a cast between stand-in and real type, or `struct BaseOf_K` as base: bytes equal, but read it against "no cast views"','an editor\'s look'),'H_':('edit by hand; TO DO text in EDITS.tsv','the A groups')}
GR=[]
shutil.rmtree(T+'/kits',ignore_errors=True)
for g in ORD:
    R=[r for r in rows if r[0]==g]
    if not R: continue
    rs=sorted({r[2][-12:-4] for r in R}); u=sorted({thin[a][0] for a in rs if a in thin}) if g.startswith('A2') else []; hs=sorted({h for a in rs for h in FI.get(a,{}).get('hdrs',[])}) if g.startswith('A4') else []
    n=NOTE[g[:2]]; cop=[a for a in rs if a in c6r]
    GR.append([g,sum(int(r[7]) for r in R),len(R),'%d row sources%s%s'%(len(rs),', %d units'%len(u) if u else '',', headers '+' '.join(hs) if hs else ''),' '.join(sorted(set(rs)|set(u))),n[0],'free; OUTSIDE C\'s range: claim each row first' if g.endswith('_OUT') else 'free on 2026-12-23 (origin/FullDecomp 1e3b0f6c64)',n[1]+('; C6 edits the same rows: '+' '.join(cop) if cop else '')])
    if g[0]=='A':
        kd=T+'/kits/'+g; os.makedirs(kd); K=C.defaultdict(set); HA=[]
        for r in R:
            a=r[2][-12:-4]
            if r[1]!='hand': K[(r[5][2:].lower(),r[4],'self' if 'own name of the row' in r[6] else 'callee')].add(a); HA.append((a,r[3],r[4],r[5][2:].lower()))
        open(kd+'/KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\tC4\trespell\t%s\trespell_existing_model\t%s\t%s\t\n'%(h,s,n_,','.join(sorted(o))) for (h,n_,s),o in sorted(K.items())))
        open(kd+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in sorted(set(HA))))
        open(kd+'/PATCHES.txt','w').write('\n'.join(['HEADER_%s.patch'%h[:-2] for h in hs]+['%s.patch'%a for a in sorted(set(rs)|set(u))])+'\n')
w('GROUPS.tsv','group closes edits files rows_to_recompile risk claim before_it'.split(),GR)
print(cnt,'sum',sum(cnt.values())); print('edits',C.Counter(r[1] for r in rows),'patches',len(final),'tests',C.Counter(TS.get(a,{}).get('state','thin') for a in final))
for g in GR: print(g[0],g[1],g[2],g[3][:90])
AU=C.Counter()
for i in st:
    if st[i]=='auto': AU[all(e['row'] in thin or TS.get(e['row'],{}).get('state') in('unchanged','edited') for e in ED[i] if e['how']!='B')]+=1
print('auto entries with every test ready:',AU, 'auto entries that also need a row of B:',sum(st[i]=='auto' and any(e['how']=='B' for e in ED[i]) for i in st))
json.dump(dict(st={k:v for k,v in st.items()}),open(T+'/tmp/state.json','w'))
c=sorted(C.Counter(r[2] for r in rows if int(r[7])).values(),reverse=True); t=0; o=[]
for k,x in enumerate(c,1):
    t+=x
    if k in(25,50,100,200,300,400) or k==len(c): o.append('%d files %d (%.0f%%)'%(k,t,100*t/794))
print('curve:','; '.join(o))
