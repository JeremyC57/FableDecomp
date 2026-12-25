"""needtest.py KIT...: rows without a new test whose landed test calls a function it does not define (these link the row's object and fail when its name or its table changed)"""
import sys,re,glob,os
for K in sys.argv[1:]:
    L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'+K+'/'; n=0
    for a in open(L+'rows.txt').read().split():
        if glob.glob(L+f'tests/*/*/*_{a}_test.cpp'): continue
        T=glob.glob(f'rebuild/tests/*/*/*_{a}_test.cpp')[0]; t=open(T).read(); t0=re.sub(r'//.*','',t)
        decl=[m for m in re.findall(r'^(?:extern\s+(?:"C"\s+)?)?[\w:*&<> ]+?\b(?:__fastcall|__cdecl|__thiscall|FABLE_FASTCALL|FABLE_CDECL)\s+([\w:~]+)\s*\([^{};]*\)\s*;',t0,re.M)]
        und=[d for d in decl if not re.search(re.escape(d)+r'\s*\([^;{}]*\)\s*(?:const\s*)?\{',t0)]
        # member functions declared in a class, called, never defined
        for m in re.findall(r'^\s+(?:virtual\s+)?[\w:*&<> ]+?[ *&]([A-Z]\w+)\s*\([^{};]*\)\s*(?:const)?\s*;',t0,re.M):
            if not re.search(r'::'+m+r'\s*\(',t0) and re.search(r'(?:\.|->)'+m+r'\s*\(',t0): und.append('.'+m)
        inc=[x for x in re.findall(r'#include "([^"]*)"',t0) if 'src/' in x]
        if und or inc: n+=1; print(K,a,und[:4],inc,os.path.basename(T)[:70])
    print(K,n)
