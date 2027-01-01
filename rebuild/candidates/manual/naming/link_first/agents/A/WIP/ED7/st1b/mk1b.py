"""mk1b.py : writes st/ (the changed files of C_STRONG_1B) and ../kit_C_STRONG_1D/st (0057de57) from the clean tree and the trial texts t1/"""
import os,re,glob
W=os.environ['W'].rstrip('/')+'/'; K=os.path.dirname(os.path.abspath(__file__)); D=os.path.dirname(K)+'/kit_C_STRONG_1D'
def path(a): g=glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); assert len(g)==1,a; return g[0][len(W):]
def text(a): return open(W+path(a),encoding='latin1').read()
def put(k,p,t): q=k+'/st/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='\n').write(t)
def head(a,drop):
    """the comment head up to the first line of code, without the blocks whose first words are in drop (a block goes on over '//   ' lines)"""
    out=[]; skip=False
    for i,l in enumerate(text(a).split('\n')):
        if not l.startswith('//'): break
        if not l.startswith('//   ') or i==0:
            if re.match(r'// [A-Z][\w ]*[:(]',l) or i<2 or any(l[3:].startswith(d) for d in drop): skip=any(l[3:].startswith(d) for d in drop)
        if not skip: out.append(l)
    return '\n'.join(out)+'\n'
def body(f): t=open(K+'/t1/'+f).read(); return t
DROP=('Plan phase','Naming wave','Shape','NScript (sweep','CGameScriptInterface is','CScriptBase: the','TU:','Layout: engine/CLevelScriptBase')
NOTE={'00cfa660':('00cfac40','00cfac20','CQ_ArenaScript','cf'),'00d6ef20':('00d782e0','00d782c0','CQ_HangingTreeGoodScript','d7'),'00e81f60':('00e8b750','00e8b730','CV_FisticuffsClubScript','e8'),'00ed4aa0':('00ed7640','00ed7620','CV_SwordInTheStoneScript','ed')}
for c,(d,g,n,f) in NOTE.items():
    b=body(f+'.cpp'); b=b.replace('extern CGameScriptInterfaceBase* pDSTGame;','extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8')
    put(K,path(c),head(c,DROP)+'// Unit: as in the original the constructor has an empty body and the class declares no destructor; the compiler writes ~%s 0x%s and the\n//   scalar deleting destructor 0x%s beside the class table. Classes and members from the shared headers.\n'%(n,d.upper(),g.upper())+b)
    h=head(d,DROP)
    put(K,path(d),h+'// Option S thin row: the compiler writes this destructor in the unit of the constructor 0x%s, included below; no code of its own.\n#include "../%s"\n'%(c.upper(),path(c)[len('rebuild/'):]))
# the shop row: licence notice of the STLport bodies goes with the bodies
t=body('s77.cpp'); i=t.index('/*\n'); j=t.index('*/\n')+3; t=t[:i].replace('// Genuine STLport algorithms restored below; local adaptation uses existing declarations.\n','// The map, tree and vector bodies come from the shared STLport headers; CShopItem() is expanded in map::operator[] 0x00778280 as in Fable.exe.\n')+t[j:].lstrip('\n'); put(K,path('00775c60'),t)
# the mesh unit
u=body('u52.cpp'); a='// Translation unit: this file is the retail TU of 0x00BA2350..0x00BA5260 plus'; assert u.count(a)==1
u=u.replace(a,'// Translation unit: this file is the retail TU of 0x00BA2350..0x00BA5260 (SetupStaticBlocksNoMorph 0x00BA48F0 stands at its end) plus'); u=u.replace('src/00ba2350.cpp and src/00ba5260.cpp carry the same code; only the header comment differs.','The rows 0x00BA2350, 0x00BA48F0 and 0x00BA50A0 are thin rows that include it.')
put(K,path('00ba5260'),u)
o=text('00ba48f0').split('\n'); leaf=[l for l in o if l.startswith('// Leaf:')][0]; inc='#include "../%s"\n'%path('00ba5260')[len('rebuild/'):]
T='// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.\n'
put(K,path('00ba48f0'),o[0]+'\n'+leaf+'\n// Retail: 0x00BA48F0, 324 bytes, static fast call.\n'+T+inc)
h=head('00ba50a0',('Translation unit','Inline-budget','Shape')); h=h.replace('; the body is acctC\'s (wfB3p), matched inside the 0x00BA5260 TU and never staged\n//   as its own row; landed 2026-11-16 from that TU\'s text.','.'); put(K,path('00ba50a0'),h+T+inc)
s=open(K+'/ov/engine/CQ_HangingTreeGoodScript.h',encoding='latin1').read(); put(K,'rebuild/include/engine/CQ_HangingTreeGoodScript.h',s)
# 0057de57
o=text('0057de57').split('\n'); put(D,path('0057de57'),'''// CTCHeroStats::PrepareToKickHeroToMostRecentSafeRegion() -- nothing to do when the current region has a marker REGION_KICK_TO_POINT; else, if the hero has
//   left another region in which no fine is open and has an exit time for the current one, that exit time becomes the current frame
'''+o[1]+'''
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057DE57, 302 bytes, thiscall, no arguments.
// Unit: a size unit like its neighbour KickHeroToMostRecentSafeRegion 0x0057DF85. The body of GetPFirstLeafThing 0x005800D6 is visible in it, as in the original: Fable.exe lets
//   frames_left share the stack word of kick_marker, which the compiler does only when it can see that the template does not keep the pointer.
'''+body('k57.cpp'))
s=open(K+'/ov/engine/CTCHeroStats.h',encoding='latin1').read(); put(D,'rebuild/include/engine/CTCHeroStats.h',s)
