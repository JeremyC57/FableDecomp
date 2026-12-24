# strtype.py: the string rows of C3 G02 written with typed objects (shared fable_string.h) in place of the plan's pointer casts
import os,re,subprocess
L=os.environ['L']; W=L+'/headtree'
rows=(open(L+'/k/C_STRINGS/set1.txt').read()+' '+open(L+'/k/C_STRINGS/set2.txt').read()).split()
fs={re.search(r'_([0-9a-f]{8})\.cpp$',f)[1]:f for f in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if f.endswith('.cpp') and re.search(r'_([0-9a-f]{8})\.cpp$',f)}
C='#define FABLE_RETAIL_CCHARSTRING\n'; Wd='#define FABLE_RETAIL_CWIDESTRING\n'; I='#include "fable_string.h"\n'
done={}
def head(a): return subprocess.run(['git','-C',W,'show','HEAD:'+fs[a]],capture_output=True).stdout.decode('utf-8').replace('\r\n','\n')
def put(a,t,k):
    if not t.endswith('\n'): t+='\n'
    open(W+'/'+fs[a],'w',newline='').write(t); done[a]=k
def inc(t,block,before):
    m=re.search(r'^#pragma optimize',t,re.M); i=t.index(before) if not m or m.start()>t.index(before) else m.start()
    return t[:i]+block+t[i:]
for a in rows:
    t=head(a)
    if a.startswith('0122'):
        w='_0099b510' in t; ty='CWideString' if w else 'CCharString'
        m=re.fullmatch(r'struct AutoTinyThunkTarget\n(// Leaf: .*\n)\{\n    void Invoke(?:_0099b510)?\(\);\n\};\nextern AutoTinyThunkTarget (g_\w+);\nvoid __fastcall (\w+)\(\)\n\{\n    \2\.Invoke(?:_0099b510)?\(\);\n\}\n?',t)
        if not m: print('SHAPE',a); print(t); continue
        put(a,m[1]+(Wd if w else C)+I+'extern %s %s;\nvoid __fastcall %s()\n{\n    %s.~%s();\n}\n'%(ty,m[2],m[3],m[2],ty),'thunk'); continue
    if re.search(r'^struct T \{ void Dtor_0099eae0\(\); ',t,re.M):
        t=inc(t,C+I,'struct T {').replace('struct T { void Dtor_0099eae0(); ','struct T { CCharString m_string; ').replace('    this->Dtor_0099eae0();','    m_string.~CCharString();')
        put(a,t,'T'); continue
    m=re.search(r'^struct Part \{ void (Release(?:_0099b510)?)\(\); \};\n',t,re.M)
    if m:
        w='0099b510' in m[1]; ty='CWideString' if w else 'CCharString'; r=m[1]
        t=t.replace(m[0],''); t=inc(t,(Wd if w else C)+I,'#pragma pack(push,1)')
        t=re.sub(r'\bPart (first|second);',ty+r' \1;',t)
        def pad(q):
            n=int(q[1],16)-3; return '    char pad[0x%x];\n'%n if n else ''
        t=re.sub(r'    char pad\[(0x[0-9a-f]+)\];\n',pad,t); t=t.replace('.%s();'%r,'.~%s();'%ty)
        put(a,t,'Pair'); continue
    if 'FableDestVal_'+a in t:
        off=int(re.search(r'\(char\*\)self \+ (0x[0-9a-f]+)\)',t)[1],16); base='FableBaseDtor_%s(self);'%a in t
        t=re.sub(r'^struct FableDestMember_%s;\n'%a,'',t,flags=re.M)
        t=re.sub(r'^extern "C" void FABLE_FASTCALL Fable(Member|Base)Dtor_%s\(.*\);.*\n'%a,'',t,flags=re.M)
        mb='m_%x'%off
        if a=='00cd27b4':
            t=t.replace('((CScriptGameResourceObjectScriptedThingBase*)((FableDestMember_00cd27b4*)((char*)self + 0x4)))->','self->%s.'%mb); mt='CScriptGameResourceObjectScriptedThingBase'
        else:
            t=t.replace('FableMemberDtor_%s((FableDestMember_%s*)((char*)self + 0x%x));'%(a,a,off),'self->%s.~CCharString();'%mb); mt='CCharString'
        n=off-(4 if base else 0); st='struct FableDestHost_%s {\n'%a
        if base: st+='    CCharString m_0;   // +0x0\n'
        if n: st+='    char pad%s[0x%x];\n'%('_4' if base else '',n)
        st+='    %s %s;   // +0x%x\n};\n'%(mt,mb,off)
        t=t.replace('FableBaseDtor_%s(self);'%a,'self->m_0.~CCharString();')
        t=t.replace('struct FableDestHost_%s;\n'%a,st,1).replace('#include "rebuild_abi.h"\n','#include "rebuild_abi.h"\n'+C+I,1)
        put(a,t,'DestVal'); continue
open(L+'/k/C_STRINGS/typed.txt','w').write(' '.join(done))
import collections
print(collections.Counter(done.values())); print('left',' '.join(a for a in rows if a not in done))
