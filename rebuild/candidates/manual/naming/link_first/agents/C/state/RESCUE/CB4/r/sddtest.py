"""sddtest.py KIT ROW CLASS "DTORSYM+OFF ..." [TABLE] (TABLE: the class table the object must hold when the last destructor is called): behaviour test of a deleting destructor that is a thin row on the unit of its constructor: links the row's own object; every other
external of the object gets one stub that must not be called. Takes the externals from qk/KIT/c/ROW.n.obj; run from wt_coord."""
import struct,sys,glob,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; K,a,C,ds=sys.argv[1:5]; TB=sys.argv[5] if len(sys.argv)>5 else None; ds=[x.rsplit('+',1) for x in ds.split()]
d=open(L+f'qk/{K}/c/{a}.n.obj','rb').read(); p,ns=struct.unpack_from('<II',d,8); st=d[p+18*ns:]; i=0; U=[]; seen=set()
while i<ns:
    e=d[p+18*i:p+18*i+18]; v,sec,t,sc,ax=struct.unpack_from('<IhHBB',e,8)
    nm=e[:8].rstrip(b'\0').decode() if e[:4]!=b'\0\0\0\0' else st[struct.unpack_from('<I',e,4)[0]:].split(b'\0')[0].decode()
    if sc==2: (U.append(nm) if sec==0 and v==0 else seen.add(nm))
    i+=1+ax
G=f'??_G{C}@@UAEPAXI@Z'; assert not TB or TB in seen,seen; assert G in seen,sorted(seen); own=[x for x,_ in ds]; assert all(x in U for x in own),(own,U)
rest=[x for x in dict.fromkeys(U) if x not in seen and x not in own and x not in('_free','_malloc','??3@YAXPAX@Z','??2@YAPAXI@Z','__purecall')]
old=glob.glob(f'rebuild/tests/*/*/*_{a}_test.cpp')[0]; PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=PS[PS.index("Address = '%s'"%a):]; pt=re.search(r"PassPattern = '([^']*)'",b)[1]
n=len(ds); names=['Destroy%d'%i for i in range(n)]
t=f'''// behaviour test for 0x{a.upper()}: the deleting destructor of {'::'.join(C.split('@')[::-1])} runs {'its destructor' if n==1 else 'the destructors of its member and of its base, in this order,'} once on the right address, frees the object only
// when bit 0 of the flags is set, and returns the object.
// The test links the object of the row. The row's unit also holds the constructor and the class table, so the other functions they refer to
// get one stub; the test counts its calls, and there must be none.
#include <cstdio>
static char g_object[0x400];
static const void* g_calls[8];
static int g_count = 0, g_freed = 0, g_other = 0;
'''+('static const void* g_table = 0;   // the class table of the object at the last destructor call\n' if TB else '')+'''static void* g_freedObject = 0;
static void Note(const void* object, int which) { if (g_count < 8) g_calls[g_count] = (const char*)object + which * 0x10000; ++g_count;'''+(' g_table = *(const void* const*)g_object;' if TB else '')+''' }
'''+''.join(f'extern "C" void __fastcall {x}(void* object) {{ Note(object, {i}); }}\n#pragma comment(linker, "/alternatename:{s}=@{x}@4")\n' for i,(x,(s,o)) in enumerate(zip(names,ds)))+'''extern "C" void __cdecl Unused() { ++g_other; }
'''+''.join(f'#pragma comment(linker, "/alternatename:{x}=_Unused")\n' for x in rest)+f'''void __cdecl operator delete(void* object) {{ ++g_freed; g_freedObject = object; }}
void* __cdecl operator new(unsigned int) {{ ++g_other; return g_object; }}
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12={G}")

'''+(f'extern "C" const void* const BaseTable[];\n#pragma comment(linker, "/alternatename:_BaseTable={TB}")\n' if TB else '')+f'''
static bool Calls(int first)
{{
'''+''.join(f'    if (g_calls[first{' + %d'%i if i else ''}] != g_object{(' + 0x%x'%int(o,16)) if int(o,16) else ''}{(' + %d * 0x10000'%i) if i else ''}) return false;\n' for i,(s,o) in enumerate(ds))+f''''''+('    if (g_table != BaseTable) return false;\n' if TB else '')+f'''    return g_count == first + {n};
}}

int main()
{{
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Calls(0) || g_freed != 0) {{ std::printf("{a}_TEST FAIL without the flag\\n"); return 1; }}
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Calls({n}) || g_freed != 0) {{ std::printf("{a}_TEST FAIL with another flag\\n"); return 1; }}
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Calls({2*n}) || g_freed != 1 || g_freedObject != g_object) {{ std::printf("{a}_TEST FAIL with the flag\\n"); return 1; }}
    if (g_other != 0) {{ std::printf("{a}_TEST FAIL other calls %d\\n", g_other); return 1; }}
    std::printf("{pt}\\n");
    return 0;
}}
'''
o=L+f'in/{K}/tests/'+old[len('rebuild/tests/'):]; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(t); print(o,len(rest))
