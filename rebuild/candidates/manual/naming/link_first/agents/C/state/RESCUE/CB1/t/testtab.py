"""testtab.py FOLDER (cwd a tree on the head): table of the tests that a trial folder changes: row, what HEAD's test was, what the test checks now -> FOLDER/tests_table.md"""
import os,re,subprocess,sys
L=os.environ['L']; d=sys.argv[1]; D=L+'/v12/%s/'%d; fs=subprocess.run(['git','ls-files','rebuild/tests'],capture_output=True,text=True).stdout.split(); R=[]; n={}
sp={}; q=D+'tests_special.tsv'
if os.path.exists(q): sp=dict(l.split('\t',1) for l in open(q).read().splitlines())
for f in sorted(os.listdir(D+'test')):
    a=f[:8]; h=[x for x in fs if x.endswith('_%s_test.cpp'%a)]; assert len(h)==1,(a,h)
    t=open(h[0],errors='replace').read(); c=len(re.findall(r'\bif\s*\(|\?|assert|&&|==|!=',re.sub(r'^\s*(#|//).*$','',t,flags=re.M)))
    if a in sp and not sp[a].endswith('|'): k,s=sp[a].split('|')
    else:
        k=sp[a][0] if a in sp else 'A' if c==0 else 'B'; m=re.match(r'// Behaviour test for 0x[0-9A-Fa-f]{8}: (.*?)\.? It runs the row\'s own code\.',open(D+'test/'+f).read()); assert m,f; s=m[1]
    n[k]=n.get(k,0)+1; R.append('| 0x%s | %s | %s |'%(a.upper(),k,s))
C=n.get('C',0)
o='''## The tests

%d tests change. "HEAD" says what the test was before:

- **A**, %d rows: it had no check; it created an object at most and printed the pass text.
- **B**, %d rows: it held a copy of the function on classes of its own and checked that copy, not the row.
%s
A new test includes the row's file and calls the row's function; the functions that one calls are recorders in the test. What the old test asked of the function is asked again, now of the row itself. The pass text is the one in the catalog.

| Row | HEAD | What the test checks now |
|---|---|---|
'''%(len(R),n.get('A',0),n.get('B',0),'- **C**, %d rows: it ran the code of the row already.\n'%C if C else '')+'\n'.join(R)+'\n'
open(D+'tests_table.md','w').write(o); print(d,len(R),n,len(o))
