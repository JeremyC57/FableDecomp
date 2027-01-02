"""ureadme.py KIT N : README.in and values for final.py, every number from a file"""
import sys,os,re,json,collections; k,n=sys.argv[1:3]; S=os.environ['S']; D='w/UN/%s/'%k; K=S+'/codex_review/kits/%s/'%k; X=lambda a:'0x'+a.upper(); J=lambda L:', '.join(X(a) for a in L)
G=[l.rstrip('\n').split('\t') for l in open('w/UN/%s.pick.tsv'%k)]; T={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(D+'TESTS.tsv')}; rows=open(K+'rows.txt').read().split()
thin=[a for g in G for a in g[1].split()]; un=[a for a in rows if a not in thin]; out=[g[0] for g in G if g[0] not in un]; assert len(thin)+len(un)==len(rows) and all(T[a][5]=='new' for a in un) and all(T[a][5]!='new' for a in out)
emp=[a for a in rows if T[a][2]=='empty']; assert all(T[a][5]=='new' for a in emp); cop=[a for a in rows if T[a][2]=='copy' and T[a][5]=='new']; old=[a for a in thin if T[a][5]!='new']
run=open(D+'tests_run.txt').read(); R=dict(re.findall(r'^(00[0-9a-f]{6})\n   ([A-Z_]+ (?:alone|with object))',run,re.M)); assert all(R[a]=='PASS with object' for a in emp+cop) and all(R[a]=='PASS alone' for a in old)
H=collections.Counter(re.findall(r'^   ([A-Z_]+ (?:alone|with object)) *$',open(D+'tests_head.txt').read(),re.M)); assert sum(H.values())==len(emp+cop),H
C=[l.rstrip('\n').split('\t') for l in open(D+'changes.tsv')][1:]; by=collections.defaultdict(list); [by[c[0]].append(c) for c in C]; sm=open(D+'sample').read().split(); assert set(by)==set(sm) and set(emp)<=set(sm); rej=lambda L:sum(x[5].startswith('rej') for x in L); none=[a for a in sm if not rej(by[a])]; assert not none,none
E=[c for c in C if c[0] in emp]; Q=[c for c in C if c[0] not in emp]; ps=collections.Counter('%s in %s'%(c[4],c[3]) for c in C if not c[5].startswith('rej')); pas=sorted({c[0] for c in C if not c[5].startswith('rej')})
c7=open('w/UN/%s.copies7.txt'%k).read().split('\n'); a=re.search(r'(\d+) rows; .*Fable.exe: (\d+); rows that share one: (\d+)',c7[0]); b=re.search(r'files: (\d+) definitions \((\d+) strong\) of (\d+) names; .*Fable.exe: (\d+); names without an address: (\d+)',c7[1]); assert a[2]==a[3]==b[4]=='0'
dbl=re.search(r'head (\d+) , with the kit (\d+)',open('w/UN/%s.doubles.txt'%k).read()); tm=dict(l.split() for l in open('w/UN/%s.times'%k)); tt=[(int(l.split(' ',1)[0]),l.split(' ',1)[1].strip()) for l in open('w/T7/run%s.time'%n) if ' ' in l]
at=lambda s:next(t for t,l in tt if s in l); last=tt[-1][0]; ol=S+'/lanes/ED2/olu.log'; olu=open(ol).read() if 'OWNLINK '+k in open(ol).read() else open(K+'logs/ownlink_unit.log').read(); nl=len(re.search(r'objects in the new link: (.*)',olu)[1].split())
L=[l for l in open(D+'copies.txt') if l.strip()]; nh=[l for l in L if 'no home' in l]; oth=[l for l in L if 'no home' not in l and not re.search(r'-> equal',l)]; assert not oth,oth[:5]
ctl=open('w/UN/controls.txt').read().strip().split('\n'); planted=sum('refused' in l for l in ctl)
why={}
for r in old+out: why.setdefault('the unit has a copy of the called function itself, so the test cannot record the call' if 'own copy' in T[r][4] else 'the script has no form for this kind of function' if 'no form' in T[r][4] else 'the function has another body than the forms of the script',[]).append(r)
fo=open('w/UN/%s.forms.txt'%k).read(); assert 'UNEXPLAINED' not in fo; texts=int(re.search(r'that are replaced, by the text of their checks: (\d+) texts',fo)[1]); nt=open(S+'/lanes/ED2/build_%s.log'%k).read().count('SHARED_HEADER_AVAILABLE CPersistContext'); kinds=collections.Counter(T[a][3] for a in cop); once=[f for f,c in kinds.items() if c<2]; sp=dict(l.split() for l in open('w/UN/%s.split'%k)); hm=open('w/UN/%s.headmove.txt'%k).read() if os.path.exists('w/UN/%s.headmove.txt'%k) else ''
fl=sorted({g[2].split()[1] for g in G}); new=len(emp)+len(cop)
t=f'''# {k}: {len(G)} script groups become one unit each, {dbl[1]} functions are no longer defined twice

{len(thin)} rows become thin rows of {len(G)} existing units. The units do not change; for {len(un)} of them the kit changes the test. The builder proves these {len(rows)} rows on @@HEAD@@. No compiler flag, header or table changes. logs/groups.tsv has one line for each group: unit, thin rows, PDB file.

- **The fault:** {dbl[1]} functions were strong in more than one file of these groups (logs/doubles.txt). All copies are equal to Fable.exe, so nothing behaved wrongly, but a plain link stops at them. The link of step 7b with the {nl} units has no duplicate (logs/ownlink_unit.log).
- **Why one unit:** the PDB puts all functions of a group into the same original object, register_scripts.obj, and into the same script file ({len(fl)} files in this kit). Each unit holds every function of its group, equal to Fable.exe with every call target.
- **Retail's copies stay** (owner's rule of 2 January 2027; logs/retail_copies.txt):
  - {b[1]} definitions of {b[3]} names go out of the thin files. Names among them that stand at two or more addresses in Fable.exe: **{b[4]}**.
  - Rows without a function of their own in the unit: **{a[2]}** of {a[1]}. Rows that share one function: **{a[3]}**.
  - {b[5]} of the names have no address in our tables, so the first count says nothing about them.
- In the {len(thin)} new objects every function that has an address is equal to it (logs/copies.txt).

## Tests

| | Rows |
|---|---|
| Test only printed its pass line, now runs the object | {len(emp)} |
| Test ran a copy of the function, now runs the object | {len(cop)} |
| Thin row that keeps its old test, which runs a copy | {len(old)} |

- All {new} new tests pass with the builder's objects (logs/tests_run.txt).
- One instruction changed at a time (logs/changes.tsv):
  - All {len(emp)} tests that were empty: {rej(E)} of {len(E)} changes rejected.
  - A sample of {len(sm)-len(emp)} of the other {len(cop)}, two for each shape of test: {rej(Q)} of {len(Q)} rejected.{' The shapes with one more member, new since C_UNIT_1, have only one row each here ('+', '.join(once)+').' if once else ''}
  - Each row tried rejects at least one change.
- {'Changes that pass: '+'; '.join('%s, %d times'%x for x in ps.items())+' ('+J(pas)+').' if ps else 'No change passes.'} The tool changes no return in a function with a body, so the tests are not shown to notice a wrong stack clean-up. The comparison with Fable.exe does.
- With the head's own objects (logs/tests_head.txt) {H['PASS with object']} of the {new} pass, because those functions were equal already. {H['LINK_FAIL with object']} do not link, because those objects lack other functions of the unit, and {H['FAIL with object']} fail. So these tests show that the function is right, not that the kit was needed.
- Before the kit none of these {new} tests ran the object. The {len(cop)} old copy tests are {texts} different texts once addresses and class names are taken out. I read one of each against the new form: everything it checks is in the new test. This is from reading, not measured.
- The builder notes {nt} times that a test declares CPersistContext itself although engine/CPersistContext.h exists: the linker takes no other name for the template `Transfer<T>`, so the test has to define it.
- The sizes that the tests expect come from the PDB layout, not from the object.
- Thin rows that keep the old test: {J(old) or 'none'}.
- Units that stay out of the kit, with their old test: {J(out) or 'none'}.
- Each of these {len(old)+len(out)} rows has another length or other callees than the form that was tried; logs/test_forms.txt has the line for each.

## What it cost

One compile at a time, while another agent was building.

| Step | Seconds |
|---|---|
| Compile {len(rows)+len(out)} rows fresh | {tm['compile']} |
| Judge the groups, run the old tests, write the files | {tm['judge']} |
| Write and run the new tests | {tm['tests']} |
| {len(C)} changed instructions in {len(sm)} rows | {tm['changed']} |
| Builder | {at('BUILD '+k+' END')} |
| Scan for strong definitions, first time | {at('SCAN6B '+k+' END')-at('stage files in the tree')} |
| Link of step 7b, {nl} objects | {at('OWNLINK')-at('SCAN6B '+k+' END')} |
| Strict comparison | {at('strict leaf')-at('OWNLINK')} |
| Tests through the gate's program | {sp['tests']} |
| Call targets, slots and package gate | {sp['calls']} |
| Lost names, class tables | {sp['names']} |
| Pre-check | {sp['pre']} |
| All steps from the builder on | {last} |

## Checks

```
@@LINES@@
```

- home_change.py --report: @@HC@@ The output is in logs/home_report.log.
- Step 3d ran with the cured script, which writes the kit's tables with the gate's own step 3. On this kit it finds no lost name. I respelled one name in a copy of the tables: it sees the name lose its address, the old script does not. A run that ends with rc 1 is shown only by ED7's refused kit.
{('- The head moved after the build, to '+os.popen('git -C '+os.environ['W']+' log origin/FullDecomp -1 --format=%h').read().strip()+'. No source of the kit and no name of its units in the two tables changed; the one changed header it reads got a declaration behind a switch that no file here sets (logs/head_moved.txt).'+chr(10)) if hm else ''}- The generator refuses all {planted} groups with a planted fault (logs/generator_controls.txt).
- Stage hash @@HASH@@ (@@NF@@ files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.
- The {len(cop)-(len(sm)-len(emp))} replaced copy tests outside the sample were not tried against changed instructions.

## Landing

- Queue subject: `land: {len(G)} script groups are one unit each, {dbl[1]} functions are no longer defined twice`
- Body: `{len(thin)} rows of the quest scripts become thin rows of the unit of their class. {len(emp)} tests that only printed their pass line and {len(cop)} tests that ran a copy are replaced by tests that run the row's own object.`
'''
open(S+'/keep/ED6/F7/README_%s.in'%k,'w').write(t); open('w/UN/%s.groups.tsv'%k,'w').write('unit\tunit in the kit (only its test)\tthin rows\tPDB file\n'+''.join('%s\t%s\t%s\t%s\n'%(g[0],'yes' if g[0] in un else 'no',g[1],g[2]) for g in G))
json.dump(dict(HC='%d rows measured, none changes from strong to pick-any or back.'%len(rows)),open(S+'/keep/ED6/F7/vals_%s.json'%k,'w')); print('planted faults refused',planted,'; copies without an address',len(nh),'; rows',len(rows),'; empty',len(emp),'; copy',len(cop))
