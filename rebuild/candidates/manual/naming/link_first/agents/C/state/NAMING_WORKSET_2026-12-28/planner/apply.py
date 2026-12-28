"""apply.py: the finished text of every file that N or W touches -> ready/<path> (fixed kits with a patch: ready_fixed/KIT/<path>), APPLY.tsv, HOW.tsv, CATALOG.tsv.
Order for one file: W draft (or today's text; headers: hdr/) + hunks of prepared patches + line edits of N + "// Leaf:" lines. A file that a fixed kit changes too: on top of that kit's patch."""
from model2 import *
import shutil
from patches import *
HOW=[('file','address','state','what')];AP=[('file','W draft','patches applied','edits applied','already there','not applicable','how left','derived','notes','conflicts','state','base')];CAT=C.OrderedDict()
ID=re.compile(r'[A-Za-z_]\w*');KW=set('void int long bool char float double short unsigned signed const struct class return if else for while static extern public private protected virtual inline template typename new delete this true false __fastcall __thiscall __stdcall __cdecl std allocator define include namespace union enum typedef operator'.split())
# --- line edits
class Text:
    """lines of the draft, each with the line numbers of the base text it stands for"""
    def __init__(s,base,cur):
        s.B=base.split('\n');s.L=cur.split('\n');s.m={};s.log=C.defaultdict(list)
        if base==cur:s.m={i:i for i in range(len(s.B))}
        else:
            for a,b,n in difflib.SequenceMatcher(None,s.B,s.L,autojunk=False).get_matching_blocks():
                for k in range(n):s.m[a+k]=b+k
    def near(s,i):
        if i in s.m:return s.m[i]
        lo=max([k for k in s.m if k<i],default=None);return min(len(s.L)-1,(s.m[lo]+i-lo) if lo is not None else i)
    def sub(s,i,old,new,every):
        t=s.L[i];s.L[i]=t.replace(old,new) if every else t.replace(old,new,1)
        if new=='' and not s.L[i].strip():s.L[i]=None
        s.log[i].append((old,new))
    def edit(s,l,old,new,every=False):
        """'applied' / 'already' / 'moved' / None"""
        old=old.replace('\r','');new=new.replace('\r','');n=old.count('\n')
        i=l-1 if isinstance(l,int) and l>0 else None;j=s.near(i) if i is not None else None
        if new=='' and j is not None and i in s.m and s.L[j] is None:return 'already'
        has=lambda k:s.L[k] is not None and old in s.L[k]
        if n:                                                                  # several lines
            for k in sorted(range(len(s.L)),key=lambda k:abs(k-(j or 0))):
                w=s.L[k:k+n+1]
                if len(w)==n+1 and all(x is not None for x in w) and old in '\n'.join(w):
                    s.L[k]='\n'.join(w);s.L[k+1:k+n+1]=[None]*n;s.sub(k,old,new,False);return 'applied'
            return 'already' if new and new in s.text() else None
        if j is not None and i in s.m and has(j):
            if old in new and new in s.L[j] and s.log.get(j):return 'already'
            s.sub(j,old,new,every);return 'applied'
        if j is not None and i in s.m and s.log.get(j) and s.L[j] is not None:     # another edit has changed the line first: carry its change into this one
            o2,n2=old,new
            for a,b in s.log[j]:
                if a and a in o2:o2=o2.replace(a,b);n2=n2.replace(a,b)
                elif a and old in a:
                    if new and new in b or new in s.L[j]:return 'already'
            if o2!=old and o2 in s.L[j]:
                if o2==n2 or n2 in s.L[j]:return 'already'
                s.sub(j,o2,n2,every);return 'applied'
        if j is not None and new.strip() and any(x is not None and new.strip() in x for x in s.L[max(0,j-3):j+4]):return 'already'
        c=[k for k in range(len(s.L)) if has(k)]
        if c and (len(old.strip())>=8 or len(c)==1):
            k=min(c,key=lambda k:abs(k-(j or 0)))
            if len(c)==1 or abs(k-(j or 0))<=6 and len([q for q in c if abs(q-j)==abs(k-j)])==1:s.sub(k,old,new,every);return 'moved'
        N=lambda x:re.sub(r'\s+',' ',x).strip()
        if new.strip() and N(new) in N(s.text()):return 'already'
        return None
    def text(s):return '\n'.join(x for x in s.L if x is not None)
