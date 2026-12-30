from an4 import *
from pairs import P,RES,code,cl
from tk import kind
import csv
def toks(t):
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S);return re.findall(r'[A-Za-z_]\w*|\d\w*|"(?:\\.|[^"\\])*"|::|->|[^\s\w]',t)
KW=set('if else for while do return switch case default break continue new delete sizeof const static extern struct class union enum template typename namespace virtual inline volatile public private protected void int long short char bool float double unsigned signed this operator reinterpret_cast static_cast const_cast true false'.split())
def cls(k,f):
    a,b=head(f),text(k,f)
    if b is None:return 'no text'
    if a is None:return 'new'
    if a==b:return 'equal HEAD'
    ta,tb=toks(a),toks(b)
    if ta==tb:return 'comment only'
    n=lambda t:[x if x in KW or not re.match(r'[A-Za-z_]',x) else 'I' for x in t]
    return 'names' if n(ta)==n(tb) else 'structure'
# hand edits
HOW=C.defaultdict(lambda:C.defaultdict(C.Counter))
for r in tsv(O+'HOW_KIT.tsv'):
    if r['state'] in('how','check'):HOW[r['kit']][r['file']][r['state']]+=1
SAME=C.defaultdict(C.Counter);NOTHING=C.defaultdict(set)
for r in tsv(O+'read/SAME.tsv'):
    w=r['what'];x='open' if w.startswith('HAND') else 'flag' if w.startswith('ONLY') else 'void';SAME[r['kit']][x]+=1
    if x=='void':NOTHING[r['kit']].add(r['address'])
FAU=C.defaultdict(list)
for r in tsv(O+'read/FAULTS.tsv'):FAU[r['kit']].append(r['row'])
CAT={r['address'] for r in tsv(O+'CATALOG.tsv')}
LOC=C.defaultdict(int)
# --- edges: (before, after) -> list of (type, text)
E=C.defaultdict(list)
for (a,b),fs in P.items():
    s=[fa(f) for f in fs if isrc(f)];h=[os.path.basename(f) for f in fs if ihdr(f)];t=[fa(f) for f in fs if itest(f) and fa(f) not in s]
    if h:E[a,b].append(('header','header '+' '.join(h)))
    if s:E[a,b].append(('file','%d rows %s'%(len(s),' '.join(sorted(s)[:6])+(' ..' if len(s)>6 else ''))))
    if t and not s:E[a,b].append(('file','tests '+' '.join(t[:4])))
def add(a,b,ty,w):E[a,b].append((ty,w))
add('C_GETSUBDEF_1','C_GETSUBDEF_3','clash','6b: 005cbc36 of C_GETSUBDEF_1 cures the 8 clashes of the 6b trial (STATE_KITS_D1.md, section 2)')
add('C_GETSUBDEF_1','C_NGDEL_2','thin','007783d0 becomes a thin row of 007744a0, whose text C_GETSUBDEF_1 changes')
add('C_WSCRIPT_4','C_NTEXT_3','thin','007bab30 becomes a NEW thin row of 007b9fc0, whose text C_WSCRIPT_4 changes')
add('C_WCURE_16','C_NHEAD_1','header','00ef8d30 uses FABLE_RETAIL_CVILLAGER_CRATE, which C_WCURE_16 puts into CPersonalScript_EmptyScript.h')
add('C_WCURE_16','C_NHARD_18','reader','00ef3000 begins to read CPersonalScript_EmptyScript.h, whose text changes for every reader')
add('C_WCURE_16','C_WCURE_3','reader','00ef7be0 00ef80a0 read, 00ef7600 begins to read (through the source 00ef5ff0) CPersonalScript_EmptyScript.h')
add('C_NMIX_1','C_NMIX_17','moved','00c55270 and its 13 thin rows went to C_NMIX_1: C_NMIX_17 leaves them out')
add('C_GETSUBDEF_3','C_NCURE_6','moved','005c3180 left C_NCURE_6');add('C_GETSUBDEF_3','C_NCURE_7','moved','006b1a20 006b1d30 007f53b0 left C_NCURE_7');add('C_ONEFILE_3','C_NCURE_20','moved','00b3c5d0 left C_NCURE_20')
add('C_NSOUND_2','C_NTEXT_5','reader','29 rows that join C_NTEXT_5 read a header text C_NSOUND_2 changes (lanes/CD2/n2/r88.txt)')
add('C_NSOUND_3','C_NSOUND_1','name','00c120a0 calls 00c20840 by the name C_NSOUND_3 gives; the row joins C_NSOUND_3')
for r in tsv(O+'read/FAULTS.tsv'):
    if r['kit'] in('C_NSOUND_1',):continue
    for k in set(re.findall(r'C_[A-Z0-9]+_\d+',r['what'])):
        if k!=r['kit'] and (LANE[k] in '34' or LANE[r['kit']] in '34'):add(k,r['kit'],'name','row %s calls a home that %s renames'%(r['row'],k))
