import subprocess,re
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/lanes/CB2/r/C_THINGTAB_1'
o=subprocess.run(['llvm-objdump','-t',R+'/e/0052ad50.obj'],capture_output=True,text=True).stdout.split('\n')
D='??1CThingPhysicalSwitch@@UAE@XZ'; DEL='??3CThing@@KIXPAX@Z'
skip={D,DEL,'??2@YAPAXI@Z','??3@YAXPAX@Z','__purecall','__fltused','??_7type_info@@6B@','__except_list'}; ext=[]
for l in o:
    if '(sec  0)' in l:
        s=l.split()[-1]
        if s.startswith('??_E') or s in skip or s in ext or s.startswith('@comp'): continue
        ext.append(s)
print(len(ext),[s for s in ext if not s.startswith('?')], DEL in ' '.join(o), D in ' '.join(o))
t='''// Behaviour test for 0x00529CA0, the deleting destructor of CThingPhysicalSwitch. It is read from slot 0 of the class table in the row's object.
// The destructor 0x0083D6D0 and CThing::operator delete 0x004C73B0 are defined here and count their calls. Checked: the destructor runs once in
// every call, the delete only when bit 0 of the flags is set and with the same pointer, and the object's address comes back.
#include <cstdio>
#include <stdlib.h>
static int g_dtor_calls = 0;
static int g_del_calls = 0;
static void* g_destroyed = 0;
static void* g_last_deleted = 0;
extern "C" void __fastcall nf_dtor(void* self) { ++g_dtor_calls; g_destroyed = self; }
#pragma comment(linker, "/alternatename:%s=@nf_dtor@4")
extern "C" void __fastcall nf_delete(void* p) { ++g_del_calls; g_last_deleted = p; }
#pragma comment(linker, "/alternatename:%s=@nf_delete@4")
extern "C" void* const nf_table[1];
#pragma comment(linker, "/alternatename:_nf_table=??_7CThingPhysicalSwitch@@6B@")
// The object also holds Alloc and the whole class table; none of their functions may run here.
extern "C" void __cdecl NF420TrapHit(const char* sym) { printf("VDD_PARITY_FAIL unexpected call %%s\\n", sym); exit(3); }
'''%(D,DEL)
k=0
for s in ext:
    if not s.startswith('?'): continue
    t+='extern "C" void __cdecl NF420Trap%d() { NF420TrapHit("%s"); }\n#pragma comment(linker, "/alternatename:%s=_NF420Trap%d")\n'%(k,s,s,k); k+=1
t+='''
typedef void* (__fastcall* DeletingDestructor)(void* self, int edx_unused, unsigned int flags);

int main() {
    static long object[0xd8 / 4];
    DeletingDestructor destroy = (DeletingDestructor)nf_table[0];
    bool ok = true;
    for (unsigned int flags = 0; flags < 4; ++flags) {
        g_dtor_calls = g_del_calls = 0;
        g_destroyed = g_last_deleted = 0;
        void* r = destroy(object, 0, flags);
        bool freed = (flags & 1) != 0;
        ok = ok && r == object && g_dtor_calls == 1 && g_destroyed == object;
        ok = ok && g_del_calls == (freed ? 1 : 0) && g_last_deleted == (freed ? (void*)object : 0);
    }
    printf(ok ? "VDD_PARITY_OK\\n" : "VDD_PARITY_FAIL\\n");
    return ok ? 0 : 1;
}
'''
open(R+'/et/00529ca0.cpp','w').write(t); print(k)