def renames(a,own=None):
    """identifier -> new identifier, as the line edits of address a show it without doubt"""
    M={};bad=set()
    def put(x,y):
        if x==y:return
        if x in M and M[x]!=y:bad.add(x)
        M[x]=y
    for e in D[a]['edits']:
        if 'old' in e and 'new' in e:
            if '// Leaf:' in e['old']:continue
            o=[x for x in ID.findall(e['old']) if x not in KW];n=[x for x in ID.findall(e['new']) if x not in KW]
            r=[x for x in dict.fromkeys(o) if x not in n];z=[x for x in dict.fromkeys(n) if x not in o]
            if len(r)==1 and len(z)==1:put(r[0],z[0])
    return {k:v for k,v in M.items() if k not in bad}
LEAFADD=re.compile(r'add (?:the )?line "(// Leaf: [^"]+)"');EVERY=re.compile(r'every place|all places|every occurrence|each place',re.I)
DEL=re.compile(r'^delete (?:the|this) (?:line|declaration|text|constant)\b|^delete: ',re.I)
E=C.defaultdict(list)                                                             # file -> [(address, edit)]
WORKN=[a for a in D if a not in LATER and a not in INKIT]
for a in WORKN:
    for e in D[a]['edits']:
        if e['f'] not in SKIPF:E[e['f']].append((a,e))
    for h in D[a]['hdr']:                                                         # a header that the answer names without saying what to write
        if 'SizeDeletingDtor' not in h and not any(e['f']==h for e in D[a]['edits']) and not (h in HF and HF[h]!='unchanged' and wt(h) is None):E[h].append((a,{'f':h,'how':'named as a changed header, but no edit gives the text: it must %s %s'%('be written and declare' if wt(h) is None else 'declare, behind a new default-off switch,',D[a]['right'][:200])}))
HF_=C.defaultdict(list)
for x,it in HI.items():
    for f in it['files']:HF_[f].append(x)
