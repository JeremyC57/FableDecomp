# mvs.py VARIANT: C_DTORDECL_1, trial: the shared engine/CScriptGameResourceObjectMovieBase.h (and Base.h) in the five movie rows; own function and copies against HEAD's / Fable.exe
# variants: a = automatic object (scope destroys it), p = placement storage kept, destroyed by name; c = plain ~CCountedPointer; e = the movie pointer's destructor not expanded at the exits (P50 declaration)
import os,sys,re,subprocess; a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_DTORDECL_1']; exec(src); os.chdir(os.environ['W']); T=os.environ['KITS']+'/C_DTORDECL_1/stage/rebuild/src/compiled/'
AD.update({'??1CBaseObject@@UAE@XZ':0x99a430,'??_7CScriptGameResourceObjectMovieBase@@6B@':0x1260ef4,'??_7CScriptGameResourceObjectBase@@6B@':0x126008c,'??0CBaseObject@@IAE@XZ':0x99a380,'??1CBaseObject@@MAE@XZ':0x99a430,'??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ':0x6e7ab0,'??1CScriptGameResourceObjectMovieBase@@UAE@XZ':0x6e7b80,'??_7CScriptGameResourceObjectScriptedThingBase@@6B@':0x127094c,'??3@YAXPAX@Z':0xbfe9bc})
H=[('??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z',0x6e7bd0),('??1CScriptGameResourceObjectMovieBase@@UAE@XZ',0x6e7b80),('??0CScriptGameResourceObjectMovieBase@@QAE@XZ',0x6e7b60),('??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ',0x6e7ab0),('??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z',0x7e7520)]
V=a4[0]; rows=a4[1:] or ['00d02b80','00d37530','00dc3fc0','00e1b1f0','00e7e640']
def cut(t,a,b='};\n'):
    i=t.index(a); return t[:i],t[t.index(b,i)+len(b):]
for a in rows:
    t=open(T+ent[a]['Source'],encoding='latin-1',newline='').read().replace('\r','')
    x,y=cut(t,'class CScriptGameResourceObjectBase : public CBaseObject'); t=x+'#include "engine/CScriptGameResourceObjectBase.h"\n'+y
    x,y=cut(t,'struct CMovieImpPointer {','struct CMovieStorage'); t=x+'struct CMovieStorage'+y
    x,y=cut(t,'class CScriptGameResourceObjectMovieBase : public',"\n};\n"); t=x+('#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50\n' if 'e' in V else '')+'#include "engine/CScriptGameResourceObjectMovieBase.h"\n'+y
    if 'c' in V: t=t.replace('FABLE_FORCEINLINE ~CCountedPointer()','~CCountedPointer()')
    if 'a' in V:
        t=re.sub(r' *CMovieStorage movieStorage;\n','',t); t=re.sub(r'CScriptGameResourceObjectMovieBase& movie = \*new \(&movieStorage\) CScriptGameResourceObjectMovieBase;','CScriptGameResourceObjectMovieBase movie;',t)
        t=re.sub(r' *movie\.Destroy(Inline)?\(\);\n','',t)
        i=t.index('struct CMovieStorage'); j=t.index('#include "engine/CScriptGameResourceObjectMovieBase.h"'); t=t[:i]+t[j:]
    elif 'h' in V:
        fi='FABLE_FORCEINLINE ' if 'x' not in V else 'inline '
        pt='movie.PImp.~CCountedPointer();' ; full='movie.CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();'
        if 'k' in V: pt='reinterpret_cast<CMovieImpPointer*>(&movie.PImp)->~CMovieImpPointer();'; t=t.replace('struct CMovieStorage {','struct CMovieImpPointer {\n    void* Data;\n    void* Info;\n    ~CMovieImpPointer();                                // 0x006E7AB0\n};\nstruct CMovieStorage {',1)
        k='#include "engine/CScriptGameResourceObjectMovieBase.h"\n'
        t=t.replace(k,k+fi+'void DestroyMembers(CScriptGameResourceObjectMovieBase& movie)\n{\n    '+pt+'\n    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();\n}\n')
        t=t.replace('movie.DestroyInline();','DestroyMembers(movie);').replace('movie.Destroy();',full)
        if 'o' in V: t=t.rstrip('\n')+'\n// Fidelity: scaffolding, not retail: with a direct call to the destructor in the unit VC7.1 writes the implicit one, and the deleting one with it expanded, as their homes 0x006E7B80 and 0x006E7BD0 have them.\nvoid DestroyOne(CScriptGameResourceObjectMovieBase* movie)\n{\n    movie->CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();\n}\n'
    else: t=re.sub(r'movie\.Destroy(Inline)?\(\)','movie.~CScriptGameResourceObjectMovieBase()',t)
    if 's' in V: t=re.sub(r'    ~CScriptGameResourceObjectScriptedThingBase\(\); *// 0x007E74D0\n','    // implicit destructor; out-of-line copy 0x007E74D0\n',t)
    if 'i' in V: t=t.replace('#include "engine/CScriptGameResourceObjectMovieBase.h"','#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR\n#include "engine/CScriptGameResourceObjectMovieBase.h"')
    q=f'{L}/nv/{a}.s.cpp'; open(q,'w',encoding='latin-1').write(t); o=q[:-3]+'obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True,text=True)
    if not os.path.exists(o): print(a,'COMPILE',(r.stdout+r.stderr)[-500:]); continue
    b,n=g(f'{L}/b/C_DTORDECL_1/_work/obj/{a}.new.obj'),g(o); m=max((k for k in b if not k.startswith('??_7')),key=lambda k:len(b[k][0]))
    print(a,V,'own','EQUAL' if n[m][0]==b[m][0] else 'DIFF %d v %d'%(len(b[m][0]),len(n[m][0])),*[f'| {f[:14]}{f[-20:-12] if f[2]=="1" else ""} '+('-' if f not in n else exe(n[f],h)[:60]) for f,h in H])
    if 'v' in V:
        R=lambda v:[x[:50] for _,x,_ in v[1]]
        import difflib; print('\n'.join(difflib.unified_diff(R(b[m]),R(n[m]),lineterm='',n=2)))
