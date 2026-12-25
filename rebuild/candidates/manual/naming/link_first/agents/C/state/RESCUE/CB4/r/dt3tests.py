"""dt4tests.py: behaviour tests for the Transfer and Copy homes of in/C_DEFTAB_4 (plain member lists) -> in/C_DEFTAB_4/tests; the model has the members of the shared header at their offsets"""
import re,os,glob,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_DEFTAB_3F/'
SZ={'float':4,'long':4,'bool':1,'unsigned long':4}
n=0
for f in sorted(glob.glob(I+'src/*.cpp')):
    a=os.path.basename(f)[:8]; t=open(f).read(); m=re.search(r'// Leaf: \?(Transfer|Copy)@(\w+)@@',t)
    if not m: continue
    k,c=m.groups(); body=t[t.index(f'void {c}::{k}'):]
    mem=re.findall(r'context\.Transfer\((\w+)\);',body) if k=='Transfer' else re.findall(r'^    (\w+) = source\.\1;',body,re.M)
    if not mem or a in('00453178','007e81b0','00452398') or 'CombatAbility' in mem: print('hand',a,c,k); continue
    h=I+f'hdr/{c}.h'; h=h if os.path.exists(h) else f'rebuild/include/engine/{c}.h'; ht=open(h).read(); M=[]
    for x in mem:
        q=re.findall(r'([A-Za-z_][\w ]*?)\s+'+x+r'\s*(?:\[0x4\])?;[ \t]*(?://\s*(?:Ego_r \w+ )?\+?(0x[0-9a-fA-F]+)?)?',ht)
        q2=re.findall(x+r'\s*(?:\[0x4\])?;[^\n]*?\+(0x[0-9a-fA-F]+)',ht)
        ty=[w[0].strip() for w in q if not w[0].strip().startswith('unsigned char')]; ty=ty[0] if ty else '?'
        ty=ty.split(' ')[-1] if ty not in SZ else ty; M.append([x,ty,int(q2[0],16) if q2 else None])
    if M[0][2] is None:
        base=0x3c if 'CParentDefClassBase' in ht else 0x28
        M[0][2]=base
    for i in range(1,len(M)):
        if M[i][2] is None: M[i][2]=(M[i-1][2]+SZ.get(M[i-1][1],4)+3)&~3 if SZ.get(M[i][1],4)==4 else M[i-1][2]+SZ.get(M[i-1][1],4)
    T=lambda ty:{'float':'float','bool':'bool','long':'long','unsigned long':'unsigned long','CDefString':'CDefString'}.get(ty,'enum')
    enums=sorted({ty for _,ty,_ in M if T(ty)=='enum'}); types=sorted({ty for _,ty,_ in M}); kind={ty:i+1 for i,ty in enumerate(types)}
    ds='class CDefString { public: long TablePos; };\n' if 'CDefString' in types else ''
    en=''.join(f'enum {e} {{ {e}_Low = 0, {e}_High = 0x7fffffff }};\n' for e in enums)
    first=M[0][2]; old=glob.glob(f'rebuild/tests/*/*/*_{a}_test.cpp')[0]
    fields=''.join(f'    {ty} {x};\n' for x,ty,_ in M)
    place=' || '.join(f'Offset(&d, &d.{x}) != 0x{o:x}' for x,_,o in M)
    if k=='Transfer':
        src=f'''// behaviour test for 0x{a.upper()}: {c}::Transfer hands {'its one member' if len(M)==1 else 'its %d members'%len(M)} to the context, each once, in the order of the class and as its own type
// The class is a model without a class table; the context records what it gets.
#include <cstdio>
{ds}{en}class CPersistContext {{ public:
    int calls;
    const void* args[8];
    int kinds[8];
    void Note(const void* value, int kind) {{ if (calls < 8) {{ args[calls] = value; kinds[calls] = kind; }} ++calls; }}
'''+''.join(f'    void Transfer({ty}& value) {{ Note(&value, {kind[ty]}); }}\n' for ty in types)+f'''}};
class {c} {{ public:
    unsigned char base[0x{first:x}];
{fields}    void Transfer(CPersistContext& context);
}};
{body[:body.index(chr(10)+'}')+2]}
static long Offset(const void* object, const void* member) {{ return (long)((const char*)member - (const char*)object); }}

int main()
{{
    {c} d;
    CPersistContext context; context.calls = 0;
    if ({place}) {{ std::printf("{a}_TEST FAIL layout\\n"); return 1; }}
    d.Transfer(context);
    static const long offsets[] = {{ {', '.join('0x%x'%o for _,_,o in M)} }};
    static const int kinds[] = {{ {', '.join(str(kind[ty]) for _,ty,_ in M)} }};
    if (context.calls != {len(M)}) {{ std::printf("{a}_TEST FAIL calls=%d\\n", context.calls); return 1; }}
    for (int i = 0; i < {len(M)}; ++i)
        if (Offset(&d, context.args[i]) != offsets[i] || context.kinds[i] != kinds[i]) {{ std::printf("{a}_TEST FAIL member %d\\n", i); return 1; }}
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
    else:
        val=lambda i,x,ty:{'float':f'a.{x} = {i+1}.5f;','bool':f'a.{x} = true;','long':f'a.{x} = {0x1234+i};','unsigned long':f'a.{x} = 0x{0xdeadbee0+i:x}ul;','CDefString':f'a.{x}.TablePos = {77+i};'}.get(ty,f'a.{x} = ({ty}){3+i};')
        zero=lambda x,ty:{'float':f'b.{x} = 0.0f;','bool':f'b.{x} = false;','CDefString':f'b.{x}.TablePos = 0;','long':f'b.{x} = 0;','unsigned long':f'b.{x} = 0;'}.get(ty,f'b.{x} = ({ty})0;')
        eq=' || '.join((f'b.{x}.TablePos != a.{x}.TablePos' if ty=='CDefString' else f'b.{x} != a.{x}') for x,ty,_ in M)
        src=f'''// behaviour test for 0x{a.upper()}: {c}::Copy assigns the base part once, then {'the one member' if len(M)==1 else 'each of the %d members'%len(M)}, and leaves the source alone
