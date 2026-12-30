# bd1.py [VARIANT] [FLAGS...]: C_BASEDTOR_1, the four script rows with the shared scripted-thing resource class; own function and the class's copies against Fable.exe
import os,sys,re,subprocess; a4=sys.argv[1:]; L=os.environ['L']; src=open(L+'/tools/prhome.py').read().split("R9,RB=ref(")[0]; sys.argv=['x','C_PREDBASE_1']; exec(src); os.chdir(os.environ['W'])
AD.update({'??0CBaseObject@@IAE@XZ':0x99a380,'??1CBaseObject@@MAE@XZ':0x99a430,'??_7CScriptGameResourceObjectScriptedThingBase@@6B@':0x127094c,'??_7CScriptGameResourceObjectBase@@6B@':0x126008c,'??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ':0x7e74d0})
V=a4[0] if a4 else ''; FL=a4[1:]
def text(a,V=''):
    t=open('rebuild/src/compiled/'+ent[a]['Source'],encoding='latin-1',newline='').read().replace('\r','')
    i=t.index('#include "engine/CBaseObject.h"\n'); j=t.index('// Generated resource header flattens CBaseObject.'); k=t.index('};\n',t.index('struct ScriptResource:'))+3
    h='#define FABLE_RETAIL_BASE_OBJECT\n'+('#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR\n' if 'o' in V else '')+'#include "engine/CCountedPointer.h"\n#include "engine/CScriptGameResourceObjectScriptedThingBase.h"   // ctor expanded in Main (calls 0x0099A380), dtor 0x007E74D0 called\n'
    t=t[:i]+h+t[k:]
    x=re.search(r'class CCPPointerInfo\{[^\n]*\n',t); t=t.replace(x[0],'') if x else t
    t=re.sub(r'\bScriptResource\b','CScriptGameResourceObjectScriptedThingBase',t); return t
if __name__=='__main__':
  for a in('00d408b0','00e11bb0','00e4a060','00ec46b0'):
    q=f'{L}/nv/{a}.b.cpp'; o=q[:-3]+'obj'; open(q,'w',encoding='latin-1').write(text(a,V)); f=(ent[a].get('CompilerFlags') or '').split()
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',q,o]+f+FL,capture_output=True,text=True)
    if not os.path.exists(o): print(a,'COMPILE',(r.stdout+r.stderr)[-900:]); continue
    h=f'{L}/nv/{a}.bh.obj'
    if not os.path.exists(h): subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],h]+f,capture_output=True)
    b,n=g(h),g(o); m=max((x for x in b if not x.startswith('??_7')),key=lambda x:len(b[x][0])); R=lambda v:[x for _,x,_ in v[1]]
    print(a,f,'own','bytes EQUAL' if n[m][0]==b[m][0] else 'DIFF %d v %d'%(len(b[m][0]),len(n[m][0])),sorted(set(R(n[m]))^set(R(b[m]))) if len(R(n[m]))==len(R(b[m])) else (len(R(b[m])),len(R(n[m]))),'| ??_G',exe(n['??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z'],0x7e7520)[:60] if '??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z' in n else '-','| ??1',exe(n['??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ'],0x7e74d0)[:60] if '??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ' in n else '-','new',[x[:44] for x in n if x not in b])
