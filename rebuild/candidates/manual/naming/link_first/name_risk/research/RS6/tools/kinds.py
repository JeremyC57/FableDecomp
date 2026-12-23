"""kinds.py: parse(sym) and difference kinds between two decorated names; run alone: counts"""
import sys,os,json,re,collections
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from load import *
sys.path.insert(0,W+'/tools/decomp_pipeline/naming'); sys.dont_write_bytecode=True
import msvc_demangle as D
_C=[None]
_cls=[c for c in vars(D).values() if isinstance(c,type) and hasattr(c,'decl_rest')][0]
_od=_cls.decl_rest
def _dr(self,comps):
    if _C[0] is None: _C[0]=self.peek()
    return _od(self,comps)
_cls.decl_rest=_dr
A={}
for l,(a,k) in dict(A=('private',''),B=('private',''),C=('private','static'),D=('private','static'),E=('private','virtual'),F=('private','virtual'),
  I=('protected',''),J=('protected',''),K=('protected','static'),L=('protected','static'),M=('protected','virtual'),N=('protected','virtual'),
  Q=('public',''),R=('public',''),S=('public','static'),T=('public','static'),U=('public','virtual'),V=('public','virtual'),Y=('','free'),Z=('','free')).items(): A[l]=(a,k)
_memo={}
def parse(s):
    if s in _memo: return _memo[s]
    if s.startswith('?'):
        # the letter of the outermost declaration: nested &symbols call decl_rest too, so take the last call at depth 0 -> parse again w/o
        seen=[]
        def dr(self,comps,_o=_od):
            seen.append((self.s,self.i,self.peek())); return _o(self,comps)
        _cls.decl_rest=dr
        d=dict(D.demangle(s)); _cls.decl_rest=_od
        c=[x for x in seen if x[0]==s or len(x[0])>=len(s)-1]
        l=(max(c,key=lambda x:x[1])[2] if c else (seen[-1][2] if seen else ''))
        d['acc'],d['st']=A.get(l,('',''))
        d['data']=l in '0123456789' if l else False
    else:
        d=dict(raw=s,ok=True,kind='c',conv='fastcall' if s.startswith('@') else 'stdcall' if re.search(r'@\d+$',s) else 'cdecl',this_cv='',ret='',params=[],comps=[s.strip('@').split('@')[0].lstrip('_')],acc='',st='c',data=False)
        d['cls']='';d['name']=d['comps'][-1]
    d['ret']=re.sub(r'^(?:static|virtual) ','',d['ret'] or '')
    if len(d['comps'])>1 and d['st']!='c' and d['comps'][-1]==re.sub(r'<.*','',d['comps'][-2]) and d.get('kind')=='func' and s.startswith('??0'): d['name']='<ctor>'
    d['base']=re.split(r'<(?!ctor|dtor)',d['name'])[0] if not d['name'].startswith('operator') else d['name']
    _memo[s]=d; return d
def kinds(x,p):
    a,b=parse(x),parse(p); k=[]
    if (a['st']=='c')!=(b['st']=='c'): k.append('c_vs_cpp')
    if a['name']!=b['name'] and not (a['base']==a['comps'][-1] and re.match(r'~?C',a['name']) and a['name'].lstrip('~')==re.split('<',a['comps'][-2] if len(a['comps'])>1 else '')[0]):
        if a['base']!=b['base']: k.append('name')
        else: k.append('targs')
    if a['cls']!=b['cls']:
        if re.sub(r'<.*','',a['cls'])==re.sub(r'<.*','',b['cls']) and a['cls'] and '<' in a['cls']+b['cls']: k.append('class_targs')
        elif not a['cls'] or not b['cls']: k.append('free_vs_member')
        else: k.append('class')
    if 'c_vs_cpp' in k: return k
    if a['st']!=b['st'] and 'free_vs_member' not in k: k.append('static' if 'static' in (a['st'],b['st']) else 'virtual')
    if a['acc']!=b['acc'] and a['acc'] and b['acc']: k.append('access')
    if a['conv']!=b['conv']: k.append('conv')
    if a['this_cv']!=b['this_cv']: k.append('const')
    if a['ret']!=b['ret']: k.append('ret')
    if a['params']!=b['params']: k.append('params')
    return k or ['same_text']
if __name__=='__main__':
    db=json.load(open(ME+'/work/db.json'))
    c=collections.Counter(); ex={}
    for o in db:
        k='+'.join(kinds(o['x'],o['row'])); c[k]+=1; ex.setdefault(k,[]).append(o)
    for k,n in c.most_common(60): 
        e=ex[k][len(ex[k])//2]; print(n,k,'|',e['x'][:110],'->',e['row'][:110])
