"""defs.py SYMBOL.. | -f FILE : landed rows whose object defines (D) the symbol, from the shared orphan cache (read only; may hold one older text of a row)"""
import sys,os,subprocess,collections
C=os.environ['S']+'/orphan_cache'
def defs(syms):
    pat=''.join('D\t%s\n'%s for s in syms); D=collections.defaultdict(set)
    r=subprocess.run(['grep','-raxsF','--null','-f','-',C],input=pat,capture_output=True,text=True,errors='replace')
    for l in r.stdout.splitlines():
        if '\0' in l: e,t=l.split('\0',1); D[t.split('\t',1)[1]].add(os.path.basename(e)[:8])
    return D
if __name__=='__main__':
    A=[l.split()[0] for l in open(sys.argv[2])] if sys.argv[1]=='-f' else sys.argv[1:]
    D=defs(A)
    for s in A: print(s,' '.join(sorted(D[s])) or '-')
