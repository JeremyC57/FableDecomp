# implicit.py: after edits2.patch; the three compiler-generated destructors take the implicit form (COMPGEN in Ego_r.pdb and FableWin.pdb; owner rule 2026-12-19)
import glob,re
H='''// Emission harness (not a retail function): the class declares no destructor (both PDBs flag it as compiler-generated, and retail's stores no table
// of its own class); a qualified call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void Destroy%s(NCreatureMode::%s* mode)
{
    mode->%s::~%s();
}
'''
for a,c in (('00742fd0','CModeDragonFlyingBase'),('0073a5d0','CModeDragonBase'),('00743000','CModeDragonFlying')):
    p=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; s=open(p,encoding='utf-8',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'; s=s.replace('\r\n','\n')
    s,n=re.subn(r'\n +virtual ~%s\(\);[^\n]*'%c,'',s); assert n==1,(a,'decl',n)
    s,n=re.subn(r'\n%s::~%s\(\)\n\{\n\}\n'%(c,c),'',s); assert n==1,(a,'def',n)
    s=s.rstrip('\n')+'\n\n'+H%(c,c,c,c)
    open(p,'w',encoding='utf-8',newline='').write(s.replace('\n',nl))
    print(p)
