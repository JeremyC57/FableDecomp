"""dryq.py KIT : the findings of drypass.sh KIT in one list. LINE = an exact line for a list that needs a yes of the coordinator; FAULT = to cure in the kit; NOT RUN = a check without a result (counts as open). Last line DRYQ KIT open n."""
import sys,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/%s/'%K; Q=L+'r/AH_%s/'%K; X=L+'extra/%s/'%K
rd=lambda p:open(p,errors='replace').read().split('\n') if os.path.exists(p) else None
out=[]; add=lambda k,*a:out.append((k,' '.join(a)))
T=rd(L+'dry/%s.txt'%K) or []; full='\n'.join(T)
def part(a,b):
    i=full.find('\n== %s\n'%a); j=full.find('\n== %s\n'%b,i+1) if b else -1; return full[i:j if j>=0 else None].split('\n')[2:] if i>=0 else []
# builder
for l in part('outclash','dry'):   # 2026-12-30: outside copies and local_models.py; their FAULT lines were printed but not listed at the end
    if l.startswith('FAULT'): add('FAULT',l[6:])
if '\n== outclash\n' not in full: add('NOT RUN','outclash')
if not re.search(r'(?m)^OWNREAD %s rows [1-9]'%K,full) or not re.search(r'(?m)^RETAIL rows ',full): add('NOT RUN','own objects: retail.sh, used copies (ownread.sh)')   # 2026-12-30, C_ONE_15
for l in part('builder','ahead'):
    if l.startswith('FAULT'): add('FAULT',l[6:])
    if 'takes away' in l and 'STATIC_ASSERT' not in l: add('FAULT','a header of the kit takes away a line of HEAD:',l.split('takes away:',1)[-1].strip()[:200])
    if 'mkp failed' in l or 'does NOT go in' in l or 'NO test patch' in l or 'patch without text' in l or 'is no row' in l: add('FAULT',l)
if not re.search(r'(?m)^REHD %s rows .* apply$'%K,full): add('FAULT','the header patch does not apply (rehd.sh)')
m=re.search(r'(?m)^LINEPIN headers \d+ moved (\d+)$',full)
if not m: add('NOT RUN','linepin')
for l in T:
    if l.startswith('LINE MOVED'): add('FAULT',l[:260])
if 'HDREQ no header' not in T:
    m=re.search(r'(?m)^HDREQ .*rows (\d+) differ in the kit (\d+) (?:STOP )?outside (\d+)',full); p=re.findall(r'(?m)^HDREQ  part \d rc (\d+)',full)
    if not m or not p or m[1]=='0': add('NOT RUN','header readers (hdreqd.sh)')
    elif m[3]!='0' or any(x!='0' for x in p): add('FAULT','readers of a changed header outside the kit get another text (step 4b): r/%s/hdreqd.txt'%K,m[0][:200])
# go.sh's lists: two names
ea={l.split('\t')[0] for l in rd(X+'EXPECTED_ADD.tsv') or []}; tw=rd(Q+'twoname.txt'); fl={}
if tw is None or not any(l.startswith('AH_%s addresses with two names'%K) for l in tw): add('NOT RUN','twoname')
for l in tw or []:
    if l.startswith('FULL TWO '): fl[l.split()[3]]=l[5:].replace(' AH_%s '%K,' %s '%K,1)
for l in tw or []:
    if l.startswith('TWO ') and l.split()[2] not in ea: add('LINE','TWONAME_OK.txt:',fl.get(l.split()[2],l))
# prekit
pk=rd(Q+'prekit.txt'); ok=set((rd(R+'prekit.ok') or [''])[1:]); seen=[]; h=''
if pk is None or 'PREKIT_DONE' not in pk: add('NOT RUN','prekit')
for l in pk or []:
    q=l.split()
    if '<-' in l: seen.append(h+' '+re.sub(r' +',' ',l.strip()))
    elif q: h=q[0] if re.fullmatch('[0-9a-f]{8}',q[0]) else q[1] if len(q)>1 else ''
    if 'Traceback' in l or 'SELCH STOP' in l: add('FAULT','prekit:',l[:200])
for l in seen:
    if l not in ok: add('LINE','prekit.ok:',l)
