"""gen5.py: the entity rows on the shared script headers. A header that has the nested class gets a constructor opt-in (<SW>_CTOR); one that lacks it gets the class (<SW>). Alloc rows: header + Alloc;
GetParentScript, Init-like homes: header + body; deleting destructors: thin rows of the Alloc row. Rows listed in local.txt keep src_local."""
import re,glob,os,collections
P='SDIR/lanes/CB3/script1/'; E='SDIR/wt_gen/rebuild/'; HI=E+'include/engine/'
keep=set(open(P+'local.txt').read().split()) if os.path.exists(P+'local.txt') else set()
hn=lambda s:('NScript_' if s=='CQ_WaspBossScript' else '')+s
X=collections.OrderedDict()
for l in open(P+'facts.tsv'):
    t,c,s,r,_=l.rstrip('\n').split('\t'); d=X.setdefault((s,c),{'t':t,'rows':{}}); x=open(P+f'src_local/{r}.cpp').read(); lf=re.search(r'^// Leaf: *(\S+)',x,re.M)[1]; d['rows']['alloc' if lf.startswith('?Alloc@') else 'ddtor' if lf.startswith('??_G') else re.match(r'\?(\w+)@',lf)[1]]=r
X[('CPersonalScript_GlobalThingsScript','CArcheryCompetitionSignpost')]={'t':'012c3208','rows':{'alloc':'00cdeb40','ddtor':'00cded90','OnPersist':'00cdec30'}}
H={}; SW={}
exec(open('SDIR/lanes/CB3/d1/slots.py').read().split("new={}\n")[0].replace("len(sys.argv)<2","False")) if 0 else None
import struct,subprocess
EX=open(subprocess.run(['bash','-c','source SDIR/lanes/CB3/ht.sh; echo -n "$FABLE_EXE"'],capture_output=True,text=True).stdout,'rb').read(); pe=struct.unpack_from('<I',EX,60)[0]; ns,o=struct.unpack_from('<H',EX,pe+6)[0],struct.unpack_from('<H',EX,pe+20)[0]
SC=[struct.unpack_from('<IIII',EX,pe+24+o+40*i+8) for i in range(ns)]
def w(a):
    a-=0x400000
    for vs,va,rs,rp in SC:
        if va<=a<va+rs: return struct.unpack_from('<I',EX,rp+a-va)[0]
DEC={1:'virtual void Main();',2:'virtual void Init();',4:'virtual void OnPersist(CPersistContext&);',5:'virtual void OnPredicateFail();',6:'virtual void OnInterrupted();'}; BASE={2:0xcdebb0,4:0xcdebc0,5:0xcdebd0,6:0xcdebe0}
log=[]
for (s,c),d in X.items():
    if not os.path.exists(HI+hn(s)+'.h'): log.append((s,c,'no header')); d['sw']=None; continue
    if s not in H: H[s]=open(P+f'hdr0/{hn(s)}.h').read() if os.path.exists(P+f'hdr0/{hn(s)}.h') else open(HI+hn(s)+'.h').read()
    t=H[s]; T=int(d['t'],16); ov=[i for i in (1,2,4,5,6) if i==1 or w(T+4*i)!=BASE[i]]; A='0x'+d['rows']['alloc'].upper()
    m=re.search(r'^( *)class (?:'+s+'::)?'+c+r' ?: ?public CEntityScriptBase \{[^\n]*\n',t,re.M)
    if m:
        up=t[:m.start()]; st=[]
        for l in up.split('\n'):
            z=l.strip()
            if re.match(r'#\s*if',z): st.append(z)
            elif re.match(r'#\s*endif',z): st.pop()
        q=[re.search(r'FABLE_\w+',z)[0] for z in st if z.startswith(('#ifdef','#if '))]; q=[z for z in q if z not in('FABLE_ENGINE_'+hn(s).upper()+'_H','FABLE_RETAIL_NSCRIPT')]; sw=q[-1] if q else None; sc=(sw or 'FABLE_RETAIL_'+s.upper()+'_'+c.upper())+'_CTOR'; j=t.index('\n'+m[1]+'};',m.end()); body=t[m.end():j]
        ref=bool(re.search(r'&\s*ParentClass',body)); miss=[i for i in ov if not re.search(DEC[i].split('(')[0].split()[-1]+r'\(',body)]
        priv='' if not miss else '    // the class table 0x%s has these functions too\nprivate:\n'%d['t'].upper()+''.join(f'    {DEC[i]}'.ljust(73)+f'// slot {i}, 0x{w(T+4*i):08X}\n' for i in miss)
        decl=re.search(r'^ *'+c+r'\('+s+r' ?&[^;{]*\);\n',body,re.M); ini=f"""CEntityScriptBase(*parent.Game, me), ParentClass({'' if ref else '&'}parent) {{ PMasterData = (CQ_SunnyvaleMasterData*)data; }}"""
        ins=f'''#ifdef {sc}
    // Opt-in (row {A}): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0{c}@{s}@NScript@@.
public:
'''+(f'''    {c}({s}& parent, CScriptDataBase* data, const CScriptThing& me)
        : {ini}
''' if not decl else '')+('' if re.search(r'\bAlloc\(',body) else f'    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc({s}&, CScriptDataBase*, const CScriptThing&);   // {A}\n')+priv+'#endif\n'
        t=t[:m.end()]+ins+t[m.end():]; d['sw']=[z for z in(sw,sc) if z]+[z for z in re.findall(r'^#ifdef (FABLE_\w+_VIRTUALS)',body,re.M)]; log.append((s,c,sw,'ref' if ref else 'ptr','missing',miss,'declared ctor' if decl else ''))
        if decl:
            k=[z.start() for z in re.finditer(r'^#endif',t,re.M)][-2]
            e=t.index(ins)+len(ins)+len(body)
            if k<e or not sw: k=[z.start() for z in re.finditer(r'^#endif',t,re.M)][-1]
            t=t[:k].rstrip('\n')+f'''
#ifdef {sc}
inline NScript::{s}::{c}::{c}({s}& parent, CScriptDataBase* data, const CScriptThing& me) : {ini}
#endif
'''+t[k:]
    else:
        x=open(P+f"src_local/{d['rows']['alloc']}.cpp").read(); b=x[re.search(r'class '+c+r' : public CEntityScriptBase \{',x).end():]; b=b[:b.index(c+'(')]
        mem=''.join('    '+l.strip()+'\n' for l in b.split('\n') if ';' in l); mem=re.sub(r'unsigned char (initial_position|StartPos)\[12\];','C3DVector \\1;',mem)
        sw='FABLE_RETAIL_'+s.upper()+'_'+c.upper()
        blk=f'''
#ifdef {sw}
// Opt-in (rows {', '.join('0x'+r.upper() for r in d['rows'].values())}): the nested entity script {c}, class table 0x{d['t'].upper()}. Members from Ego_r.pdb at the offsets of Fable.exe; names and access from
// FableWin.pdb and Ego_r.pdb. The destructor is the compiler's own.
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {{
class {s}::{c} : public CEntityScriptBase {{
public:
    {c}({s}& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent) {{ PMasterData = (CQ_SunnyvaleMasterData*)data; }}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc({s}&, CScriptDataBase*, const CScriptThing&);   // {A}
    virtual CScriptBase* GetParentScript() const;                        // slot 3, 0x{w(T+12):08X}
private:
'''+''.join(f'    {DEC[i]}'.ljust(73)+f'// slot {i}, 0x{w(T+4*i):08X}\n' for i in ov)+f'''public:
{mem}}};
}}
#endif // {sw}
'''
        k=t.rindex('#endif // FABLE_RETAIL_NSCRIPT') if '#endif // FABLE_RETAIL_NSCRIPT' in t else None
        if k is None: k=[z.start() for z in re.finditer(r'^#endif',t,re.M)][-2 if len(re.findall(r'^#\s*(?:ifndef|ifdef) FABLE_RETAIL_NSCRIPT\s*$',t,re.M)) else -1]
        t=t[:k].rstrip('\n')+'\n'+blk+t[k:]; fw=re.search(r'\bclass '+c+r'\s*;',t)
        if not fw:
            print('NOFW',s,c)
            z=re.search(r'^class '+s+r' : public [^{;]*\{[^\n]*\n(?:public:[^\n]*\n)?',t,re.M); t=t[:z.end()]+f'#ifdef {sw}\n    class {c};                              // defined below\n#endif\n'+t[z.end():]
        d['sw']=[sw]; log.append((s,c,sw,'new'))
    H[s]=t
