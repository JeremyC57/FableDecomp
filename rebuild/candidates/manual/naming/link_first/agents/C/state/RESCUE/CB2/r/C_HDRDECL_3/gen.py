import os,re
G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/include/engine/'; R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_HDRDECL_3/'
def ed(h,*prs):
    t=open(G+h).read()
    for a,b in prs:
        assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,b)
    open(R+'inc/engine/'+h,'w').write(t)
def opt(m,txt): return f'#ifdef {m}\n{txt}#endif\n'
a=' unsigned char ActiveRegionQuestPositions[12],ActiveRegionTeleportPositions[12],ActiveRegionHousePositions[12];\n#endif\n'
ed('CTCInventoryMap.h',(a,a+opt('FABLE_RETAIL_CTCINVENTORYMAP_FINDMARKERPOSITIONSFORACTIVEREGION',''' // Opt-in (row 0x005FE830, which defines it; with _FINDTELEPORTSFORACTIVEREGION): Ego_r.pdb + FableWin.pdb
 // ?FindMarkerPositionsForActiveRegion@CTCInventoryMap@@AAEXXZ and ?FindQuestsForActiveRegion@CTCInventoryMap@@AAEXXZ (private).
 // Declarations only: no layout change.
 void FindMarkerPositionsForActiveRegion();                           // 0x005FE830
 void FindQuestsForActiveRegion();                                    // 0x005FD0F0
''')))
# plain static asserts keep the line number they have at HEAD (it is part of a name in the objects)
for h in os.listdir(R+'inc/engine'):
    o=open(G+h).read().split('\n'); p=R+'inc/engine/'+h; t=open(p).read().split('\n')
    oi=[i for i,l in enumerate(o,1) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]; ti=[i for i,l in enumerate(t) if re.match(r'\s*FABLE_STATIC_ASSERT\(',l)]
    assert len(oi)==len(ti),h
    for i,j in zip(oi,ti):
        assert o[i-1]==t[j]
        if i!=j+1: t[j]=t[j].replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%i,1); print('pinned',h,i)
    open(p,'w').write('\n'.join(t))
