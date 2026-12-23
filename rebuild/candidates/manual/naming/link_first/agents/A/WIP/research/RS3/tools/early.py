"""early.py: the three classes that block account B; writes early/{include,src}/... (complete new file texts), compiles them, compares with the landed objects and retail"""
import sys;sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
import trial as T; from slots import *; from src import *
import shutil
W=S+'wt_gen/rebuild/' if S.endswith('/') else S+'/wt_gen/rebuild/'; EA=ME+'early/'
def rel(o): return os.path.relpath(SRC[o],W+'src/compiled') if SRC[o].startswith(W) else SRC[o].split('src/compiled/')[1]
def put(o,t):
    f=EA+'src/compiled/'+rel(o); os.makedirs(os.path.dirname(f),exist_ok=True); open(f,'w').write(t); return f
def rep(t,a,b):
    assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
new={}
t=text(SRC['00a4eec0'])
a5="""    virtual void GetDeltaMovement(CMatrix3x4&, float, float) const;
    virtual C3DVector GetMovementAtTime(float) const;
    virtual C3DVector GetMovementOffsetAtTime(float) const;
    virtual CQuaternion GetRotationAtTime(float) const;
    virtual bool HasRotation() const;
"""
b5="""    virtual C3DVector GetMovementOffsetAtTime(float) const;              // slot 2 of 0x0129D548
    virtual C3DVector GetMovementAtTime(float) const;                    // slot 3
    virtual bool HasRotation() const;                                    // slot 4
    virtual CQuaternion GetRotationAtTime(float) const;                  // slot 5
    virtual void GetDeltaMovement(CMatrix3x4&, float, float) const;      // slot 6
"""
assert t.count(a5)==2; new['00a4eec0']=t.replace(a5,b5)
t=text(SRC['00a4ee10'])
t=rep(t,"class C3DAnimationStats { public:","#define FABLE_RETAIL_BASE_OBJECT\n#include \"engine/CBaseObject.h\"\nclass CMatrix3x4;\nclass CQuaternion;\nclass C3DAnimationStats : public CBaseObject { public:")
t=rep(t,"    virtual ~C3DAnimationStats();\n    long _04;\n","    virtual ~C3DAnimationStats();\n"+b5)
t=rep(t,"    CMovableResource() {}\n    virtual void RelocateData();\n","""    CMovableResource() {}
    virtual ~CMovableResource() { }                                      // slot 0 of 0x0129D534
    virtual void RelocateData(long, void*, void*, long) = 0;             // slot 1
    virtual bool CanRelocateData(long) const;                            // slot 2
    virtual unsigned long Verify() const;                                // slot 3
""")
t=rep(t,"    virtual ~C3DAnimation2();\n    virtual void RelocateData();\n","    virtual ~C3DAnimation2();\n"+b5+"    virtual void RelocateData(long, void*, void*, long);\n    virtual bool CanRelocateData(long) const;\n")
if 'engine/C3DVector.h' not in t: t=rep(t,"class C3DVector;\n","#include \"engine/C3DVector.h\"\n")
new['00a4ee10']=t
H='include/engine/CEnginePrimitiveRenderer.h'; h=open(W+H).read()
h=rep(h,"""    CEnginePrimitiveRenderer();                // 0x00B33B50 ??0CEnginePrimitiveRenderer@@QAE@XZ
    virtual unsigned long PeekSceneFilterFlags() const;
""","""#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL
    // Opt-in: the remaining CEngineComponent overrides of the +0x268 table 0x012A1348 (Ego_r.pdb / FableWin.pdb; with the _LOADNEWSCENE and
    // _RENDER opt-ins the table is retail's in all 13 slots). Declarations only: no layout change.
    virtual void FrameStart(const CEngineComponentParams& params);       // slot 1 0x00B32660
    virtual void FrameEnd(const CEngineComponentParams& params);         // slot 2 0x00B32820
    virtual CCharString GetConsoleEnableFunctionName();                  // slot 9 0x00B38C90
    virtual ~CEnginePrimitiveRenderer();                                 // 0x00B33520 (without it VC7.1 writes a second, different body)
#endif
    CEnginePrimitiveRenderer();                // 0x00B33B50 ??0CEnginePrimitiveRenderer@@QAE@XZ
    virtual unsigned long PeekSceneFilterFlags() const;
""")
open(EA+H,'w').write(h)
H2='include/engine/CEngineSubPrimitiveRenderer.h'; h=open(W+H2).read()
i=h.index('#ifdef FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR\n'); h=h[:i]+h[i:].replace(' void SetMaxSortDistance(float distance){',' virtual ~CEngineSubPrimitiveRenderer();                                // 0x00B84390 (without it VC7.1 writes a second, different body)\n void SetMaxSortDistance(float distance){',1)
open(EA+H2,'w').write(h); new['00b84470']=text(SRC['00b84470']); new['00b84290']=text(SRC['00b84290'])
t=text(SRC['00b33b50'])
new['00b33b50']=rep(t,"#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS\n","#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS\n#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL\n#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_LOADNEWSCENE\n#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_RENDER\n")
def nocomp(t,add=''):
    m=re.search(r'class CEngineComponent \{[^{}]*\};[^\n]*\n',t); assert m
    return t[:m.start()]+'#define FABLE_RETAIL_CENGINECOMPONENT\n#include "engine/CEngineComponent.h"\n'+t[m.end():]
