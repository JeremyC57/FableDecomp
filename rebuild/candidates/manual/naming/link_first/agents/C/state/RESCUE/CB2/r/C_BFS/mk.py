import os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_BFS/'
def sub(f,a,b):
    t=open(R+f).read(); assert t.count(a)==1,(f,a,t.count(a)); open(R+f,'w').write(t.replace(a,b))
b='inc/engine/CAIStateGroupBase.h'
sub(b,'#ifndef FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR','#ifdef FABLE_RETAIL_CAISTATEGROUPBASE_INLINE_CTOR\n    CAIStateGroupBase() { }                                              // 0x008FD255, expanded in 0x00919A40\n    virtual ~CAIStateGroupBase();                                        // slot 0  0x008FD29B; ~CAIStateGroupBase 0x008FD288, a declaration only\n#elif !defined(FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR)')
w='inc/engine/CAIStateGroup_WorkBase.h'
sub(w,'template<class Base> class CAIStateGroup_WorkBase:public Base {\n','#ifdef FABLE_RETAIL_CAISTATEGROUP_WORKBASE_NOVTABLE\ntemplate<class Base> class __declspec(novtable) CAIStateGroup_WorkBase:public Base {\npublic:\n virtual ~CAIStateGroup_WorkBase();\n#ifdef TRY_FI\n __forceinline CAIStateGroup_WorkBase() { }\n#endif\n#else\ntemplate<class Base> class CAIStateGroup_WorkBase:public Base {\n#endif\n')
s='inc/engine/CAIStateGroup_BuyFromSeller.h'
t=open(R+s).read(); t=t.replace(' virtual void Update();\nprivate:',''' virtual void Update();
#ifdef FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS
    virtual void Cleanup();                                              // slot 9  0x00919A00
    virtual bool IsRunnable();                                           // slot 11 0x0091A390
#endif
private:''',1); assert 'IsRunnable' in t; open(R+s,'w').write(t)
body='''// trial
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_INLINE_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_WORKBASE_NOVTABLE
%s#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_ALLOC_DECLS
#include "engine/CAIStateGroup_BuyFromSeller.h"
#pragma optimize("", on)
CAIStateGroup_BuyFromSeller::CAIStateGroup_BuyFromSeller()
    : FrameLastBought(0)
{
}
'''
for n,x in (('a',''),('b','#define TRY_FI\n')):
    os.makedirs(R+'v_'+n,exist_ok=True); open(R+'v_'+n+'/00919a40.cpp','w').write(body%x)
