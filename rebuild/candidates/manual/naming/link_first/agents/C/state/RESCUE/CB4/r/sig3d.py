import subprocess,re,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_SIG_3/src/'; sys.path.insert(0,L+'r/ed1')
from allocrow import alloc
def get(r):
    f=subprocess.run('git ls-files "rebuild/src/compiled/*_%s.cpp"'%r,shell=True,capture_output=True,text=True).stdout.strip()
    return subprocess.run(['git','show','HEAD:'+f],capture_output=True,text=True,errors='surrogateescape').stdout
P='CTCShotDefinition'
for r,c in {'004d5414':'QueenHornetShot','004d8d9c':'Throw','004d8dd8':'ThrowPredictive','004d8e14':'TearInGround','004d8e50':'DragonFireball','004dea57':'Projectile','004dea93':'SpreadShotProjectile','004deacf':'NymphFun','004deb0b':'ProjectilePredictive','004deb83':'FireballSpell'}.items():
    t,s=alloc(get(r),P+c,'NThingShot'); open(I+r+'.cpp','w',errors='surrogateescape').write(t); print(r,s)
C={'004d545a':('Throw','Base','007BF460'),'004d54b2':('ThrowPredictive','Throw','004D545A'),'004d5500':('TearInGround','Base','007BF460'),'004d5575':('DragonFireball','Base','007BF460'),'004dca3a':('SpreadShotProjectile','Projectile','004DC991'),'004dca91':('ProjectilePredictive','Projectile','004DC991'),'004dcae9':('FireballSpell','Projectile','004DC991'),'007bcf67':('QueenHornetShot','SpreadShotProjectile','004DCA3A')}
for r,(c,b,a) in C.items():
    t=get(r); hd=[l for l in t.split('\n') if l.startswith('#pragma') or l.startswith('//')]
    vt=re.search(r'0x0?12[0-9A-Fa-f]{5,6}',t); D,B=P+c,P+b
    hd=[re.sub(r'\bCEnginePrimitiveGroupManager\b',B,re.sub(r'%s\((?:void|CThing)\s*\*[^)]*\)'%D,D+'(CThing& thing)',l)) for l in hd if not l.startswith('// Leaf')]
    leaf='// Leaf: ??0%s@NThingShot@@QAE@AAVCThing@@@Z'%D
    k=1 if hd[0].startswith('#pragma') else 0; hd.insert(k,leaf)
    t='\n'.join(hd)+f'''
class CThing;

namespace NThingShot {{
class {B} {{ public:
    virtual void v00();
    {B}(CThing& thing);            // 0x{a}
}};

class {D} : public {B} {{ public:
    virtual void v00();
    {D}(CThing& thing);
}};

{D}::{D}(CThing& thing)
    : {B}(thing)
{{
}}
}}
'''
    open(I+r+'.cpp','w',errors='surrogateescape').write(t)
