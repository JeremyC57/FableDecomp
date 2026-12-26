exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SHADERBASE_1/cls.py').read().split('import collections')[0])
W_=W+'rebuild/include/engine/CShaderBase.h'; p='rebuild/include/engine/CShaderBase.h'; t=txt(p); n=[i for i,l in enumerate(t.split('\n'),1) if l.startswith('FABLE_STATIC_ASSERT(sizeof(CShaderBase)')]; assert len(n)==1
t=t.replace('FABLE_STATIC_ASSERT(sizeof(CShaderBase)','FABLE_STATIC_ASSERT_AT(%d, sizeof(CShaderBase)'%n[0])
i=t.index('class CShaderBase {\npublic:\n'); j=t.index('protected:\n',i)
t=t[:i]+'class CShaderBase {\n#ifdef FABLE_RETAIL_CSHADERBASE_PROTECTED\n// Opt-in (kit C_SHADERBASE_1, off by default): the constructor and the destructor are written and protected in Ego_r.pdb and FableWin.pdb\n// (??0CShaderBase@@IAE@XZ, ??1CShaderBase@@MAE@XZ, ??_GCShaderBase@@MAEPAXI@Z).\nprotected:\n    CShaderBase() { }\n    virtual ~CShaderBase() { }                                           // slot 0  ??_G 0x00987D10\n#else\n'+t[i+len('class CShaderBase {\n'):j]+'#endif\n'+t[j:]
open(R+'inc/engine/CShaderBase.h','w').write(t)
import shutil,glob
for h in glob.glob(ST+'rebuild/include/**/*.h',recursive=True):   # the headers of C_SHADERTAB_1 (trial base)
    q=h[len(ST+'rebuild/include/'):]
    if q.endswith('CShaderBase.h'): continue
    os.makedirs(os.path.dirname(R+'inc/'+q),exist_ok=True); shutil.copy(h,R+'inc/'+q)
D='#define FABLE_RETAIL_CSHADERBASE_PROTECTED\n'
for a,(k,s) in out.items():
    if k.startswith('thin') or k=='local': continue
    t=txt(fs[a]); m=re.search(r'^#(define|include|pragma|ifdef|ifndef|if)\b.*$',t,re.M)
    # directly before the first directive
    t=t[:m.start()]+D+t[m.start():]; open(R+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
open(R+'in.txt','w').write('\n'.join(sorted(out))+'\n')
print(len(os.listdir(R+'e')),len(os.listdir(R+'inc/engine')))
