"""diffs.py: atomic differences between a used name X and the name N that stands"""
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/research/C4/tools')
from data import *
from decor import parse,piece,typ,nameparts
def pieces(cls):
    """pieces of a class path without its closing @"""
    r=[];i=0
    while cls[i]!='@': j=piece(cls,i); r.append(cls[i:j]); i=j
    return r
def isT(p): return p.startswith('?$')
def atoms(X,N):
    x,n=parse(X),parse(N); A=set()
    if not x or not n: return {'unparsed'}
    if x['free'] and n['free']:
        if isT(x['fn'])!=isT(n['fn']): A.add('plain fn -> template fn')
        elif isT(x['fn']): A.add('template fn args') if x['fn']!=n['fn'] else 0
        elif x['fn']!=n['fn']: A.add('free fn renamed')
        if x['cls']!=n['cls']: A.add('namespace of fn')
        if x['rest'][1:]!=n['rest'][1:]: A.add('params')
        if x['cc']!=n['cc']: A.add('callconv')
        return A
    if x['free']!=n['free']: return {'free -> member' if x['free'] else 'member -> free'}
    if x['fn']!=n['fn']: A.add('method name' if not n['fn'].startswith('?') or n['fn'][:2]=='?$' else 'method -> special')
    a,b=pieces(x['cls']),pieces(n['cls'])
    if x['cls']!=n['cls']:
        if isT(b[0]) and not isT(a[0]): A.add('plain class -> template class')
        elif isT(b[0]) and isT(a[0]):
            A.add('template base name' if a[0][2:a[0].index('@')]!=b[0][2:b[0].index('@')] else 'template args')
        elif isT(a[0]): A.add('template class -> plain')
        elif a[0]!=b[0]: A.add('class renamed')
        if a[1:]!=b[1:]: A.add('namespace / outer class')
    if x['l']!=n['l']: A.add('virtual' if (x['l'] in 'EMU')!=(n['l'] in 'EMU') else 'access')
    if x['cv']!=n['cv']: A.add('const')
    if x['cc']!=n['cc']: A.add('callconv')
    if x['ret']!=n['ret']: A.add('return')
    if x['args']!=n['args']: A.add('params')
    return A
if __name__=='__main__':
    R=tsv(T+'/tmp/decide.tsv'); k=C.Counter(); ex={}
    for r in R:
        if r['dir']!='use': continue
        a=' + '.join(sorted(atoms(r['X'],r['N']))); k[a]+=1; ex.setdefault(a,(r['X'][:80],r['N'][:80]))
    for x,v in k.most_common(70): print(v,x,'\t',ex[x])
    print(len(k))
