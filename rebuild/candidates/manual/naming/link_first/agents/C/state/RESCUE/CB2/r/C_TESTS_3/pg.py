# the eleven C_PGUI_1 tests: the dead linker lines for _malloc, _strncmp and __ftol2 become definitions
import os,re
X=os.environ['L']+'/r/C_TESTS_3/'
D={'_malloc':'extern "C" void* __cdecl malloc(size_t size) { if (g_watch) Unexpected(); return std::calloc(1, size); }\n',
   '_strncmp':'extern "C" int __cdecl strncmp(const char*, const char*, size_t) { Unexpected(); return 0; }\n',
   '__ftol2':'extern "C" long __cdecl _ftol2() { Unexpected(); return 0; }\n'}
for a in '00437500 00438020 004381b0 00438570 00438770 004387f0 00438990 00438a20 00438aa0 0043a080 0043a380'.split():
    t=open(X+'t0/%s.cpp'%a).read(); own=''
    for n in D:
        l='#pragma comment(linker, "/alternatename:%s=_Unexpected")\n'%n
        if l in t: t=t.replace(l,''); own+=D[n]
    u='extern "C" void Unexpected() { std::printf("FAIL unexpected call\\n"); std::exit(2); }\n'; assert t.count(u)==1,a
    note='// The C library has these functions too, and its own definition wins over an alternate name, so the test defines them.'
    if '_malloc' in own or 'malloc' in own:
        note+=' malloc is watched from the\n// first line of main on; before that the start of the program uses it.'; own='static bool g_watch;\n'+own
        m='int main()\n{\n'; assert t.count(m)==1,a
        t=t.replace(m,m+'    static char output[1024];\n    std::setvbuf(stdout, output, _IOFBF, sizeof output);   // so that printf needs no malloc\n    g_watch = true;\n')
    t=t.replace(u,u+note+'\n'+own); open(X+'et/%s.cpp'%a,'w').write(t)