for l in sorted(ok-set(seen)-{''}): add('FAULT','prekit.ok has a line that no longer comes:',l)
m=re.search(r'new selves .* strong homes beside another definer (\d+) no name (\[.*?\])','\n'.join(pk or []))
if (not m or m[1]!='0' or m[2]!='[]') and 'selfdef.ok rc 0' not in full: add('LINE','selfdef.ok:',' | '.join(l.replace('AH_','',1)[:200] for l in pk or [] if '**' in l or 'CENSUS' in l) or 'no result')
# the other steps of ahead.sh
for n,p in (('pairhome',r'pairs away from a right name: 0$'),('pairbind',r'pairs, 0 stops$'),('eclose',r'^ECLOSE AH_%s open .* missing 0$'%K),('selchange',r'^HOMECHANGE AH_%s .*-> OK$'%K),('class tables',r'^VT6 %s rows \d+ stops 0 g0 0$'%K),('oldpre',r'^OLDPRE AH_%s .* open lines 0$'%K),('AHEAD_DONE',r'^AHEAD_DONE %s'%K),('AHEAD2_DONE',r'^AHEAD2_DONE %s'%K)):
    if not re.search('(?m)'+p,full): add('FAULT',n+': see dry/%s.txt'%K,*[l[:250] for l in T if n.split()[0].upper() in l][-1:])
if not re.search(r'== basepair\n.*\nrc 0',full): add('FAULT','basepair')
for i,l in enumerate(T):
    if l.startswith('NOT RUN '): add('NOT RUN',l[8:200])
    if re.match(r'STOP \w+(:|$)',l):
        a=[]
        for x in T[i+1:]:
            if re.match(r'(ok  |STOP|NOT RUN|NOT HERE|AHEAD2_DONE|== |Q )',x): break
            a.append(x[:260])
        add('FAULT','ahead2',l[5:],'\n      '+'\n      '.join(a[:12]) if a else '')
# dry.sh
D=[l for l in T if l.startswith('DRY ')]; have={l.split()[1] for l in D}
for n in 'base access tables foreign wrongclass words claims namepairs pre'.split():
    if n not in have: add('NOT RUN','dry.sh',n)
for l in T:
    if l.startswith('DRYIN') and ('STOP' in l or 'no trial' in l): add('FAULT',l)
bad={'base':r'moved: 0 of [1-9]','access':r'rc 0; .*missing none \| names with another letter 0','tables':r'wrong: 0 ','wrongclass':r' 0 of ','words':r'lines: 0$','claims':r'not claimed by C: 0$','pre':r'PRECHECK_PASS'}
for i,l in enumerate(T):
    if not l.startswith('DRY '): continue
    n=l.split()[1]; a=[]
    for x in T[i+1:]:
        if not x.startswith('    ') or x.startswith('    sim:'): break
        a.append(x.strip()[:260])
    if n in bad and not re.search(bad[n],l) or n=='foreign' and a: add('FAULT','dry.sh',l[4:].strip(),'\n      '+'\n      '.join(a[:30]) if a else '')
for l in T:
    if l.startswith('PRELOG '): add('NOT RUN' if ' NOT RUN' in l else 'FAULT','pre-check:',l[7:])
    if l.startswith('CALLER '): add('FAULT','a landed row outside the kit still calls an old name (U); it joins the kit:',l[7:])
# the name moves: exact lines for EXPECTED_ADD.tsv
F=[l for l in part('moves','')]
if not any(l.startswith('===== ') and 'measured' in l for l in F): add('NOT RUN','moves (two.sh gave no tracker.txt)')
cap=''
for l in F:
    m=re.match(r'^ ?(PREDICTED WRONGLY.*?|OUT|CHANGE|ADD|TO AN OPEN.*?|addresses that gain.*?|DESCRIPTIVE LINES.*?):? (\d+)$',l)
    if m: cap=m[1][:60] if m[2]!='0' else ''; m[2]!='0' and add('LINE','EXPECTED_ADD.tsv,',m[1][:70],m[2]); continue
    if l.startswith('SIM '): add('FAULT',l[:280]); continue
    if cap and l.strip() and not l.startswith(('DRY','Q ')): out.append(('',l.strip()[:280]))
if 'DRYPASS_END '+K not in full: add('NOT RUN','the pass did not end')
print('== all findings of %s, %d'%(K,sum(1 for k,_ in out if k)))
for k,t in out: print('Q %-7s %s'%(k,t))
print('DRYQ',K,'open',sum(1 for k,_ in out if k))
