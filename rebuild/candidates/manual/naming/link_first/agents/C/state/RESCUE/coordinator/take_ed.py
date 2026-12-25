"""take_ed.py ROW...: A's rule of 2026-12-24 10:38/10:43 for rows and headers on ED1's / ED2's list (agents/A/WIP/ED1, ED2).
CALLS_4 / CALLS_5 (A 10:49): lists of names, not built; a row there may be taken when your name for its callee equals the one in their HAND.tsv: NAME LIST.
EDIT IN: the row stands in a rows.txt, has a file of its own there, or a patch changes its file: main asks A.  MENTIONED: only named in edit.py, cand.txt, a patch or a source (callee, comment): send main the list,
main tells A; the lines show the name A's editor binds, which must be the same as yours.  FREE: main writes the claim line."""
import os,sys,re
R='/tmp/claude-0/s/912842151751/scratchpad/wt_coord/rebuild/candidates/manual/naming/link_first/agents/A/WIP'
T=[]
for d in ('ED1','ED2'):
    for p,_,fs in os.walk(os.path.join(R,d)):
        for f in fs:
            q=os.path.join(p,f)
            if (f in ('rows.txt','cand.txt','edit.py') or f.endswith(('.patch','.cpp','.h'))) and os.path.getsize(q)<20e6: T.append((os.path.relpath(q,R),open(q,errors='replace').read()))
print('files read',len(T))
for a in sys.argv[1:]:
    k=a.lower().replace('rebuild/include/',''); E=[];M=[]
    for f,t in T:
        l=t.lower()
        if k not in l and k not in f.lower(): continue
        hard=k in os.path.basename(f).lower() or f.endswith('rows.txt') or (f.endswith('edit.py') and any(k in x.lower() for x in t.splitlines() if re.search(r'rebuild/(include|src)|\bhx\(|\bsub\(',x))) or re.search(r'^\+\+\+ .*'+re.escape(k),l,re.M)
        if hard: E.append(f)
        else: M+=[f+': '+x.strip()[:150] for x in t.splitlines() if k in x.lower()][:1]
    N=[f for f in E if re.search(r'CALLS_[45]/',f)]; E=[f for f in E if f not in N]
    print(a,'EDIT IN '+', '.join(E[:4]) if E else 'NAME LIST '+', '.join(N)+' (compare the callee name with HAND.tsv there)' if N else 'MENTIONED '+' || '.join(M[:2]) if M else 'FREE')
