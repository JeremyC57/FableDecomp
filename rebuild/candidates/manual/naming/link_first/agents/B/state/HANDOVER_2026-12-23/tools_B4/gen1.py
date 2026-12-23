#!/usr/bin/env python3
"""gen1.py OUT KIND T [-c] [-i hdr]... [-d DEF]... [-D] [-m s|o] [-p 'pre text'] : candidate source = opt-ins + shared headers + one
explicit instantiation. KIND: ucopy ufilln fill cpyb copy daux overflow fillins. -c: const source iterators. -N: no default opt-ins"""
import sys
a=sys.argv[1:]; out,kind,T=a[0],a[1],a[2]; a=a[3:]; inc=[];df=[];const=False;mode='s';pre='';nod=False;post=''
while a:
    o=a.pop(0)
    if o=='-c': const=True
    elif o=='-N': nod=True
    elif o=='-i': inc.append(a.pop(0))
    elif o=='-d': df.append(a.pop(0))
    elif o=='-m': mode=a.pop(0)
    elif o=='-p': pre=a.pop(0)
    elif o=='-P': post=a.pop(0)
D={'base':['FABLE_STLP_OUTOFLINE_UNINIT_COPY','FABLE_STLP_OUTOFLINE_UNINIT_FILL_N'],
'fill':['FABLE_RETAIL_STLP_FILL_NOINLINE'],'cpyb':['FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD','FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE'],
'daux':['FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL'],'copy':['FABLE_RETAIL_STLP_COPY','FABLE_RETAIL_STLP_COPY_NOINLINE']}
use={'ucopy':['base'],'ufilln':['base'],'fill':['fill'],'cpyb':['cpyb'],'copy':['copy'],'daux':['daux'],'overflow':['base'],'fillins':['base','fill','cpyb']}[kind]
defs=[] if nod else [x for u in use for x in D[u]]
if kind in('overflow','fillins'): defs.append('FABLE_RETAIL_STLP_VECTOR')
if kind=='fillins': defs.append('FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY')
defs+=df
C='const ' if const else ''
Tc=T; F='std::__false_type'
inst={'ucopy':f'template {T}* __fastcall std::__uninitialized_copy({C}{T}*, {C}{T}*, {T}*, const {F}&);',
'ufilln':f'template {T}* __fastcall std::__uninitialized_fill_n({T}*, unsigned int, const {T}&, const {F}&);',
'fill':f'template void __fastcall std::fill({T}*, {T}*, const {T}&);',
'cpyb':f'template {T}* __fastcall std::__copy_backward({T}*, {T}*, {T}*, const std::random_access_iterator_tag&, int*);',
'copy':f'template {T}* __fastcall std::__copy({C}{T}*, {C}{T}*, {T}*, const std::random_access_iterator_tag&, int*);',
'daux':f'template void __fastcall std::__destroy_aux({T}*, {T}*, const {F}&);',
'overflow':f'template void std::vector<{T} >::_M_insert_overflow({T}*, const {T}&, const {F}&, unsigned int, bool);',
'fillins':f'template void std::vector<{T} >::_M_fill_insert({T}*, unsigned int, const {T}&);'}[kind]
leaf={'ucopy':'??$__uninitialized_copy@','ufilln':'??$__uninitialized_fill_n@','fill':'??$fill@','cpyb':'??$__copy_backward@','copy':'??$__copy@','daux':'??$__destroy_aux@','overflow':'?_M_insert_overflow@','fillins':'?_M_fill_insert@'}[kind]
s=f'// Leaf: {leaf}\n'+''.join(f'#define {d}\n' for d in defs)
if mode=='s': s+='#pragma optimize("s", on)\n'
if mode=='sy': s+='#pragma optimize("y", off)\n#pragma optimize("s", on)\n'
if pre: s+=pre.replace('\\n','\n')+'\n'
s+='#include "stlport/fable_containers.h"\n'+''.join(f'#include "{i}"\n' for i in inc)
if post: s+=post.replace('\\n','\n')+'\n'
s+=inst+'\n'
open(out,'w').write(s)