for s,t in H.items(): open(P+f'hdr/{hn(s)}.h','w').write(t)
CAT={os.path.basename(f)[-12:-4]:f[len(E):] for f in glob.glob(E+'src/compiled/00/*/*.cpp')}
def cm(r,stop):
    o=[]
    for l in open(P+f'src_local/{r}.cpp').read().split('\n'):
        if not l.startswith('//') or l.startswith(stop): break
        o.append(l)
    return '\n'.join(o)+'\n'
for (s,c),d in X.items():
    if not d['sw']: continue
    R=d['rows']; hx=['FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR'] if c=='CArcheryCompetitionSignpost' else ['FABLE_RETAIL_BASE_OBJECT','FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR','FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR'] if c=='CMurderTwistAssassin' else []
    inc=''.join(f'#define {z}\n' for z in hx+['FABLE_RETAIL_NSCRIPT','FABLE_RETAIL_CCHARSTRING']+d['sw'])+'''#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
'''+f'#include "engine/{hn(s)}.h"\n'
    for k,r in R.items():
        if r in keep: continue
        if k=='alloc': x=cm(r,('// Shape:',))+inc+f'''
CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::{s}::{c}::Alloc({s}& parent, CScriptDataBase* data, const CScriptThing& me)
{{
    return CCountedPointer<CEntityScriptBase>(new {c}(parent, data, me));
}}
'''
        elif k=='ddtor': x=cm(r,('// Shape:','// Class:'))+f"// TU: VC7.1 writes the function beside the class table 0x{d['t'].upper()}. The file of Alloc 0x{R['alloc'].upper()} makes the entity and stores the table; it is included with no code of its own.\n#include \"../{CAT[R['alloc']]}\"\n"
        elif k=='GetParentScript': x=cm(r,('// Class:','// Shape:'))+inc+f'''
CScriptBase* NScript::{s}::{c}::GetParentScript() const
{{
    return {'&' if any(q[1]==c and len(q)>3 and q[3]=='ref' for q in log) else ''}ParentClass;
}}
'''
        elif k=='OnPersist' and c=='CArcheryCompetitionSignpost' or k=='OnPredicateFail':
            x=cm(r,('// Class:','// Shape:'))+inc+f"\nvoid NScript::{s}::{c}::{k}({'CPersistContext&' if k=='OnPersist' else ''})\n{{\n}}\n"
        else: log.append((r,k,'by hand')); continue
        open(P+f'src/{r}.cpp','w').write(x)
for l in log: print(*l)
