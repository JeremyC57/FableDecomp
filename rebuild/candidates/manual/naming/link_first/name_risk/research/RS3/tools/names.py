from slots import *; from hier import chain,direct; import pdbvirt; from pdbtype import Ty; import pdbdata
VT={s:pdbvirt.D[s][0] for s in pdbvirt.D}; PUB={s:pdbvirt.D[s][1] for s in pdbvirt.D}; BS={s:pdbvirt.D[s][2] for s in pdbvirt.D}
_P={}
def ty(s):
    if s not in _P: _P[s]=Ty(pdbdata.Pdb(pdbvirt.P+s+'.pdb'))
    return _P[s]
def cxx(scope): return '::'.join(reversed(scope.split('@'))) if '?' not in scope else None
def scope(c): return '@'.join(reversed(c.split('::')))
def symof(s,it):
    """decorated name of a PDB slot entry (introducer, owner, name, type, pure, made, access)"""
    intro,own,nm,t,pure,made,acc=it
    if pure: return '__purecall'
    if isinstance(t,tuple): return t[2]
    if nm in('__vecDelDtor',) or nm[0]=='~': return '??_G'+scope(own)+'@@'+{1:'E',2:'M',3:'U'}.get(acc,'U')+'AEPAXI@Z' if '<' not in own else None
    OP={'operator()':'R','operator==':'8','operator!=':'9','operator=':'4','operator[]':'A','operator->':'C','operator<':'M','operator>':'O'}
    if nm in OP:
        try: return ty(s).decorate(own,'XOPX',t,acc).replace('?XOPX@','??'+OP[nm],1)
        except (ValueError,KeyError,AttributeError): return None
    try: return ty(s).decorate(own,nm,t,acc)
    except (ValueError,KeyError): 
        c=[x for x in PUB[s].get((scope(own),nm),()) if re.search(r'@@[UEM]',x)]
        return c[0] if len(c)==1 else None
