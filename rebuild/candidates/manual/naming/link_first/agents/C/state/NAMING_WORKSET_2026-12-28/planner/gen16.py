"""gen16.py: D1 find / _M_find in a source with its own _Rb_tree model: member template, as the landed 006f1070 00990320 00696340 0042a82b spell it (declaration, body outside the class, explicit instantiation). Proof: compile."""
from gen8 import *
SV_=pickle.load(open(BD+'survey.pkl','rb')) if os.path.exists(BD+'survey.pkl') else {}
PAR=r'\(const (key_type|_Key|K)\s*& (\w+)\)'
def d1(x,acc):
    y=re.sub(r'(?m)^([ \t]*)((?:inline )?(?:[\w:<>* ]+?[ *&]))(find|_M_find)'+PAR,lambda m:'%stemplate <class _KT> %s%s(const _KT& %s)'%(m[1],m[2],m[3],m[5]) if '::' not in m[2].split()[-1] and 'template' not in m[2] and 'return' not in m[2] else m[0],x)
    # body outside the class: template <class..> / type / _Rb_tree<..>::find(..)
    y=re.sub(r'(?m)^(template <class [^\n]*>[ \t]*\n)((?:[^\n;{}]*\n)?)([^\n;{}]*_Rb_tree<[^\n;{}]*>::)(find|_M_find)'+PAR,lambda m:'%stemplate <class _KT>\n%s%s%s(const _KT& %s)'%(m[1],m[2],m[3],m[4],m[6]),y)
    o=[]
    for k in(0,1):                                                               # explicit instantiation with the key written out, or deduced
        z=re.sub(r'(?m)^(template (?!<)[^\n]*::)(find|_M_find)\(const ([^\n]+?)\s*&\)( const)?;',lambda m:'%s%s%s(const %s&)%s;'%(m[1],m[2],'<%s >'%m[3] if k else '',m[3],m[4] or ''),y)
        for a in(0,1):
            w=z
            if a:
                if not acc:continue
                w=re.sub(r'(?m)^([ \t]*)(template <class _KT> [^\n]*_M_find\(const _KT& \w+\) const;[^\n]*)$',lambda m:'%s%s:\n%s%s\npublic:'%(m[1][:-4],acc,m[1],m[2]),z)
                if w==z:continue
            o.append(w)
    return [w for w in dict.fromkeys(o) if w!=x]
def main():
    H=how();CD={}
    for f in H:
        a=Q.fa(f)
        if not a or '/src/' not in f:continue
        t=[l for l in H[f] if 'owner decision D1' in l[2] or 'member template' in l[2]]
        R=DEC.get(a,'');hm=re.match(r'\?\?\$(find|_M_find)@',R)
        if not t and not hm:continue
        x=current(f)[0]
        if x is None:continue
        m=re.search(r'@@std@@([AIQ])[AB]E',R) if hm else None;acc={'A':'private','I':'protected'}.get(m[1]) if m else None;C=[]
        for w in d1(x,acc if hm and hm[1]=='_M_find' else 'private'):C.append(('D1: find / _M_find of the own tree model as member templates',w))
        k=re.sub(r'(?m)^template ?<> [^\n]*::(?:find|_M_find)\([^\n]*\)(?: const)?;[^\n]*\n','',x)              # a declared specialization of the member: the header's declaring switch in its place
        if k!=x:
            for sw in('FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL','FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE','FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE'):
                C.append(('D1: %s in place of the declared specialization'%sw,re.sub(r'(?m)^(#include )','#define %s\n\\1'%sw,k,count=1)))
        if C:CD[f]=C
    AC={'A':'private','B':'private','I':'protected','J':'protected','M':'protected','Q':'public','U':'public'}                       # only the access letter of the own name differs: the declaration under its section
    for f in H:
        a=Q.fa(f)
        if not a or '/src/' not in f or a not in DEC:continue
        r=SV_.get(a);o=r.get('ownname') if isinstance(r,dict) else None
        if not o or len(o)!=len(DEC[a]):continue
        z=[(p,q) for p,q in zip(o,DEC[a]) if p!=q];x=current(f)[0]
        if len(z)!=1 or z[0][0] not in AC or z[0][1] not in AC or z[0][1] in 'UM' or x is None:continue
        fn=re.match(r'\?(?:\?\$)?(\w+)@',o)
        if not fn:continue
        y=re.sub(r'(?m)^([ \t]+)((?!return\b|typedef\b|//)[^\n;{}()]*[\s*&]%s\([^\n;{}]*\)(?: const)?;[^\n]*)$'%fn[1],lambda m:'%s:\n%s%s\n%s:'%(AC[z[0][1]],m[1],m[2],AC[z[0][0]]),x,count=1)
        if y!=x:CD.setdefault(f,[]).append(('own function under its access section (%s)'%AC[z[0][1]],y))
    print(len(CD),'files',sum(map(len,CD.values())),'texts');return H,CD
if __name__=='__main__':
    putsrc();H,CD=main();L=improve(CD,H,'D1 own models',4);pickle.dump(dict(L),open(BD+'log16.pkl','wb'));tally(H)
