import sys,re,os,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; sys.path.insert(0,L+'r'); import vt
tab={}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/research/sweep/GROUPS2.tsv'):
    q=l.rstrip('\n').split('\t')
    m=re.match(r'\?\?_7(\w+)@@6B@',q[6]) if len(q)>6 else None
    if m: tab[m.group(1)]=(q[5],q[-1])
fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(); F={os.path.basename(p)[-12:-4] for p in fs}
S={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv')}
for c in sys.argv[1:]:
    t=tab.get(c); print('==',c,t)
    al=[k for k,v in S.items() if v.startswith('?Alloc@%s@@'%c) or v.startswith('??0%s@@'%c) or v.startswith('??4%s@@'%c)]
    for k in al: print('  ',k,S[k])
    if t:
        for s in (0,18,19,20):
            a='%08x'%vt.rd(int(t[0],16)+4*s); print('   slot',s,a,S.get(a) if a in F else 'NOT LANDED')
