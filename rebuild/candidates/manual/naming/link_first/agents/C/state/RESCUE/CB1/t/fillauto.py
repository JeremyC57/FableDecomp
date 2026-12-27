"""fillauto.py KIT [KEY=text ...]: fills the @@X@@ places of k/KIT.README.md from the logs of the finished checks; a place whose log is not clean stays and is printed.
KEY=text gives or overrides a text (text may be @FILE)."""
import os,re,sys,collections
L=os.environ['L']; K=sys.argv[1]; kd=os.environ['KITS']+'/'+K; p=L+'/k/%s.README.md'%K; t=open(p).read()
rd=lambda f:open(f,errors='replace').read() if os.path.exists(f) else ''
s5=rd(L+'/%s.step56.log'%K); ap=rd(L+'/pm/ap_%s.out'%K); uc=rd(L+'/%s.usedcopies.log'%K); kt=rd(L+'/%s.kt.log'%K); X=lambda a:'0x'+a.upper(); J=lambda v:' '.join(map(X,v)); A={}; look=[]
own=[l.split('\t')[0] for l in rd(kd+'/OWNERS.tsv').splitlines()[1:] if l.strip()]; n=len(own); A['NALL']=str(len(rd(kd+'/rows.txt').split()))   # with the new rows; OWNERS.tsv has none of them
sel=[re.match(r'SELECTION_CHANGE (\w{8}) (\w+) -> (\w+) (.*?)(\?\S+)$',l) for l in s5.splitlines()]; sel=[m.groups() for m in sel if m]
if re.search(r'SELECTION_CHANGE summary: .* 0 not measured',s5):
    bad=[x for x in sel if (x[1],x[2])!=('NODUPLICATES','ANY')]; hom=[x for x in sel if not x[0].startswith('01')]; unw=[x for x in sel if x[0].startswith('01')]
    g=collections.OrderedDict([('d',[]),('t',[]),('h',[])])
    for a,_,_,why,nm in hom:
        k='d' if nm.startswith(('??_G','??_E')) else 'h' if 'stated in HOME_CHANGE' in why else 't' if '?$' in nm else 'x'
        if k=='x': look.append('SELG '+a+' '+nm)
        else: g[k].append(a)
    if bad: look.append('SELG not strong->pick-any: %s'%bad)
    if not look:
        w=['%d homes, %s, go from strong to pick-any.'%(len(hom),', '.join(X(x[0]) for x in hom))] if hom else ['No home changes its selection.']
        if g['d']: w.append('%d of them are deleting destructors (%s), which VC7.1 always makes pick-any.'%(len(g['d']),J(g['d'])))
        if g['t']: w.append('%d are members of class templates (%s): the language rule makes them pick-any.'%(len(g['t']),J(g['t'])))
        if g['h']: w.append('%d stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (%s).'%(len(g['h']),J(g['h'])))
        if unw: w.append('The %d unwind rows of such a home change with it: %s.'%(len(unw),J(x[0] for x in unw)))
        A['SELG']=' '.join(w+([] if w and w[0].startswith('No home changes') else ['No other home changes.']))
m=re.search(r'KIT_TESTS \S+ (\d+) rows, 0 not PASS',kt)
if m: A['TESTS']='%s rows have a test and pass it with the text of the kit (kit_tests.log).'%m[1]
if re.search(r'used and different 0',ap) and re.search(r'COPIES DIFFERENT, NEW 0',ap) and re.search(r'unused copies that differ: 0',ap): A['COPIES']='usedcopies.py: 0 used copies and 0 unused copies differ from their home.'
out=rd(L+'/s56_%s/OUTSIDE_COPIES.txt'%K); sd=rd(L+'/s56_%s/STRONGDEF.txt'%K)
if s5 and not re.search(r'^(CLASH|OUTSIDE)',sd,re.M): A['OUTSIDE']='0 clashes, 0 copies that differ.'
m=re.search(r'HDREQ \S+ changed (\d+) new (\d+) rows (\d+) differ in the kit (\d+) outside 0',ap)
import glob as _g   # 27 Dec: the rows of HDREQ's own run on the built kit, without the kit's rows (before: the run before the build)
r0=set(x for f in _g.glob(os.environ['S']+'/research/eq/%s/r[0-9]*.txt'%K) for x in re.findall(r'\b[0-9a-f]{8}\b',rd(f)))-set(rd(os.environ['S']+'/codex_review/kits/%s/rows.txt'%K).split())
if m and r0: A['INCL']='%d landed rows outside the kit include %s. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).'%(len(r0),'the changed header' if m[1]=='1' else 'one of the %s changed headers'%m[1])
m=re.search(r'LOCAL_MODELS \S+ (\d+) row sources, 0 new models',ap)
if m: A['LOCALS']='local_models.py: %s sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).'%m[1]
mv=collections.Counter(l.split('\t')[2] for l in rd(kd+'/EXPECTED_MOVES.tsv').splitlines()[1:] if l.count('\t')>1)
A['MOVES']='EXPECTED_MOVES.tsv has %d addresses that got a name: %s.'%(sum(mv.values()),', '.join('%d end as %s'%(v,k) for k,v in mv.most_common())) if mv else 'EXPECTED_MOVES.tsv is empty.'
if re.search(r'NONAME lines 0',ap): A['NONAMEX']='none.'
if len(rd(kd+'/LEFT.tsv').splitlines())<=1: A['LEFTX']='No line: the build proved all %d rows that have a HEAD object.'%n
if re.search(r'gained 0',(re.search(r'7b: .*',rd(L+'/pm/chain_%s.out'%K)) or [''])[0]): A['STEP7B']='No unresolved name and no double definition is gained.'
v=rd(L+'/pm/vtown_%s.out'%K); m=re.search(r'step6 \S+: (\d+) objects with class tables, exit 0',s5)
if m and v and not re.search(r'\bBAD\b',v): A['TABLES']='%s objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).'%m[1]+(' Each table that leaves a row has its line in VT_GONE.tsv.' if os.path.exists(os.environ['KITS']+'/'+sys.argv[1]+'/VT_GONE.tsv') else '')
al=set(open(L+'/v12/%s.lst'%K).read().split()); jn=[a for a in own if a not in al and not a.startswith('01')]
A['THINJOIN']=('%d of the rows (%s) are not edited: they include a file that is.'%(len(jn),J(jn))) if jn else ''
for a in sys.argv[2:]:
    k,x=a.split('=',1); A[k]=open(x[1:]).read().strip() if x.startswith('@') else x
for k,x in A.items(): t=t.replace('@@%s@@'%k,x)
open(p,'w').write(t); print(K,'rows',n,'open:',sorted(set(re.findall('@@[A-Z0-9]{3,}@@',t))-{'@@PAU2@@'})); [print('LOOK',x) for x in look]