SLIP=re.compile(r'(?m)^([^\n/]*;\s*)// 0x[0-9A-Fa-f]{8}(?=[A-Za-z_~])([^\n]*?;)(\s*//[^\n]*)$')
def finish(f,only=None):
    """-> dict(text, base, ...) for one file; only = items whose changes are wanted (None: all)"""
    if only is None:EE,HH,wd=E[f],HF_[f],True
    else:EE=[ae for ae in E[f] if ae[0] in only];HH=[x for x in HF_[f] if x in only];wd=any(('W',r) in only for r in SRC[f]['rows']) if f in SRC else False
    b=bt(f);q=dict(f=f,draft='',pat=0,ap=0,al=0,no=0,how=0,der=0,note=0,conf=0,base='tree',W=[]);H=[]
    say=lambda a,st,t:H.append((f,a,st,t))
    if f in HF and not f.startswith('rebuild/src'):cur=rd(ORD+'hdr/'+f[len('rebuild/include/'):]);q['draft']='hdr'
    elif f in SRC and wd:
        cur=rd(SRC[f]['path']);q['draft']=SRC[f]['origin'];q['W']=SRC[f]['rows']
        for o_,n_ in DRAFT_EDIT.get(fa(f),()):
            if cur.count(o_)==1:cur=cur.replace(o_,n_)
            else:say('-','check','a line that belongs into the draft finds no place: '+n_[:200].strip())
    else:cur=b
    crlf=bool(b and '\r\n' in b)
    if b is None and cur is None:                                               # a file that is to be made
        for a,e in EE:q['how']+=1;say(a,'how','NEW FILE: '+str(e.get('how') or e.get('new') or ''))
        for x in HH:
            h=parts(PFILE[x[0]]).get(f)
            if h and cur is None:
                cur=patch('',h)
                if cur:q['pat']+=1
        q['text']=cur;q['H']=H;return q
    b=(b or '').replace('\r\n','\n');cur=cur.replace('\r\n','\n')
    if fa(f) in HAND and q['draft'] and os.path.dirname(SRC[f]['path'])==ORD+'decided':                       # a finished text of main: it has the naming edits already
        for z,e in EE:say(z,'auto',('line %s: '%e['l'] if e.get('l') else '')+str(e.get('how') or e.get('new') or '')[:300]+'   [done, proved by compile: %s]'%HAND[fa(f)])
        q['au']=len(EE);q['text']=cur.replace('\n','\r\n') if crlf else cur;q['H']=H;return q
    # 1. prepared patches: on the base text, then merged with the draft
    pt=b;used=set();done=set();fk=[k for k in FIXED if f in FIXED[k] and k not in HK]
    for k in fk:
        if k in PFILE and f in parts(PFILE[k]):
            z=chain(f,k)
            if z is None:
                q['how']+=1;q['conf']+=1;say('-','how','the patch of %s and the new switches of hdr/ change the same lines: ready_merge/ holds both with conflict marks'%k)
                y=patch(wt(f),parts(PFILE[k])[f]);
                if y is not None:wr(ORD+'ready_merge/'+f,merge3(cur,wt(f),y)[0])
            elif q['draft']=='hdr':cur=z.replace('\r\n','\n');q['base']+=' + '+k
            else:pt=z.replace('\r\n','\n');q['base']+=' + '+k
        else:q['base']+=' + '+k+' (no text here: stage.sh with the tree after its landing merges it)'
    for x in HH:
        h=parts(PFILE[x[0]]).get(f)
        if not h:continue
        z=patch(pt,h)
        if z is not None:pt=z;q['pat']+=1
        elif patch(b,h,True) is not None:q['al']+=1
        else:q['how']+=1;say(x[1],'how','hunk of %s does not apply on today\'s tree (state in KITPATCH: %s): make it anew from %s'%(x[0],HI[x]['state'].get(f),PFILE[x[0]]))
        used.add(PFILE[x[0]])
    for a,e in EE:
        if 'how' in e and 'new' not in e and HUNK.search(e['how']):
            for n in PQ.findall(e['how']):
                p=patchfile(n)
                if p and p in used:done.add(id(e))
                elif p and f in parts(p):
                    z=patch(pt,parts(p)[f]);used.add(p)
                    if z is not None:pt=z;q['pat']+=1;done.add(id(e))
                    elif patch(b,parts(p)[f],True) is not None:q['al']+=1;done.add(id(e))
                    else:
                        used.discard(p);pl=[x[1:].strip() for x in parts(p)[f].split('\n') if x[:1]=='+' and x[:3]!='+++' and len(x.strip())>4];S1={x.strip() for x in pt.split('\n')}
                        if pl and sum(x in S1 for x in pl)>=.9*len(pl):q['al']+=1;done.add(id(e))          # the same change came with a kit's patch
                    if id(e) in done:
                        rest=re.sub(r"^lines? [\d/,\- and]+: ",'',e['how']);rest=re.sub(r"(git )?apply (this file's|the) hunk of \S+\.patch|git apply \S+",'',rest).strip(' .;')
                        if len(rest)>25:q['note']+=1;say(a,'note','patch %s applied; its text said also: %s'%(os.path.basename(p),rest[:400]))
                    break
    if pt!=b:
        z,n=merge3(cur,b,pt)
        if n:
            q['conf']+=1;q['how']+=1;say('-','how','the prepared change (%s) and the W draft change the same lines; only the draft is in ready/; both, with conflict marks, in ready_merge/ at the same path'%', '.join([k for k in fk if k in PFILE]+[os.path.relpath(p,S) for p in sorted(used)]))
            wr(ORD+'ready_merge/'+f,z)
        else:cur=z
    # 2. line edits, longest old text first on the same line
    T=Text(b,cur);ren={};left=[]
    ED=sorted(EE,key=lambda ae:(ae[1].get('l') if isinstance(ae[1].get('l'),int) else 0,-len(ae[1].get('old','')),ae[0]))
    for a,e in ED:
        if id(e) in done:continue
        if (a,f) in HALF and 'new' in e:q['how']+=1;say(a,'how','line %s: [%s]  ->  [%s]   %s; together with the other edits of this address and of 00c1b950 (alone the line does not compile)'%(e.get('l'),e.get('old','')[:200],e['new'][:200],e.get('how','')));continue
        if 'new' in e and 'old' in e:
            r=None
            if e['old'].startswith('// Leaf:') and re.match(r'// Leaf: \S+$',e['new'].rstrip()) and fa(f)==a:          # the own Leaf line: always the decided name
                k=next((i for i,x in enumerate(T.L) if x is not None and x.startswith('// Leaf:')),None)
                if k is not None:r='already' if T.L[k].startswith(e['new'].rstrip()) else 'applied';T.L[k]=re.sub(r'// Leaf:[ \t]*\S+',lambda m:e['new'].rstrip(),T.L[k],count=1);T.log[k].append((e['old'],e['new']))
            r=r or T.edit(e.get('l'),e['old'],e['new'],bool(EVERY.search(e.get('how',''))))
            if r=='already':q['al']+=1
            elif r:q['ap']+=1
            else:
                q['no']+=1;w=e['old'].strip().split('\n')[0][:120];c=difflib.get_close_matches(w,[x[:120] for x in T.text().split('\n') if x.strip()],1,.45)
                say(a,'not applicable','line %s: old text not found: %s  ->  %s   [%s; nearest text now: %s]'%(e.get('l'),e['old'][:200],e['new'][:300],'the %s has rewritten the place'%('W draft' if q['draft'] and pt==b else 'prepared patch') if q['draft'] or pt!=b else 'another edit',c[0].strip() if c else 'none'))
            if r=='moved':q['note']+=1;say(a,'note','line %s: applied at another place than given: %s'%(e.get('l'),e['old'][:120]))
            if r and e.get('how') and not re.match(r'comment text only|every place|delete',e['how']):
                if re.match(r'the row has no Leaf line: add one',e['how']) and fa(f)==a:
                    if '// Leaf:' not in T.text():k=T.near((e.get('l') or 1)-1);T.L[k]='// Leaf: '+D[a]['right']+'\n'+(T.L[k] or '')
                elif re.match(r'only this word on the line|see line|inside the anonymous|whole line$',e['how']):q['note']+=1;say(a,'note','line %s: %s'%(e.get('l'),e['how'][:400]))
                else:q['how']+=1;say(a,'check','line %s is changed, but the edit asks for more: %s'%(e.get('l'),e['how'][:500]))
        else:left.append((a,e))
    for a,e in left:
        h=e['how'];m=LEAFADD.search(h)
        if m and 'old' not in e:
            t=T.text()
            if m[1] in t:q['al']+=1;continue
            k=next((i for i,x in enumerate(T.L) if x is not None and x.startswith('// Leaf:')),None)
            if k is not None:T.L[k]=m[1]
            else:T.L[0]=(T.L[0] or '')+'\n'+m[1]
            q['ap']+=1
            rest=LEAFADD.sub('',h);rest=re.sub(r'(after|to|under|below|before) (the )?(title|header|first|top) ?(comment)?( line)?|under line \d+','',rest).strip(' .;,')
            if len(rest)>25:q['how']+=1;say(a,'how','Leaf line added; still to do: '+h)
            continue
        if DEL.match(h) and 'old' in e and len(h)<90:
            r=T.edit(e.get('l'),e['old'],'')
            if r in('applied','moved'):q['ap']+=1;continue
        if 'old' in e and re.match(r'goes with line|the test (names|stub)|test[:,]',h):
            M=ren.setdefault(a,renames(a));k=[x for x in ID.findall(e['old']) if x in M]
            if k:
                L=[int(e['l'])] if isinstance(e.get('l'),int) else [];L+=[int(x) for x in re.findall(r'\d+',h) if '/tests/' in f and int(x)<=len(T.B)];ok=0
                for l in dict.fromkeys(L):
                    j=T.near(l-1)
                    if (l-1) in T.m and T.L[j] is not None:
                        z=re.sub(r'\b(%s)\b'%'|'.join(map(re.escape,M)),lambda m:M[m[0]],T.L[j])
                        if z!=T.L[j] :T.L[j]=z;ok+=1
                        elif any(M[x] in T.L[j] for x in M):ok+=1
                if ok:q['der']+=1;say(a,'derived','line %s: names put in from the other edits of the address (%s); the text said: %s'%(','.join(map(str,L)),', '.join('%s -> %s'%(x,M[x]) for x in dict.fromkeys(k)),h[:200]));continue
        if '/tests/' in f and 'old' not in e:                                     # "test uses the old spelling (A, B) at lines 1,2"
            m=re.search(r'old (?:spelling|name|names|function|class name)s? \(?([\w~]+(?:, ?[\w~]+)*)\)?',h);w=[x.strip().lstrip('~') for x in m[1].split(',')] if m else [];M=ren.setdefault(a,renames(a));L=[int(x) for y in re.findall(r'lines?(?:\(s\))? ([\d, ]+)',h) for x in re.findall(r'\d+',y)]
            if w and L and all(x in M for x in w) and max(L)<=len(T.B):
                ok=0
                for l in L:
                    j=T.near(l-1)
                    if (l-1) in T.m and T.L[j] is not None:
                        z=re.sub(r'\b(%s)\b'%'|'.join(map(re.escape,w)),lambda m:M[m[0]],T.L[j]);ok+=z!=T.L[j];T.L[j]=z
                if ok:q['der']+=1;say(a,'derived','lines %s: %s, as the edits of the source show; the text said: %s'%(','.join(map(str,L)),', '.join('%s -> %s'%(x,M[x]) for x in w),h[:200]));continue
        gone='old' in e and e['old'].split('\n')[0].strip() not in T.text()
        q['how']+=1;say(a,'how',('line %s: '%e['l'] if e.get('l') else '')+('['+e['old'][:160]+'] ' if 'old' in e else '')+h+('   (the text stands no longer in ready/: perhaps done already by the %s)'%('W draft' if q['draft'] else 'other edits') if gone else ''))
    cur=T.text()
    # 3. rows W without a text
    for r,w in WI.items():
        if w['how'] and f in w['files'] and (only is None or r in only):q['how']+=1;say(r[1],'how','W (%s): '%w['kind']+w['how'])
    # 4. the "// Leaf:" line of the row itself
    a=fa(f)
    if a in D and a not in LATER and row(f) and a not in INKIT and (only is None or a in only):
        m=re.search(r'^// Leaf:[ \t]*(\S+)',cur,re.M);R=D[a]['right'];own=[h for h in H if h[2] in('how','check','not applicable')]
        if not m and '// Leaf:' in b:                                             # a prepared patch has dropped the line
            L=cur.split('\n');L.insert(1 if L[0].startswith('//') else 0,'// Leaf: '+R);cur='\n'.join(L);H[:]=[h for h in H if not(h[2]=='not applicable' and 'old text not found: // Leaf:' in h[3])];q['no']=sum(h[2]=='not applicable' for h in H)
        if m and m[1]!=R:
            if not own and D[a]['kind'] in('home-rename','respell','header-decl','replace-local-class'):
                cur=cur[:m.start(1)]+R+cur[m.end(1):]
                if m[1][0]=='?' and re.sub(r'\W','',m[1])!=re.sub(r'\W','',R):q['how']+=1;say(a,'check','// Leaf: line set to the decided name %s; the text was written for %s: does the declaration agree?'%(R[:200],m[1][:200]))
                else:q['note']+=1;say(a,'note','// Leaf: line set to the decided name (was %s)'%m[1][:200])
            else:q['how']+=1;say(a,'how','the // Leaf: line still says %s, decided is %s'%(m[1][:200],R))
    now=wt(f)
    if now is not None and now!=bt(f) and q['draft']!='hdr':
        z,n=merge3(cur,b,now.replace('\r\n','\n'))
        if n:q['conf']+=1;q['how']+=1;say('-','how','$W has changed since BASE_REV on the same lines: conflict marks in ready/')
        cur=z
    if '<<<<<<< ' in cur:q['conf']=max(1,q['conf'])
    if cur is not None and cur!=b:cur=SLIP.sub(lambda m:m[1]+m[3].lstrip(),cur)          # the new text ends in a comment and the old line went on behind it
    q['text']=cur.replace('\n','\r\n') if crlf else cur;q['H']=H;return q