// The classes are models without a class table; the assignment of the base is a stub here.
#include <cstdio>
{ds}{en}static int g_baseCopies = 0;
class CDefClassBase {{ public:
    unsigned char bytes[0x{first:x}];
    CDefClassBase& operator=(const CDefClassBase& other) {{ ++g_baseCopies; for (int i = 0; i < 0x{first:x}; ++i) bytes[i] = other.bytes[i]; return *this; }}
}};
class {c} : public CDefClassBase {{ public:
{fields}    void Copy(const CDefClassBase* other);
}};
{body[:body.index(chr(10)+'}')+2]}

int main()
{{
    {c} a, b;
    int i;
    for (i = 0; i < 0x{first:x}; ++i) {{ a.bytes[i] = (unsigned char)(i + 1); b.bytes[i] = 0; }}
    {' '.join(val(i,x,ty) for i,(x,ty,_) in enumerate(M))}
    {' '.join(zero(x,ty) for x,ty,_ in M)}
    {c} before = a;
    g_baseCopies = 0;
    b.Copy(&a);
    int ok = g_baseCopies == 1;
    for (i = 0; i < 0x{first:x}; ++i) if (b.bytes[i] != i + 1 || a.bytes[i] != i + 1) ok = 0;
    if ({eq}) ok = 0;
    if ({eq.replace('b.','before.')}) ok = 0;
    if (!ok) {{ std::printf("{a}_TEST FAIL\\n"); return 1; }}
    std::printf("{a}_TEST PASS\\n");
    return 0;
}}
'''
    o=I+old[len('rebuild/'):]; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(src); n+=1
    print(a,c,k,[(x,ty,hex(o)) for x,ty,o in M])
print(n)
