"""v86.py : spellings of the box in 008a86c0, compiled from the stage text; own / two homes"""
import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; from lib7 import *
K=os.environ['L']+'/kit_C_STRONG_1'; f=K+'/st/rebuild/src/compiled/00/8a/CGameScriptInterface_GetAllCreaturesInAreaWithScriptName_008a86c0.cpp'; s=open(f).read(); i=s.index('    C2DCoordI centre('); j=s.index('    std::vector<CThingAICreature*> found;')
P='    long x = (long)position.X;\n    long y = (long)position.Y;\n    long r = (long)radius;\n'; Q='    C2DCoordI centre((long)position.X, (long)position.Y);\n    long r = (long)radius;\n'; F='#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR\n'; I='#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST\n'
V=[('',P+'    C2DBoxI box;\n    box.TLX = x - r;\n    box.TLY = y - r;\n    box.BRX = x + r;\n    box.BRY = y + r;\n'),
('',P+'    C2DBoxI box;\n    box.Initialise(x - r, y - r, x + r, y + r);\n'),
(F,P+'    C2DBoxI box(x - r, y - r, x + r, y + r);\n'),
('#define FABLE_RETAIL_C2DBOXI_CTORS\n',P+'    C2DBoxI box(x - r, y - r, x + r, y + r);\n'),
(F,Q+'    C2DBoxI box(centre.X - r, centre.Y - r, centre.X + r, centre.Y + r);\n'),
('',P+'    C2DBoxI box;\n    box.TLX = x;\n    box.TLY = y;\n    box.BRX = x;\n    box.BRY = y;\n    box.TLX -= r;\n    box.TLY -= r;\n    box.BRX += r;\n    box.BRY += r;\n'),
('',P+'    long right = x, bottom = y;\n    x -= r;\n    y -= r;\n    right += r;\n    bottom += r;\n    C2DBoxI box;\n    box.Initialise(x, y, right, bottom);\n'),
('',P+'    long left = x - r, top = y - r;\n    x += r;\n    y += r;\n    C2DBoxI box;\n    box.TLX = left;\n    box.TLY = top;\n    box.BRX = x;\n    box.BRY = y;\n'),
('',P+'    long left = x - r, top = y - r;\n    x += r;\n    y += r;\n    C2DBoxI box;\n    box.Initialise(left, top, x, y);\n'),
('',Q+'    C2DCoordI tl(centre.X - r, centre.Y - r);\n    centre.X += r;\n    centre.Y += r;\n    C2DBoxI box(tl, centre);\n'),
('',Q+'    C2DCoordI tl(centre), br(centre);\n    tl.X -= r;\n    tl.Y -= r;\n    br.X += r;\n    br.Y += r;\n    C2DBoxI box(tl, br);\n'),
('',Q+'    C2DBoxI box(C2DCoordI(centre.X - r, centre.Y - r), C2DCoordI(centre.X + r, centre.Y + r));\n'),
(I,Q+'    C2DBoxI box(centre, r);\n'),(I,'    C2DBoxI box(C2DCoordI((long)position.X, (long)position.Y), (long)radius);\n'),
('','    C2DBoxI box(C2DCoordI((long)position.X, (long)position.Y), (long)radius);\n')]
d=K+'/v86'; os.makedirs(d,exist_ok=True); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET='')
for n,(D,b) in enumerate(V):
    t=(s[:i]+b+s[j:]).replace('#define FABLE_RETAIL_DEF_CLASS_BASE\n',D+'#define FABLE_RETAIL_DEF_CLASS_BASE\n',1); p=d+'/v%d.cpp'%n; open(p,'w').write(t)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,p[:-4]+'.obj'],cwd=W,capture_output=True,text=True,env=env)
    if r.returncode: print(n,'COMPILE',[x[-150:] for x in r.stdout.split('\n') if 'error' in x][:2]); continue
    ob=Ob(p[:-4]+'.obj'); print(n,[(h,compare(ob,f,h)[:2]) for f in ob.fn for h in T.get(f,()) if h in('008a86c0','008ad710','008ad950')],flush=True)
