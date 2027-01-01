"""mk2b.py : st/ of C_STRONG_2B from the head: the two units, the shared header, the thin rows"""
import os,glob,re,textwrap,shutil
W=os.environ['W']; B=os.environ['L']+'/kit_C_STRONG_2B'; ST=B+'/st'; shutil.rmtree(ST) if os.path.isdir(ST) else None
U=[('00979260','00978790 00978920 009789b0 00978a00 00978a80 00978b00 00978b90 00978c50 00978d00 00978da0 009792f0 00979370 00979650 00979760 00979870'.split(),'CAIStateGroup_CreatureAdvanceInCover'),
   ('0097aae0','0097abf0 0097ad10 0097ada0 0097adf0 0097ae60 0097aee0 0097af70 0097b030 0097b0e0 0097b180 0097b240 0097b2c0 0097b320 0097b4e0 0097b660'.split(),'CAIStateGroup_CreatureTakeCover')]
src=lambda a: glob.glob(W+'/rebuild/src/compiled/00/97/*_%s.cpp'%a)[0]
rd=lambda p: open(p,encoding='latin1',newline='').read()
def wr(rel,t): p=ST+'/'+rel; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
SW='''// std::sort and its helpers out of line, as Fable.exe has them (STLport 4.6 _algo.c, _heap.c; the switches of the sort family 0x009328D0).
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_FASTCALL_BODY
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
'''
# the shared header
hp='rebuild/include/engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h'; h=rd(W+'/'+hp)
h=h.replace('''// cover TUs; Ego_r/FableWin name sets and Pos/Dir type records establish this identity.
''','''// cover TUs; Ego_r/FableWin name sets and Pos/Dir type records establish this identity.
// FableWin.pdb has it once, in ai_state_group_creature_use_cover_base.hpp: constructor line 81, GetWeightFromParams 83-86, operator() 88-120. Each
// .cpp file that includes it gets its own copy: 0x00978790 (advance in cover) and 0x0097ABF0 (take cover). Needs pow and sqrt as intrinsics.
''')
d='    bool operator()(const CThing* a, const CThing* b) const;\n'; assert d in h
h=h.replace(d,'''    // Nearer to the direction Dir as seen from Pos comes first; the further away, the more the direction counts. The second weight is compared
    // without being stored first, the first one is stored as a float: with the x87 unit at 53 bits that can decide between equal things.
    bool operator()(const CThing* a, const CThing* b) const
    {
        C2DVector offsetA = C2DVector(a->GetPos()) - Pos;
        float distanceA = offsetA.GetMagnitude();
        offsetA *= 1.0f / distanceA;
        float dotA = offsetA.Dot(Dir);
        float weightA = GetWeightFromParams(dotA, distanceA);
        C2DVector offsetB = C2DVector(b->GetPos()) - Pos;
        float distanceB = offsetB.GetMagnitude();
        offsetB *= 1.0f / distanceB;
        float dotB = offsetB.Dot(Dir);
        if (GetWeightFromParams(dotB, distanceB) < weightA)
            return true;
        return false;
    }
'''); wr(hp,h)
CUT=(r'The model compiles operator\(\)',r'Here operator\(\) is only DECLARED',r'That pipelined copy needs',r'Declaration-only operator\(\)',r'The stand-in and the comparator model',r'The model \(operator\(\)')
def head(a):
    t=rd(src(a)).replace('\r\n','\n'); i=re.search(r'(?m)^(?!//|\s*$)',t).start(); P=[]
    for l in t[:i].rstrip().split('\n'):
        if l.startswith('//  ') and P: P[-1].append(l)
        else: P.append([l])
    out=[]
    for p in P:
        s=' '.join(x[2:].strip() for x in p)
        if s.startswith(('Plan phase 3','Build:','Flags:')): continue
        if s.startswith('Shape'):
            for c in CUT:
                m=re.search(r'\s*'+c,s)
                if m: s=s[:m.start()]
            # back to the original line breaks where nothing was cut
            if s!=' '.join(x[2:].strip() for x in p):
                w=textwrap.wrap(s,150,break_long_words=False,break_on_hyphens=False); p=['// '+w[0]]+['//   '+x for x in w[1:]]
        if s.startswith('Leaf: ??RCThingCompare'): p=['// Leaf: ??RCThingCompare_InDirectionOfAndNearestToHeuristicBitch@']
        q='\n'.join(p).replace('272 bytes (+ int3 padding)','258 bytes (+ int3 padding to 272)')
        q=re.sub(r'@\?A0x(d814b277|4ba69f9e)@@@std@@YI\.\.\.',r'@?A0x..@@@std@@YI...',q)
        out.append(q)
    return '\n'.join(out)+'\n'
for host,thin,cls in U:
    c=rd(src(host)).replace('\r\n','\n')
    i=c.index('The sort callee is the'); j=c.index("self (naming_status.py 481-491). "); k=j+len("self (naming_status.py 481-491). ")
    c=c[:i]+"The sort is this file's own: see the unit note.\n//   "+c[k:]
    s='#define FABLE_RETAIL_STLP_SORT_FASTCALL\n'; assert c.count(s)==1; c=c.replace(s,'')
    lo,hi=min([host]+thin),max([host]+thin); w=textwrap.wrap(' '.join('0x'+x.upper() for x in thin),130)
    note='// Unit of this file: %s and the std::sort that only it calls. The comparison object lives in an unnamed namespace, so its sort and the\n//   helpers of the sort are private to one object; they have to stand where they are called from. Thin rows that include this file:\n'%(cls+'::ProcessCoverThingList')+''.join('//   '+x+'\n' for x in w)
    q=c.index('#define FABLE_RETAIL_CCHARSTRING'); c=c[:q]+note+SW+c[q:]
    inc='#include "engine/CThingCompare_InDirectionOfAndNearestToHeuristicBitch.h"'; assert c.count(inc)==1
    c=c.replace('\n'+inc,'\n#pragma intrinsic(pow, sqrt)\n'+inc); wr('rebuild/src/compiled/00/97/'+os.path.basename(src(host)),c)
    for a in thin:
        what='operator() of the comparison object is defined in its shared header' if a in('00978790','0097abf0') else 'the function is instantiated by ProcessCoverThingList'
        wr('rebuild/src/compiled/00/97/'+os.path.basename(src(a)),head(a)+'// Option S thin row: %s, in the unit 0x%s included below; no code of its own.\n#include "../src/compiled/00/97/%s"\n'%(what,host.upper(),os.path.basename(src(host))))
