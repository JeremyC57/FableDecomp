# the thirteen tests with a dead linker line for __purecall, and the two for operator new and operator delete
import os,re
X=os.environ['L']+'/r/C_TESTS_3/'
def rd(a): return open(X+'t0/%s.cpp'%a,encoding='latin-1').read()
def wr(a,t): open(X+'et/%s.cpp'%a,'w',encoding='latin-1').write(t)
W="// The C library has %s too, and its own definition wins over an alternate name, so the test defines %s\n"
for a in '004d483f 004d486f 007876d0 00900241 009e99c0 00f2d6e0 00de8370 00e54e90 00e72630 00e7c010 00e97070 00e9e420 00ece7f0'.split():
    t=rd(a); t,n=re.subn(r'(?m)^#pragma comment\(linker, ?"/alternatename:__purecall=_\w+"\).*\n','',t); assert n==1,a
    m=re.search(r'(?m)^extern "C" void (?:__cdecl )?(Trap|VirtualTrap|unused_dep)\(\) ?\{.*\n',t); assert m,a
    t=t.replace(m[0],m[0]+W%('_purecall','it')+'extern "C" int __cdecl _purecall() { %s(); return 0; }\n'%m[1]); wr(a,t)
t=rd('00b94540')
for l in ('??2@YAPAXI@Z=_StubNew','??3@YAXPAX@Z=_StubDelete'):
    l='#pragma comment(linker, "/alternatename:%s")\n'%l; assert t.count(l)==1; t=t.replace(l,'')
l='extern "C" void __cdecl StubDelete(void* p) { if (p) { --g_live; free(p); } }\n'; assert t.count(l)==1
t=t.replace(l,l+W%('operator new and operator delete','them')+'void* operator new(size_t n) { return StubNew(n); }\nvoid operator delete(void* p) { StubDelete(p); }\n'); wr('00b94540',t)
t=rd('0070e8b0'); l='#pragma comment(linker, "/alternatename:??3@YAXPAX@Z=_StubDelete")\n'; assert t.count(l)==1; t=t.replace(l,'')
l='extern "C" void __cdecl StubDelete(void* p) { free(p); }\n'; assert t.count(l)==1
t=t.replace(l,W%('operator delete','it')+'// The row must not call it: only the two deleting destructors in its object do, and nothing calls those.\nvoid operator delete(void*) { CHECK(false); }\n'); wr('0070e8b0',t)