for a,b,w in(('C_GETSUBDEF_2','C_NMIX_24','caller 00859ef0 of 0085b0d0'),('C_WEATHER_1','C_NMIX_24','callers 00b54890 00b54e30 of 00b54100 00b54210'),('C_GETSUBDEF_3','C_NHARD_17','0041e6d3 reads the data 013b8a98'),('C_ONEFILE_2','C_NHARD_17','0099b720, home in lib_wide_string.cpp')):add(a,b,'name',w)
HARD={'file','header','thin','clash'}          # one after the other: build and landing (gate says STALE, or it does not compile / clash)
hard={e for e,v in E.items() if any(t in HARD for t,_ in v)}
from collections import defaultdict
suc=defaultdict(set);pre=defaultdict(set)
for a,b in hard:
    if a in LANDED:continue
    suc[a].add(b);pre[b].add(a)
@functools.lru_cache(None)
def tail(k):
    m=max([tail(s) for s in suc[k]] or [()],key=len);return (k,)+m
def allafter(k,o=None):
    o=set() if o is None else o
    for s in suc[k]:
        if s not in o:o.add(s);allafter(s,o)
    return o
VOID=C.defaultdict(list)
for k in ME:
    for n in NEED[k]:
        if n in LANDED:VOID[k].append(n+' (landed)')
        elif (n,k) not in E:VOID[k].append(n+' (nothing shared)')
        elif (n,k) not in hard:VOID[k].append(n+' (soft: '+E[n,k][0][0]+')')
DONE={k for k in ME if k in LANDED}|{'C_SHARED_3'}
def item(k):
    src={f for f in ED[k] if isrc(f)};n=C.Counter();op=C.defaultdict(C.Counter)
    for f in ED[k]:
        q=HOW[k].get(f)
        if q:op['src' if isrc(f) else 'hdr' if ihdr(f) else 'test'].update({'files':1,**q})
    W_={i for t,i in IT[k] if t=='W'};wf=set()
    for f in src:
        a=fa(f)
        if a in W_ or a in CAT or TH.get(a,set())&W_-{x for x in W_ if SX.get(x) in src}:wf.add(f)
    void={SX.get(a) for a in NOTHING[k]};lo=hi=own=nm=0;c=C.Counter()
    for f in src-void:
        x=cls(k,f);c[x]+=1;tf=TX.get(fa(f));kd=kind(text(k,tf) or head(tf) or '') if tf else 'model'
        body=f in wf
        if kd=='own':own+=1;continue
        if body:lo+=1
        if body or x in('structure','new','equal HEAD','no text'):hi+=1
    return dict(src=len(src),files=len(ED[k]),hdr=sum(map(ihdr,ED[k])),tests=sum(map(itest,ED[k])),op=op,void=len(void),lo=lo,hi=hi,own=own,w=len(wf),c=c)
def avail(a,b):
    """can the second text be made now?"""
    fs=P.get((a,b),[]);o=[f for f in fs if HOW[a].get(f)] if a not in IN else []
    if a in IN or a in('C_WEATHER_1','C_SHARED_3'):return 'now'
    return 'now' if not o else 'after the hand work of %s on %d of the %d files'%(a,len(o),len(fs))
