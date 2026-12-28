import os,re
R=os.environ['L']+'/r/C_WEATHER_1/'
X={'00b41770':'0x00B419F4 `fld dword ptr [esp+2Ch]` + 0x00B419F8 `fistp dword ptr [esp+30h]`: the shared engine/GFFloatToLongNear.h.',
'00b3fc40':'0x00B3FC5F `fld ; fsub ; fistp dword ptr [ebp-8] ; fild ; fadd ; fstp ; mov ; cmp ; jne ; inc`, again at 0x00B3FC90: the shared engine/GFFloatToLongFloor.h.',
'00b41a80':'0x00B41BE5 `fld dword ptr [esp+28h]` + 0x00B41BE9 `fistp dword ptr [esp+1Ch]`: the shared engine/GFFloatToLongNear.h.',
'00b439c0':'0x00B43AFC `fld dword ptr [esp+1Ch]` + 0x00B43B00 `fistp dword ptr [esp+18h]`: the shared engine/GFFloatToLongNear.h.',
'00b52dd0':'0x00B52E22 `fld ; fsub ; fistp dword ptr [ebp-1Ch] ; fild ; fadd ; fstp ; mov ; cmp ; jne ; inc` and the like: the shared helpers\n//   GFFloatToLongFloor, GFFloatToLongCeil (0x00B532A3) and GFFloatToLongNear (0x00B53231); all addresses in the included file.'}
for a,x in X.items():
    p=R+'e/%s.cpp'%a; t=open(p,encoding='latin-1',newline='').read(); t,n=re.subn(r'(?m)^// Retail-asm:[^\n]*',lambda m:'// Retail-asm: '+x,t); assert n==1; open(p,'w',encoding='latin-1',newline='').write(t)
for p in (R+'e/00b3f5e0.cpp',R+'mke.py'):
    t=open(p,encoding='latin-1',newline='').read(); assert t.count('0x00B41BEA')==1; open(p,'w',encoding='latin-1',newline='').write(t.replace('0x00B41BEA','0x00B41BE5'))
