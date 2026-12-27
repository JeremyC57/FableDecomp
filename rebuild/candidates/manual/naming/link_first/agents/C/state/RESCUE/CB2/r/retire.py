"""retire.py KIT : before the build (main, 2026-12-25): every landed row outside the kit that reaches a home of the kit by another name than the kit's final one.
Sources: census cache (pairs of the present texts), reloc_bindings.tsv binder column, reloc_audit.tsv text. cwd = tree at HEAD, env e_g.sh, L LT exported"""
import sys,os,re,subprocess
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
L=os.environ['L']; K=sys.argv[1]; R=(K.rstrip('/') if '/' in K else L+'/r/'+K)+'/'
rows=set(open(R+'in.txt').read().split()); slf={q[0]:q[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') for q in [l.rstrip('\n').split('\t')] if len(q)>1}
fin={a:slf.get(a) for a in rows}
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import hand0
HL=[x for x in hand0.every(R) if x[3] in rows or int(x[3],16)>=0x122d000]   # names of the kit's rows and of data; callees outside the kit are not judged here
fin.update({t:n for a,o,n,t in HL}); old={o:t for a,o,n,t in HL if o!=n}
P_,miss=CP.pairs('.',os.environ.get('CENSUS_CACHE',L+'/cens/census/cache')); bad={}; n=0
for r,v in P_.items():
    if '#' in r or r in rows: continue
    for x,t in v:
        if t in fin:
            n+=1
            if fin[t] and x!=fin[t]: bad.setdefault((t,x),set()).add(r+' census')
        if x in old and t!=old[x]: bad.setdefault((old[x],x+' (bound to %s)'%t),set()).add(r+' census')
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and (q[1] in fin and fin[q[1]] and q[0]!=fin[q[1]] or q[0] in old and q[0]!=fin.get(old[q[0]])):
        o=[b for b in re.findall(r'[0-9a-f]{8}',q[2]) if b not in rows]
        if o: bad.setdefault((q[1],q[0]),set()).update(b+' binding' for b in o)
for l in open('rebuild/oracles/reloc_audit.tsv',errors='replace'):
    if l[:8] in rows: continue
    for x in re.findall(r'[?_]\S+',l):
        if x in old: bad.setdefault((old[x],x),set()).add(l[:8]+' audit')
for (t,x),r in sorted(bad.items()): print(t,'KIT',(fin[t] or '?')[:110] if t in fin else '-','\n     ROWS',x[:150],'<-',*sorted(r)[:20])
print('RETIRE',K,'homes',len(fin),'references from outside',n,'other names',len(bad),'rows without census',len(miss))
