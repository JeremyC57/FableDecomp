# mkpay.py <groupdir> : groupdir/units.tsv (addr<TAB>unit dir) + groupdir/head/payload.json -> groupdir/new/payload.json, oracle.tsv, FORMS.tsv
# Reads Codex text only. Source forms (coordinator, 2026-12-14):
#   minimal  groupdir/ovr/<addr>.cpp exists: the landed file with hand rename edits (EDITS.py)
#   hybrid   the landed file's comments (leading block + full-line inline notes, old spellings updated from groupdir/COMMENT_MAP.tsv or
#            $S/naming/data/comment_map.tsv), one port line, then the Codex unit's text
# Tests: the landed test, unless groupdir/codextest/<addr> exists: then Codex's test under the landed test's leading comment block
#        (ovr/<addr>_test.cpp overrides both).
import sys,json,os,re,shutil,collections
G=sys.argv[1]; S=os.environ['S']; hp=json.load(open(G+'/head/payload.json')); by={e['address']:e for e in hp['result']['authored']}
os.makedirs(G+'/new',exist_ok=True); out=[]; forms=['address\tsource_form\ttest_form\tunit']
BASE=["/O2","/Oy","/W3"]
def rd(p): return open(p,encoding='utf-8',errors='strict').read()
cmap=collections.defaultdict(list)
for p in (S+'/naming/data/comment_map.tsv',S+'/naming/data/comment_map_extra.tsv',G+'/COMMENT_MAP.tsv'):
    if os.path.exists(p):
        for l in rd(p).splitlines():
            q=l.split('\t')
            if len(q)>=3: cmap[q[0]].append((q[1],q[2]))
amap={}
if os.path.exists(S+'/naming/data/anon_map.tsv'):
    for l in rd(S+'/naming/data/anon_map.tsv').splitlines():
        q=l.split('\t'); amap[(q[0],q[1])]=q[2]
dmark=dict(l.split('\t',1) for l in rd(S+'/naming/data/descmark.tsv').splitlines()) if os.path.exists(S+'/naming/data/descmark.tsv') else {}
cdesc={(l.split('\t')[0].lower(),l.split('\t')[1]):(l.split('\t')[2],l.split('\t')[3]) for l in rd('/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/DESCRIPTIVE.tsv').splitlines()[1:] if l.count('\t')>=3}
def lead(t):
    """the leading comment block (// lines and blank lines before the first code line), and the later full-line // comments"""
    L=t.replace('\r\n','\n').split('\n'); i=0
    while i<len(L) and (L[i].lstrip().startswith('//') or not L[i].strip()): i+=1
    head=L[:i]
    while head and not head[-1].strip(): head.pop()
    rest=[l.strip() for l in L[i:] if l.lstrip().startswith('//')]
    return head,rest
def fix(lines,a):
    o=[]
    for l in lines:
        if re.match(r'\s*//\s*(Leaf|Flags):',l): continue
        for old,new in cmap.get(a,[]): l=re.sub(r'(?<![\w])'+re.escape(old)+r'(?![\w])',lambda m:new,l)
        o.append(l)
    return o
for l in open(G+'/units.tsv').read().splitlines():
    if not l.strip() or l.startswith('#'): continue
    a,u=l.split('\t')[:2]; e=dict(by[a]); landed=e['source_cpp']; ltest=e.get('test_cpp','')
    ur=u.split('pass33_return/')[-1]
    if os.path.exists(G+f'/ovr/{a}.cpp'): src=rd(G+f'/ovr/{a}.cpp'); sf='minimal'
    elif os.path.exists(G+f'/leafonly/{a}'):
        # the unit renames nothing in the object: the landed file with only its `// Leaf:` line set to the full decorated symbol
        sym=rd(G+f'/leafonly/{a}').strip(); src=landed
        if re.search(r'^//\s*Leaf:.*$',src,re.M): src=re.sub(r'^//\s*Leaf:.*$',lambda m:'// Leaf: '+sym,src,count=1,flags=re.M)
        else: i=src.index('\n')+1; src=src[:i]+'// Leaf: '+sym+'\n'+src[i:]
        sf='leaf-only'
    else:
        cx=rd(f'{u}/{a}.cpp').replace('\r\n','\n'); head,rest=lead(landed)
        head=fix(head,a); rest=fix(rest,a)
        blk=head[:]
        if rest: blk+=['//','// Landed inline notes (they annotated the code this port replaced; kept for the record):']+['//   '+x.lstrip('/').strip() for x in rest]
        blk+=['//',f'// Body ported onto the shared headers from the Codex pass 33 unit {ur} (naming pass, 2026-12-14). The comments above are the landed','// row\'s; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).']
        src='\n'.join(blk)+'\n'+cx; sf='hybrid'
        if not src.endswith('\n'): src+='\n'
    if a not in dmark and '// Descriptive:' not in src and sf=='hybrid':
        ml0=re.search(r'^//\s*Leaf:\s*(\S+)',src,re.M)
        if ml0 and (a,ml0.group(1)) in cdesc: dmark[a]=f"{cdesc[(a,ml0.group(1))][1]} (basis {cdesc[(a,ml0.group(1))][0]}; Codex pass 33 DESCRIPTIVE.tsv)"
    if a in dmark and '// Descriptive:' not in src:
        mm=re.search(r'^//\s*Leaf:.*\n',src,re.M)
        if mm: src=src[:mm.end()]+'// Descriptive: '+dmark[a]+'\n'+src[mm.end():]
    ml=re.search(r'^//\s*Leaf:\s*(\S+)',src,re.M)
    if ml and '?A0x' in ml.group(1):
        r=amap.get((a,re.sub(r'\?A0x[0-9a-f]{8}','?A0x',ml.group(1))))
        if r: src=src[:ml.start(1)]+r+src[ml.end(1):]
    e['source_cpp']=src; tf='landed'
    ct=f'{u}/{a}_test.cpp'
    if os.path.exists(G+f'/ovr/{a}_test.cpp'): e['test_cpp']=rd(G+f'/ovr/{a}_test.cpp'); tf='edited'
    elif os.path.exists(G+f'/codextest/{a}') and os.path.exists(ct):
        th,_=lead(ltest); cxt=rd(ct).replace('\r\n','\n')
        e['test_cpp']=('\n'.join(th+['//',f'// Test taken from the Codex pass 33 unit {ur}: the landed test does not link or pass against the respelt object. The comments above are the landed test\'s.'])+'\n' if th else '')+cxt
        tf='codex'
    if e['pass_pattern'] not in e.get('test_cpp',''):
        for cand in (f'{a}_TEST PASS', f'PASS_{a}', f'OK_{a}'):
            if cand in e.get('test_cpp',''): e['pass_pattern']=cand; break
    m=re.search(r'^//\s*Leaf:\s*(\S+)',src,re.M)
    if m: e['leaf']=m.group(1)
    f=re.search(r'^//\s*Flags:\s*(.*)$',src,re.M)
    if f and sf=='hybrid':
        fl=f.group(1).split(); extra=[x for x in fl if x not in BASE]
        # the catalog entry will be BASE_FLAGS + exactly these extras (c32book flags rule), which is how the lander regrades
        if extra: e['flags']=extra
        else: e.pop('flags',None)
    out.append(e); forms.append(f'{a}\t{sf}\t{tf}\t{ur}')
json.dump({'result':{'authored':out}},open(G+'/new/payload.json','w'))
shutil.copy(G+'/head/oracle.tsv',G+'/new/oracle.tsv'); open(G+'/FORMS.tsv','w').write('\n'.join(forms)+'\n'); print(len(out),'rows in new payload')
