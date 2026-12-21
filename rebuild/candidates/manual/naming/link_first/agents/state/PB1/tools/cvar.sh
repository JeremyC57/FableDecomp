#!/bin/bash
# cvar.sh DIR CALLER HOMEOBJ SYM DECLTYPE : caller variants: n_ = destroy opt-ins at the first #define/#include, d_ = R4b decl
#   `template<> DECLTYPE::~vector();` after the last top-level #include; compiles HEAD (h_), both; prints grade, NEQ diff, comdat_cmp of SYM
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$1 a=$2 H=$3 SYM=$4 T=$5; cd $D
CC=$S/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py
cp $(ls $S/wt_mc1/rebuild/src/compiled/*/*/*_$a.cpp) h_$a.cpp
python3 - h_$a.cpp "$T" <<'PY'
import sys,re
p=sys.argv[1]; T=sys.argv[2]; s=open(p).read(); L=s.split('\n')
i=next(k for k,l in enumerate(L) if l.startswith('#define') or l.startswith('#include'))
n=L[:i]+['#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE','#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL','#include "rebuild_abi.h"']+L[i:]
open(p.replace('h_','n_'),'w').write('\n'.join(n))
j=max(k for k,l in enumerate(L) if l.startswith('#include'))
d=L[:j+1]+['template<> %s::~vector();'%T]+L[j+1:]
open(p.replace('h_','d_'),'w').write('\n'.join(d))
PY
for v in h n d; do bash $S/p9_pb1/tools/try.sh ${v}_$a.cpp $a | head -1; done
cd $S/p9_pb1/try; for v in n d; do echo "-- $v NEQ $(grep -c NEQ h_$a/out) -> $(grep -c NEQ ${v}_$a/out)"; diff <(grep NEQ h_$a/out | awk '{print $NF}' | sort) <(grep NEQ ${v}_$a/out | awk '{print $NF}' | sort) | cut -c1-150; [ -f ${v}_$a/$a.obj ] && python3 $CC "$SYM" $H ${v}_$a/$a.obj 2>&1 | tail -1; done