if __name__=='__main__':
    out=[];I={}
    for k in ME:I[k]=item(k)
    head_=['lane','kit','kind','state','rows','files','headers','test_files','thin_rows_join','hand_files_open','hand_lines_how','hand_lines_check','of_these_headers','of_these_tests','texts_equal_HEAD_open','rows_nothing_to_do','faulty_texts','rows_body_or_flag_changes','tests_to_write_low','tests_to_write_high','tests_with_own_object','needs_in_order','needs_void_now','kits_before_hard','why_before','second_text_can_be_made','soft_links','kits_behind_direct','kits_behind_all','chain_behind_len','chain_behind','free']
    for k in ME:
        i=I[k];st='landed' if k in LANDED else 'gate passed, queued' if k=='C_SHARED_3' else STATE.get(k,'not begun');op=i['op'];done=k in IN or k in LANDED
        b=sorted(pre[k],key=lambda x:POS[x]);why='; '.join('%s: %s'%(a,', '.join(w for t,w in E[a,k] if t in HARD)) for a in b)
        soft=[(x,t,w) for (x,y),v in E.items() if y==k and (x,y) not in hard for t,w in v]+[('to '+y,t,w) for (x,y),v in E.items() if x==k and (x,y) not in hard for t,w in v]
        t=tail(k)[1:];aft=allafter(k);real=[x for x in b if x not in QUEUED]
        fr='landed' if k in LANDED else 'done, waits for landing' if k in DONE else 'yes' if not b and not suc[k] else 'can start and land; %d kits wait'%len(aft) if not real else 'no'
        tot=lambda s:sum(op[x][s] for x in op)
        out.append([LANE[k],k,ORD[k]['kind'],st,i['src'],i['files'],i['hdr'],i['tests'],len(JO[k]),*(['0 (draft)']+[0]*4 if done else [tot('files'),tot('how'),tot('check'),op['hdr']['files'],op['test']['files']]),0 if done else SAME[k]['open'],0 if done else i['void'],len(FAU[k]),*([0]*3 if k in DONE else [i['w'],i['lo'],i['hi']]),i['own'],ORD[k]['needs kits'],'; '.join(VOID[k]) or '-',' '.join(b) or '-',why or '-','; '.join('%s: %s'%(a,avail(a,k)) for a in b) or '-','; '.join('%s [%s] %s'%x for x in soft) or '-',' '.join(sorted(suc[k],key=lambda x:POS[x])) or '-',len(aft),len(t),' > '.join(t) or '-',fr])
    with open(S+'swarm/DEPS.tsv','w') as f:
        f.write('\t'.join(head_)+'\n')
        for r in out:f.write('\t'.join(map(str,r))+'\n')
    for r in out:
        d=dict(zip(head_,r));print(d['lane'],d['kit'][2:],d['kind'][:9],d['state'][:9],'r',d['rows'],'f',d['files'],'h',d['headers'],'| hand',d['hand_files_open'],d['hand_lines_how'],d['hand_lines_check'],'hdr',d['of_these_headers'],'t',d['of_these_tests'],'eqH',d['texts_equal_HEAD_open'],'void',d['rows_nothing_to_do'],'flt',d['faulty_texts'],'| W',d['rows_body_or_flag_changes'],'tests',d['tests_to_write_low'],d['tests_to_write_high'],'own',d['tests_with_own_object'],'| before',d['kits_before_hard'],'| behind',d['kits_behind_all'],'len',d['chain_behind_len'],'|',d['free'])
    print('totals not done: hand files',sum(r[9] for r in out if isinstance(r[9],int)),'low',sum(r[18] for r in out),'high',sum(r[19] for r in out),'rows',sum(r[4] for r in out if r[1] not in DONE))
    print('free',[r[1] for r in out if r[-1]=='yes'].__len__())
    print('r88',sum(1 for a in rd(S+'lanes/CD2/n2/r88.txt').split() if SX.get(a) in ED['C_NTEXT_5']),'edited',sum(1 for a in rd(S+'lanes/CD2/n2/r88.txt').split() if SX.get(a) in JO['C_NTEXT_5']),'joined in NTEXT_5')
