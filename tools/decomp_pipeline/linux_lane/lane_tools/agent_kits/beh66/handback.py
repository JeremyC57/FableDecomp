# handback.py <batchdir> [addr=reason ...]: VERDICTS.tsv + HEADERS_TOUCHED.txt from vland.log, spec.tsv, sources and the overlay.
import sys,os,re,glob,subprocess
A=os.environ['A']; W=os.environ['W']; T=os.environ['T']
d=sys.argv[1]; reasons=dict(x.split('=',1) for x in sys.argv[2:])
log=open(d+'/vland.log').read() if os.path.exists(d+'/vland.log') else ''
grades={m.group(1):(m.group(2),m.group(3)) for m in re.finditer(r'^([0-9a-f]{8})\s+(\S+)\s+(\S+)',log,re.M)}
hc={}
for l in open(A+'/hdrcheck_latest.txt'):
    p=l.split(' ',2)
    if p[0] in('CHANGED','NEW'): hc[p[1].strip()]=l.strip()
out=['address\tclass\tverdict\treason_or_blocker\theaders_touched']; touched=set()
for l in open(d+'/spec.tsv'):
    if not l.strip(): continue
    a,c=l.split('\t')[:2]
    src=open(f'{d}/src/{a}.cpp').read() if os.path.exists(f'{d}/src/{a}.cpp') else ''
    incs=re.findall(r'#include "(engine/[^"]+)"',src)
    hs=[h for h in incs if os.path.exists(f'{A}/HEADERS/{h}')]
    # headers pulled in indirectly but carrying a macro this row defines
    for h in glob.glob(A+'/HEADERS/engine/*.h'):
        rel='engine/'+os.path.basename(h)
        if rel in hs: continue
        ms=set(re.findall(r"#ifn?def (FABLE_RETAIL_\w+)   // agent BEH11",open(h).read()))
        if any(f'#define {m}\n' in src for m in ms): hs.append(rel)
    g,b=grades.get(a,('HELD','-'))
    ok=g in('RELOCATION_MATCH','MATCH') and b=='PASS'
    v=g if ok else 'HELD'
    if reasons.get(a,'').startswith('HELD:'): v='HELD'
    r=reasons.get(a,'' if ok else f'{g} {b}')
    if ok and not r: r='strict headers + strict leaf, test PASS'+(' (no header change)' if not hs else '')
    out.append(f'{a}\t{c}\t{v}\t{r}\t{";".join(hs) or "-"}')
    if ok: touched.update(hs)
open(d+'/VERDICTS.tsv','w').write('\n'.join(out)+'\n')
open(d+'/HEADERS_TOUCHED.txt','w').write('# overlay headers ($A/HEADERS) the matched rows of this batch need, with the hdrcheck2 line (run from $W on the whole overlay)\n'+'\n'.join(f'{h}\n    {hc.get(h,"(no hdrcheck2 line)")}' for h in sorted(touched))+'\n')
print('\n'.join(out))
