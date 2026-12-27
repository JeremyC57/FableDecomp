import os
V=os.environ['L']+'/r/C_FILLINSERT_1/v/'
D=lambda x:''.join('#define FABLE_RETAIL_%s\n'%y for y in x.split())
A='STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_COPY_BACKWARD_NOINLINE STLP_FILL_NOINLINE STLP_UNINITIALIZED_FILL_N_DECL_ONLY STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 STLP_UNINIT_FILL_N_FORCEINLINE'
t=open(V+'00a91640_h.cpp',encoding='latin-1').read(); i=t.index('\n#')+1
old='{if(n<size())erase(begin()+n,end());else _M_fill_insert(end(),n-size(),x);}'; assert t.count(old)==1
B={'e1':'{if(n<size())this->_M_finish=__copy(end(),this->_M_finish,begin()+n,random_access_iterator_tag(),(int*)0);else _M_fill_insert(end(),n-size(),x);}',
'e2':'{size_type s=size();if(n<s)this->_M_finish=__copy(end(),this->_M_finish,begin()+n,random_access_iterator_tag(),(int*)0);else _M_fill_insert(end(),n-s,x);}'}
for k,b in B.items(): open(V+'00a91640_%s.cpp'%k,'w',encoding='latin-1').write((t[:i]+D(A)+t[i:]).replace(old,b))
for k,b in (('f0',old),('f1',B['e1'])): open(V+'00a91640_%s.cpp'%k,'w',encoding='latin-1').write((t[:i]+D(A+' STLP_COPY_NOINLINE')+t[i:]).replace(old,b))
j=t.index('template<> inline __declspec(noinline) void std::vector<C3DVector>::resize('); k=t.index('namespace std {\ntemplate<> CIVCountedPointer')+len('namespace std {\n')
dec='template<> C3DVector* __fastcall __copy(C3DVector* first, C3DVector* last, C3DVector* result, const random_access_iterator_tag&, int*);\n'
for q,b in (('g0',old),('g1',B['e1'])):
    u=t[:k]+dec+t[k:]; open(V+'00a91640_%s.cpp'%q,'w',encoding='latin-1').write((u[:i]+D(A)+u[i:]).replace(old,b))
G={'g2':'{\n    if (n < size()) { iterator first = begin() + n; this->_M_finish = __copy(end(), this->_M_finish, first, random_access_iterator_tag(), (int*)0); }   // erase(begin() + n, end())\n    else _M_fill_insert(end(), n - size(), x);\n}',
'g3':'{\n    if (n < size()) { iterator first = begin() + n, last = end(); this->_M_finish = __copy(last, this->_M_finish, first, random_access_iterator_tag(), (int*)0); }\n    else _M_fill_insert(end(), n - size(), x);\n}'}
for q,b in G.items():
    u=t[:k]+dec+t[k:]; open(V+'00a91640_%s.cpp'%q,'w',encoding='latin-1').write((u[:i]+D(A)+u[i:]).replace(old,b))
er='template<> FABLE_FORCEINLINE C3DVector* std::vector<C3DVector>::erase(C3DVector* first, C3DVector* last)\n{\n    this->_M_finish = __copy(last, this->_M_finish, first, random_access_iterator_tag(), (int*)0);\n    return first;\n}\n'
u=t[:k]+dec+t[k:]; j=u.index('template<> inline __declspec(noinline) void std::vector<C3DVector>::resize('); u=u[:j]+er+u[j:]
open(V+'00a91640_g4.cpp','w',encoding='latin-1').write(u[:i]+D(A)+u[i:])
