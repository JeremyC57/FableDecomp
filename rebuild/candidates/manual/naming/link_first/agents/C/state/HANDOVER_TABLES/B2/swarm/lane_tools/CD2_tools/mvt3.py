# mvt.py: C_DTORDECL_1, trial: the movie class of five rows with the real base class, member and an empty inline destructor; own function and copies against HEAD's / Fable.exe
import os,sys,re,subprocess; a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_DTORDECL_1']; exec(src); os.chdir(os.environ['W']); T=os.environ['KITS']+'/C_DTORDECL_1/stage/rebuild/src/compiled/'
AD.update({'??1CBaseObject@@UAE@XZ':0x99a430,'??_7CScriptGameResourceObjectMovieBase@@6B@':0x1260ef4,'??_7CScriptGameResourceObjectBase@@6B@':0x126008c,'??0CBaseObject@@IAE@XZ':0x99a380,'??1CBaseObject@@MAE@XZ':0x99a430,'??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ':0x6e7ab0,'??1CScriptGameResourceObjectMovieBase@@UAE@XZ':0x6e7b80})
H=[('??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z',0x6e7bd0),('??0CScriptGameResourceObjectMovieBase@@QAE@XZ',0x6e7b60),('??1CScriptGameResourceObjectMovieBase@@UAE@XZ',0x6e7b80),('??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ',0x6e7ab0)]
for a in('00d02b80','00d37530','00dc3fc0','00e1b1f0','00e7e640'):
    s=ent[a]['Source']; t=open(T+s,encoding='latin-1',newline='').read().replace('\r',''); i=t.index('class CScriptGameResourceObjectMovieBase : public CBaseObject'); u=t[i:]
    for x,y in(('CScriptGameResourceObjectMovieBase : public CBaseObject','CScriptGameResourceObjectMovieBase : public CScriptGameResourceObjectBase'),('    virtual ~CScriptGameResourceObjectMovieBase();      // 0x006E7B80\n',''),('    CMovieImpWords PImp; ','    CCountedPointer<CScriptGameResourceObjectMovieBase> PImp; '),('CScriptGameResourceObjectMovieBase() { PImp.Data = 0; PImp.Info = 0; }','CScriptGameResourceObjectMovieBase() { }')): assert x in u; u=u.replace(x,y,1)
    z=t[:i]+u
    if 'g' in a4[0]: z=re.sub(r'FABLE_FORCEINLINE (~CScriptGameResourceObjectBase\(\) \{ \})',r'\1',z)
    if 'c' in a4[0]: z=z.replace('FABLE_FORCEINLINE ~CCountedPointer()','~CCountedPointer()')
    if 'i' in a4[0]: z=re.sub(r'    FABLE_FORCEINLINE ~CScriptGameResourceObjectBase\(\) \{ \}[^\n]*\n','',z)
    if 'f' in a4[0]: z=re.sub(r'(?<!FORCEINLINE )~CCountedPointer\(\)(?=\s*\{)','FABLE_FORCEINLINE ~CCountedPointer()',z)
    q=f'{L}/nv/{a}.m.cpp'; open(q,'w',encoding='latin-1').write(z); o=q[:-3]+'obj'; r=subprocess.run(['nice','-n','15','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True,text=True)
    if not os.path.exists(o): print(a,'COMPILE',(r.stdout+r.stderr)[-300:]); continue
    b,n=g(f'{L}/b/C_DTORDECL_1/_work/obj/{a}.new.obj'),g(o); m=max((k for k in b if not k.startswith('??_7')),key=lambda k:len(b[k][0])); nz=lambda v:(v[0],[(z,x if not x.startswith('$') else '$',c) for z,x,c in v[1]])
    print(a,'own','EQUAL' if m in n and nz(b[m])==nz(n[m]) else 'DIFF %d v %s'%(len(b[m][0]),len(n[m][0]) if m in n else '-'),*[f'| {f[:12]} '+('-' if f not in n else exe(n[f],h)[:150]) for f,h in H],'| new',[x[:50] for x in sorted(set(n)-set(b))],'gone',[x[:50] for x in sorted(set(b)-set(n))],flush=True)
