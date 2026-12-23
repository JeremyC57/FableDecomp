"""groups.py : GROUPS.tsv (kits by cause, each row in one kit) + coverage curve."""
import os,re,collections
ME=os.environ['S']+'/research/C6'; L=[l.split('\t') for l in open(ME+'/EDITS.tsv').read().splitlines()[1:]]
ad=lambda s:re.findall(r'(00[0-9a-f]{6})',s)[-1]
def kit(g,m):
    if g[:2]=='C:': return 'COND'
    if g[:2]=='F:': return 'FAMILY_'+('C3DANIMATION' if 'C3DAnim' in g else g[2:].upper())
    if g[:2]=='N:': return 'NAMES_PROVEN' if m=='auto_respell' else 'NAMES_HAND'
    if 'COUNTEDPOINTER' in g: return 'COUNTEDPTR_OPTIN'
    if 'STLP' in g: return 'STL_OPTIN'
    if g[:2]=='S:': return 'STL_SPECDECL'
    if 'fable_string' in g or 'CCHARSTRING' in g: return 'STRING_HEADER'
    if g=='B:CVertexBufferBase::CVertexBufferBase': return 'VERTEXBUFFERBASE_CTOR'
    return 'LOCAL_DECL'
INFO={
'COUNTEDPTR_OPTIN':('one existing opt-in line before engine/CCountedPointer.h; RELEASEDATA: the two words are cleared in the retail order; DELETEDATA_DECL_ONLY: the pointee is incomplete in the row, so its destructor was not called','low','-'),
'STL_OPTIN':('one existing *_DECL_ONLY / one-declaration opt-in: the landed instance of the vector/map member supplies the body','low: R4b, clean link and orphan check needed because the copy leaves','homes of the member must stay landed'),
'STL_SPECDECL':('`template<> ...;` row text after the last include (450 rows already have the form)','low: R4b as above','homes as above'),
'STRING_HEADER':('local CCharString / CBasicString model leaves, fable_string.h with its opt-ins comes in; operator< is then the landed body','medium: replaces a whole local class; own bytes proven equal','-'),
'VERTEXBUFFERBASE_CTOR':('constructor text of the landed row in the local class; a shared header is nicer and possible later','low','C5 COMP/PMAN touch some of these rows'),
'LOCAL_DECL':('inline body of the local model becomes a declaration, or one single header opt-in per row','low','-'),
'NAMES_PROVEN':('declaration in the row respelled: access letter, constructor class name, GetRequiredWorkspaceSize','low; 0x00485400 lies outside C range and needs its own claim','-'),
'NAMES_HAND':('inner call or datum under a stand-in name; the local class must take the real shape','medium: not compiled','C7 (same address = one spelling), C3, C4'),
'COND':('see COND.tsv: the edit adds pick-any copies without a landed row, nothing placed reaches them except one in 0x00B429E0','decided at the gate (EXTRA_RULES 2026-12-22 step 5)','coordinator'),
'FAMILY_CVERTEXBUFFERWIN32':('replace together: CBaseClassNonCopyable, CVertexCompressionParams, CVertexBufferBase, CVertexBufferWin32 by engine/CVertexBufferWin32.h (~CVertexBufferWin32() { Uninitialise(); } inline)','high: header alone changes the row or adds ??0CVertexBufferBase','C5 COMP and PMAN edit the same rows: do it on top of theirs'),
'FAMILY_CENGINESUBPRIMITIVEBASE':('replace together: CBaseClassNonCopyable, CEngineInternalPrimitiveBase, CEngineSubPrimitiveBase by the engine headers with FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS; no declared ~CEngineSubPrimitiveBase: retail ??_G 0x00B9C110 calls ~CBaseClassNonCopyable 0x0099A300 itself','high: alone it changes the ??_G of the derived class','CEngineSubPrimitiveBase.h first; no C5 block defines this class'),
'FAMILY_C3DANIMATION':('replace together: CIVCountedPointer, C3DAnimationBlendState, C3DAnimationInterpolator, C3DPositionInterpolator, C3DOrientationInterpolator (generated destructors: *_GENERATED_*_PASS23); for 00a3cb90/00a3cbe0/00a3cc30 CIVCountedPointeeBase, C3DAnimationState, C3DAnimationStateAlpha','high','C5 IPRIM edits the seven 0x00BD6B90..0x00BD9940 rows: after it'),
}
C5=collections.defaultdict(set);f=ME+'/../C5/EDITS.tsv'
if os.path.exists(f):
    for l in open(f).read().splitlines()[1:]:
        q=l.split('\t')
        for r in re.findall(r'(00[0-9a-fA-F]{6})',q[2]): C5[r.lower()].add(q[0])
order=['COUNTEDPTR_OPTIN','STL_OPTIN','STL_SPECDECL','STRING_HEADER','LOCAL_DECL','VERTEXBUFFERBASE_CTOR','NAMES_PROVEN','NAMES_HAND','FAMILY_CVERTEXBUFFERWIN32','FAMILY_CENGINESUBPRIMITIVEBASE','FAMILY_C3DANIMATION','COND']
cl=collections.Counter();df=collections.Counter();nd=collections.Counter();K=collections.defaultdict(set);first={};byrow=collections.defaultdict(list)
for q in L: byrow[ad(q[2])].append(q)
for r,Q in byrow.items():                                  # patches first: one row, one kit
    ks=[(order.index(kit(q[0],q[1])),q) for q in Q]
    pk=min(k for k,_ in ks); first[r]=order[pk]
    for k,q in ks:
        kk=order[pk] if q[1]=='auto_patch' else order[k]
        K[kk].add(r); cl[kk]+=int(q[7]); df[kk]+=int(q[7])*(q[8]=='differs'); nd[kk]+=int(q[7])*(q[8]=='not_decided')
order0=order[:]; auto=order[:7]; order=sorted(order,key=lambda k:-df[k]); tot=1260;run=0;rd_=0
TD=sum(1 for l in open(ME+'/tmp/clusters.tsv'))
with open(ME+'/GROUPS.tsv','w') as g:
    g.write('order\tgroup\tmethod\tcloses\tdiffers\tnot_decided\tcumulative_differs\tcumulative\trows_to_recompile\trisk\tclaims\tmust_come_first\tedit\trows\n')
    for i,k in enumerate(order,1):
        run+=cl[k]; rd_+=df[k]; me='auto' if k in auto else 'hand' if k!='COND' else 'hand, conditional'
        out=[r for r in K[k] if not '00980000'<=r<'00c00000']; also=[r for r in K[k] if first[r]!=k]; c5=[r+':'+'/'.join(sorted(C5[r])) for r in sorted(K[k]) if r in C5]
        cs='free of A and B at the claims of 2026-12-23; C claims the rows below'+('; OUTSIDE C RANGE, claim separately: '+' '.join(sorted(out)) if out else '')
        fst=INFO[k][2]+('; rows also in an earlier kit: '+' '.join(sorted(also)) if also else '')+('; rows C5 edits too: '+' '.join(c5) if c5 else '')
        g.write('\t'.join([str(i),k,me,str(cl[k]),str(df[k]),str(nd[k]),str(rd_),'%d (%d%% of 1,260)'%(run,round(100*run/tot)),str(len(K[k])),INFO[k][1],cs,fst,INFO[k][0],' '.join(sorted(K[k]))])+'\n')
        print(i,k,me,cl[k],'differs',df[k],nd[k],rd_,run,'%.0f%%'%(100*run/tot),len(K[k]),'out',len(out),'also',len(also),'C5',len(c5))
