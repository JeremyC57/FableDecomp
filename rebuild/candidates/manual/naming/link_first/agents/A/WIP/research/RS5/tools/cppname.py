"""decorated type tree (mangle.py) -> C++ text, and the names that must be declared first"""
import mangle as M
B={'X':'void','D':'char','C':'signed char','E':'unsigned char','F':'short','G':'unsigned short','H':'int','I':'unsigned int','J':'long','K':'unsigned long','M':'float','N':'double','O':'long double','_N':'bool','_J':'__int64','_K':'unsigned __int64','_W':'wchar_t'}
def nm(parts,need=None):
    out=[]
    for p in reversed(parts):
        if isinstance(p,str): out.append(p)
        elif p[0]=='a': out.append('/*anonymous*/')
        else: out.append(p[1]+'<'+', '.join(cpp(a,need) for a in p[2])+' >')
    return '::'.join(out)
def cpp(t,need=None):
    k=t[0]
    if k=='b': return B[t[1]]
    if k=='i': return str(t[1])
    if k=='c': return cpp(t[2],need)+' const'
    if k=='p':
        s=cpp(t[2],need); cv={'A':'','B':' const','C':' volatile','D':' const volatile'}[t[1][1]]
        r={'P':'*','Q':'* const','A':'&'}[t[1][0]]
        return s+cv+r
    if k=='n':
        if need is not None: need.add((t[1],t[2]))
        return nm(t[2],need)
    raise M.Bad(k)
if __name__=='__main__':
    from shared_auto import *
    need=set()
    for a,(n,e,k) in sorted(R.items()):
        if k=='TREE':
            c=M.member(n)[2]; s=nm(c,need); print(a,who(a),s[:200])
    for x in sorted(need,key=str):
        if x[1][-1]!='std': print(x[0],nm(x[1]))