AU,AL=auto();STALE=set()
def layer(f,q):
    """auto/ over the finished text: only when the text is still the one that auto/ was proved on"""
    a=AU.get(f)
    if q['text'] is None and not(a and a[0]=='-'):return q
    same=a and (a[0]=='*' or a[0]=='-' and q['text'] is None or q['text'] is not None and md(q['text'].replace('\r\n','\n'))==a[0])
    if a and not same:STALE.add(f);return q
    if a and a[1] is not None:wr(ORD+'ready_pre/'+f,q['text']);q['text']=a[1].replace('\n','\r\n') if '\r\n' in q['text'] else a[1];q['base']+=' + auto'
    H=[];new=[]
    for h in q['H']:
        z=AL.get((h[0],h[1],md(clean(h[3]))))
        if h[2] in('how','check','not applicable') and z:
            if z[0]=='done' and a:H.append((h[0],h[1],'auto',clean(h[3])+'   [done, proved by compile: %s]'%z[1]));continue
            if z[0]=='open':H.append((*h[:3],clean(h[3])+'   [script: %s]'%z[1]));continue
        H.append(h)
    for A,p in AL.get(f,()):H.append((f,A,'how','the text of auto/ does not carry the edit of this address yet: '+p))
    q['H']=H;q['how']=sum(h[2] in('how','check') for h in H);q['no']=sum(h[2]=='not applicable' for h in H);q['au']=sum(h[2]=='auto' for h in H)
    if q['text'] is not None and '<<<<<<< ' not in q['text'] and not any(h[1]=='-' and h[2]=='how' for h in H):q['conf']=0
    return q
