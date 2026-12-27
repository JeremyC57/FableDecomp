"""share.py KIT_A KIT_B : what two drafts share: rows, own headers, patched files, renamed names, and includes (transitive) of the other's headers. Nothing shared = every line shows set()."""
import re,os,glob,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'; T='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/'
def rows(k): return set(open(L+f'r/{k}/in.txt').read().split())
def hd(k): return {os.path.basename(p) for p in glob.glob(L+f'r/{k}/inc/engine/*.h')}
def pf(k):
    s=set()
    for p in glob.glob(L+f'r/{k}/patch.final')+glob.glob(L+f'r/{k}/b.patch'): s|=set(re.findall(r'(?m)^\+\+\+ b?/?(\S+)',open(p,errors='replace').read()))
    return s
def inc(t): return set(re.findall(r'#\s*include\s+"([^"]+)"',t))
def closure(k):
    seen=set(); st=[]
    for a in rows(k):
        p=L+f'r/{k}/e/{a}.cpp'
        if os.path.exists(p): st+=inc(open(p,errors='replace').read())
        else: print('no draft',k,a)
    while st:
        b=re.sub(r'^(\.\./)+','',st.pop())
        if b in seen: continue
        seen.add(b)
        for q in (L+f'r/{k}/inc/'+b, T+'include/'+b, T+b):
            if os.path.isfile(q): st+=inc(open(q,errors='replace').read()); break
    return seen
def names(k):
    n=set(); p=L+f'r/{k}/HAND0.tsv'
    for l in open(p) if os.path.exists(p) else []: n|=set(l.rstrip('\n').split('\t')[1:3])
    return n-{''}
A,B=sys.argv[1:3]; ca,cb=closure(A),closure(B)
print(A,B,'rows',rows(A)&rows(B),'headers',hd(A)&hd(B),'patched',pf(A)&pf(B),'names',names(A)&names(B)); print(' A includes of B:',{x for x in ca if os.path.basename(x) in hd(B)},'B includes of A:',{x for x in cb if os.path.basename(x) in hd(A)})