t=nocomp(text(SRC['00b33520']))
new['00b33520']=rep(t,"    virtual ~CEnginePrimitiveRenderer();\n","""    virtual ~CEnginePrimitiveRenderer();
    // CEngineComponent overrides, table 0x012A1348
    virtual void FrameStart(const CEngineComponentParams&);                      // slot 1 0x00B32660
    virtual void FrameEnd(const CEngineComponentParams&);                        // slot 2 0x00B32820
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);        // slot 3 0x00B328C0
    virtual void Render(const CEngineComponentRenderParams&);                    // slot 4 0x00B33010
    virtual CCharString GetConsoleEnableFunctionName();                          // slot 9 0x00B38C90
    virtual unsigned long PeekSceneFilterFlags() const;                          // slot 10 0x00B38CB0
""")
t=nocomp(text(SRC['00b84390']))
new['00b84390']=rep(t,"    virtual ~CEngineSubPrimitiveRenderer();\n","    virtual ~CEngineSubPrimitiveRenderer();\n    virtual unsigned long PeekSceneFilterFlags() const;      // slot 10 of 0x012A3A28, 0x00B86500\n")
def thin(o,owner,leaf,what,keep=False):
    t=text(SRC[o]); L0=t.split('\n')
    if keep:
        head=[]; skip=False
        for l in L0:
            if not l.startswith('//'): break
            if re.match(r'// TU:',l): skip=True; continue
            if skip and l.startswith('//   '): continue
            skip=False; head.append(l)
    else: head=['// '+what,'// Leaf: '+leaf]+[l for l in L0 if l.startswith('// Retail:')][:1]+['//   Was %s (a stand-in class of two bases, FirstBase / SecondBase).'%slf[o]]
    return '\n'.join(head+['// TU: VC7.1 emits this function beside the vtables, in the units whose code stores them; 0x%s'%owner.upper(),'//   (%s) is such a unit and is included below, with no code of its own (the thin-row pattern of 0x00B2AB10).'%slf[owner],
        '#include "../src/compiled/%s"'%rel(owner),''])
TH={}
for th,g,owner,c,adj,n in (('00a55400','00a555c0','00a4eec0','C3DAnimation2','WCM@',44),('00b38cc0','00b38d10','00b33520','CEnginePrimitiveRenderer','WCGI@',616),('00b86510','00b866a0','00b84390','CEngineSubPrimitiveRenderer','W3',4)):
    lf='??_E%s@@%sAEPAXI@Z'%(c,adj); TH[th]=lf
    new[th]=thin(th,owner,lf,"%s::`vector deleting destructor' [thunk: this-=%d] -- slot 0 of the second table, jumps to 0x%s"%(c,n,g.upper()))
    new[g]=thin(g,owner,'??_G%s@@UAEPAXI@Z'%c,"%s::`scalar deleting destructor' -- slot 0 of the first table"%c,True)
if __name__=='__main__':
    R_=ME+'rows/'; shutil.rmtree(EA+'src',ignore_errors=True)
    P={o:put(o,t) for o,t in new.items()}
    # compile in place: the header copy is found because a copy of early/include/engine sits beside each source folder
    for o,f in P.items():
        d=os.path.dirname(f)+'/engine'; os.makedirs(d,exist_ok=True); shutil.copy(EA+H,d); shutil.copy(EA+H2,d)
        # "../src/compiled/.." seen from src/compiled/xx/yy: make it absolute for the trial only
        t=open(f).read(); tf=os.path.dirname(f)+'/trial_'+os.path.basename(f); open(tf,'w').write(re.sub(r'"\.\./src/compiled/([^"]+)"',lambda m:'"'+(EA if os.path.exists(EA+'src/compiled/'+m.group(1)) else W)+'src/compiled/'+m.group(1)+'"',t))
        old=T.slf[o]
        if not os.path.exists(objpath(o)): T.objpath=lambda x,P0=objpath: P0(x) if os.path.exists(P0(x)) else P0(T.fl[x][4] or '00b33b50')
        if o in TH:
            print(o,'thunk',TH[o]); T.slf[o]=TH[o]; 
            fn=T.funcs; T.PL.setdefault(o,{})
            obj=ME+'rows/%s.obj'%o
            import subprocess; subprocess.run([ME+'tools/cc.sh',tf,obj],capture_output=True)
            N=T.funcs(obj); d_,r_=N.get(L.blank(TH[o]),(b'',[])); ex=pe.read(int(o,16),len(d_)); print('    ',d_.hex(),r_,'retail',ex.hex(),'EQUAL' if d_[:len(d_)-4]==ex[:len(d_)-4] and d_ else 'DIFFER'); T.slf[o]=old; continue
        T.PL.setdefault(o,{}); print(o,old,'\n    ',T.trial(o,src=tf),flush=True); 
    for r,ds,fs in os.walk(EA+'src'):
        for f in fs:
            if f.startswith('trial_'): os.unlink(r+'/'+f)
        if r.endswith('/engine'): shutil.rmtree(r)