_ch={}
def chain(f,k):
    """text of f after the fixed kits up to and with k"""
    if (f,k) in _ch:return _ch[f,k]
    t=rd(ORD+'hdr/'+f[len('rebuild/include/'):]) if f in HF else wt(f)
    for j in FIXED:
        if f in FIXED[j] and j not in HK and j in PFILE and f in parts(PFILE[j]):
            z=patch(t or '',parts(PFILE[j])[f])
            if z is None and t is not None and wt(f) is not None and t!=wt(f):         # on the plain tree, then merged
                y=patch(wt(f),parts(PFILE[j])[f]);y,n=merge3(t,wt(f),y) if y is not None else (None,1);z=y if not n else None
            z=z if z is not None else (t if patch(t or '',parts(PFILE[j])[f],True) is not None else None)
            if z is None:t=None;break
            t=z
        if j==k:break
    _ch[f,k]=t;return t
if __name__=='__main__':
    RD=ORD+'ready/';shutil.rmtree(RD,ignore_errors=True);RF=ORD+'ready_fixed/';shutil.rmtree(RF,ignore_errors=True);shutil.rmtree(ORD+'ready_merge',ignore_errors=True);shutil.rmtree(ORD+'ready_pre',ignore_errors=True)
    F=set(E)|set(HF_)|set(SRC)|{f for x in WI for f in ifiles(x)}|set(HF)|{h for a in WORKN for h in D[a]['hdr']}
    tot=C.Counter();st=C.Counter()
    for f in sorted(F):
        if not any((f in E,f in HF_,f in SRC,f in HF)):                           # named, but nobody says what changes
            if any(f in WI[x]['files'] for x in WI):pass
            else:AP.append((f,'n',0,0,0,0,0,0,0,0,'b','named as changed, no edit given'));HOW.append((f,'-','how','a header or row named as changed by '+','.join(a for a in WORKN if f in D[a]['hdr'])[:120]+', but no edit of it is given'));continue
        q=layer(f,finish(f))
        if q['text'] is not None:wr(RD+f,q['text'])
        s='conflict' if q['conf'] else 'b' if q['how'] or q['no'] else 'a';st[s]+=1
        AP.append((f,q['draft'] or 'n',q['pat'],q['ap'],q['al'],q['no'],q['how'],q['der'],q['note'],q['conf'],s,q['base']));HOW.extend(q['H'])
        for k in('pat','ap','al','no','how','der','note','conf','au'):tot[k]+=q.get(k,0)
    for k in FIXED:
        if k in PFILE:
            for f in FIXED[k]:
                if f in parts(PFILE[k]):
                    t=chain(f,k)
                    if t is None:HOW.append((f,'-','how','%s: its patch and hdr/ change the same lines, see ready_merge/'%k));st['fixed kit: patch fails']+=1
                    else:wr(RF+k+'/'+f,t);st['fixed kit files']+=1
    cat=[('address','field','old','new')]
    for r,w in WR.items():
        if w['flags'] is not None and not w['later']:
            z=wdata.newflags(r,w['flags'])
            if z:cat.append(z)
    for l in open(ORD+'AUTO_FLAGS.tsv').read().split('\n')[1:] if os.path.exists(ORD+'AUTO_FLAGS.tsv') else ():
        if l:
            a,f=(l.split('\t')+[''])[:2]
            if index()[0].get(a) not in STALE:
                cat=[z for z in cat if z[0]!=a];z=wdata.newflags(a,f)
                if z:cat.append(z)
    pat={fa(r[0]) for r in AP[1:] if row(r[0]) and int(r[2])};have={r for r,w in WR.items() if w['flags'] is not None and not w['later']}      # flags that go with the prepared patches of the R4 plan
    for p in PFLAGS:
        for l in open(p).read().split('\n')[1:]:
            if l:
                a,f=l.split('\t')[:2]
                if a in pat and a not in have:
                    have.add(a);z=wdata.newflags(a,f)
                    if z:cat.append(z)
    for k in FIXED:                                                             # flags of a fixed kit: the "// Flags:" line of its own text
        for f in FIXED[k] if k in PFILE else ():
            a=fa(f)
            if row(f) and a not in have and f in parts(PFILE[k]):
                m=re.search(r'(?m)^// Flags:(.*)$',chain(f,k) or '');z=wdata.newflags(a,' '.join(re.findall(r'/\w+',m[1]))) if m else None
                if z:have.add(a);cat.append(z)
    tsv(ORD+'ASK.tsv',[('row','what the answer asks for beside its text')]+[(r,x) for r,w in WR.items() if not w['later'] for x in w.get('ask') or ()])
    tsv(ORD+'NOHOME.tsv',[('row','used copy without a home, new in the draft: read it before the kit is built')]+[(r,x) for r,w in WR.items() if not w['later'] for x in w.get('nohome') or ()])
    tsv(ORD+'APPLY.tsv',AP);tsv(ORD+'HOW.tsv',HOW);tsv(ORD+'CATALOG.tsv',cat)
    ne=sum(1 for a in WORKN for e in D[a]['edits'] if e['f'] not in SKIPF)
    print('files %d: %s; N edits %d: line edits done %d, already there %d, patches %d, names derived %d, NOT APPLICABLE %d, free text left %d, remarks %d; auto/: %d edits done by script, %d texts stand on an older ready/ (run auto.sh); flags changed %d'%(len(AP)-1,dict(st),ne,tot['ap'],tot['al'],tot['pat'],tot['der'],tot['no'],tot['how'],tot['note'],tot['au'],len(STALE),len(cat)-1))
