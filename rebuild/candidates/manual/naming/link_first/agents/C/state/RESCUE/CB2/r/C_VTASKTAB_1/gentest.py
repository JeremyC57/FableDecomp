import subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad'; W=S+'/wt_cb2_h'; R=S+'/lanes/CB2/r/C_VTASKTAB_1'
f='rebuild/tests/00/66/CCombatActionGenericResponseToExplosion_Clone_0066a7b0_test.cpp'
t=subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True,text=True).stdout
i=t.index('extern "C" void* __fastcall nf427_copy_ctor'); j=t.index('static long g_src[64];')
new='''// The row object holds the compiler's copy constructor 0x0066A7E0 now, so Clone runs it. Recorded here are the functions it calls: the copy constructor of the base
// and the two calls that copy the pointer PExplosion (+0x114).
extern "C" void* __fastcall nf427_base_copy(void* self, int edx_unused, const void* other) { g_this = self; g_other = other; ++g_ctors; return self; }   // CCombatActionBase(const CCombatActionBase&)
#pragma comment(linker, "/alternatename:??0CCombatActionBase@@QAE@ABV0@@Z=@nf427_base_copy@12")
static const void* g_get = 0; static void* g_setThis = 0; static void* g_setItem = 0; static long g_item;
extern "C" void* __fastcall nf427_ptr_ctor(void* self) { return self; }   // CBaseIntelligentPointer()
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@nf427_ptr_ctor@4")
extern "C" void* __fastcall nf427_ptr_get(const void* self) { g_get = self; return &g_item; }   // CBaseIntelligentPointer::GetPItem() const
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@nf427_ptr_get@4")
extern "C" void __fastcall nf427_ptr_set(void* self, int edx_unused, void* item) { g_setThis = self; g_setItem = item; }   // CBaseIntelligentPointer::SetPItem(CBaseObject*)
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@nf427_ptr_set@12")
// The object also holds other functions and the whole class table; none of their callees may run here.
'''
o=subprocess.run(['llvm-objdump','-t',R+'/e/00667450.obj'],capture_output=True,text=True).stdout.split('\n')
have=set(re.findall(r'alternatename:([^=]+)=',new+t[:i]+t[j:]))|{'??2@YAPAXI@Z','??3@YAXPAX@Z','__purecall','___purecall','__fltused','??_7type_info@@6B@','__except_list'}
ext=[]
for l in o:
    if '(sec  0)' in l:
        s=l.split()[-1]
        if s.startswith('??_E') or s in have or s in ext or s.startswith('@comp'): continue
        ext.append(s)
print([s for s in ext if not s.startswith('?')])
new+='#include <stdlib.h>\nextern "C" void __cdecl NF420TrapHit(const char* sym) { printf("FAIL unexpected call %s\\n", sym); exit(3); }\n'
k=0
for s in ext:
    if not s.startswith('?') : continue
    new+='extern "C" void __cdecl NF420Trap%d() { NF420TrapHit("%s"); }\n#pragma comment(linker, "/alternatename:%s=_NF420Trap%d")\n'%(k,s,s,k); k+=1
t=t[:i]+new+'\n'+t[j:]
a='    const void* src = g_src;\n'; assert t.count(a)==1
t=t.replace(a,'    for (int i = 0; i < 64; ++i) g_src[i] = 0;\n    for (int j = 0x11c / 4; j < 0x134 / 4; ++j) g_src[j] = 0x3f800000 + j;   // PointOfHit, HitDir\n    ((char*)g_src)[0x134] = 1;                                              // FlipFacing\n    for (int k = 0; k < 0x138 / 4 + 4; ++k) g_block[k] = 0;\n'+a)
t=t.replace('static long g_src[64];','static long g_src[0x138 / 4 + 4];').replace('i < 64; ++i','i < 0x138 / 4 + 4; ++i')
a='g_other == (const void*)g_src;\n'; assert t.count(a)==1
t=t.replace(a,'g_other == (const void*)g_src;\n    ok = ok && g_get == (const void*)((char*)g_src + 0x114) && g_setThis == (void*)((char*)g_block + 0x114) && g_setItem == (void*)&g_item;\n    for (int m = 0x11c / 4; m < 0x134 / 4; ++m) ok = ok && g_block[m] == 0x3f800000 + m;\n    ok = ok && ((char*)g_block)[0x134] == 1;\n')
h=t.split('\n'); 
for n,l in enumerate(h[:4]):
    pass
t=t.replace("operator new and the copy constructor are defined here and\n// record their arguments: one allocation of 0x138 bytes, one copy construction into that block from `*this`, the block returned;","operator new and the callees of the copy constructor are defined here and\n// record their arguments: one allocation of 0x138 bytes, one copy construction into that block from `*this` with all members, the block returned;")
open(R+'/et/0066a7b0.cpp','w').write(t); print(k)
