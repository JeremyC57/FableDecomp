import os
R=os.environ['L']+'/r/C_SCENEGRID_1/'
H='@stlport/fable_containers.h'
U='''template<class I,class O> inline O __uninitialized_copy(I first,I last,O result,const __false_type&) {
#endif
#endif
    O cur=result;for(;first!=last;++first,++cur) _Construct(&*cur,*first);return cur;'''
W='''template<class I,class N,class T> inline I uninitialized_fill_n(I first,N n,const T& x) {
#endif
    typedef typename iterator_traits<I>::value_type Value;
    typedef typename __type_traits<Value>::is_POD_type IsPOD;
    return __uninitialized_fill_n(first,n,x,IsPOD());'''
N='''template<class I,class N,class T> inline I __uninitialized_fill_n(I first,N n,const T& x,const __false_type&) {
#endif
#endif
    I cur=first;for(;n>0;--n,++cur) _Construct(&*cur,x);return cur;'''
B='    for(D n=last-first;n>0;--n) *--result=*--last;\n    return result;'
FL='template<class I,class T> inline void FABLE_FASTCALL fill(I first,I last,const T& x) { for(;first!=last;++first) *first=x; }'
h=open(R+'inc/stlport/fable_containers.h').read(); i=h.rindex('#ifndef FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE\n'); O=E1=h[i:h.index('_M_set(',i)]; assert h.count(O)==1
FI='if(size_type(this->_M_end_of_storage._M_data-this->_M_finish)>=n) {\n            _Tp x_copy=x;\n            const size_type elems_after=this->_M_finish-position;\n            _Tp* old_finish=this->_M_finish;\n            if(elems_after>n) {'
C=[('00b95f60',U,U.replace('return cur','return result')),('00b95f60',U,U.replace('first!=last;','first+1<last;')),
('00b96150',W,W.replace('(first,n,x','(first,n+1,x')),('00b96150',N,N.replace('return cur','return first')),
('00b96280',B,'    result-=last-first; for(B o=result;first!=last;++first,++o) *o=*first;\n    return result;'),('00b96280',B,B.replace('return result','return result+1')),
('00b96760',FL,FL.replace('first!=last','first<last-1')),('00b96760',FL,FL.replace('*first=x','_Construct(&*first,x)')),
('00b97cb0',O,O.replace('(max)(oldSize,fillLength)','fillLength')),('00b97cb0',E1,E1.replace('if(!atEnd)','if(true)')),('00b97cb0',E1,E1.replace('_M_clear();','')),('00b97cb0',E1,E1+'_M_clear();'),
('00b97e90','                fill(position,position+n,x_copy);','                fill(position,position+n,x);'),
('00b97e90','                fill(position,old_finish,x_copy);','                '),
('00b97e90',FI,FI.replace('>=n','>n'))]
open(R+'ctl.txt','w').write(''.join('%s %s | %s | %s\n'%(a,H,x.replace('\n','\\n'),y.replace('\n','\\n')) for a,x,y in C))
