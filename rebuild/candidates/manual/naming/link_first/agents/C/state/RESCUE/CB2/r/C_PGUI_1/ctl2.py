import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_PGUI_1/'
t=open(R+'ctl.py').read(); a=t.index('E=[('); b=t.index("only=set(")
E='''E=[('0043a080','message = ScreenMessages.erase(message);','++message;'),
('0043a080','message = ScreenMessages.erase(message);','{ void* block = message._M_node; message = ScreenMessages.erase(message); free(block); }'),
('0043a080','text = ScriptScreenText.erase(text);','++text;'),
('0043a080','text = ScriptScreenText.erase(text);','{ void* block = text._M_node; text = ScriptScreenText.erase(text); free(block); }'),
('00438aa0','CFontBank* font = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont).Data;','static CCountedPointer<CFontBank> kept; CCountedPointer<CFontBank> p = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont); CFontBank* font = p.Data; ++*(long*)p.Info;'),
('00438aa0','CFontBank* font = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont).Data;','CFontBank* font; void* block; { CCountedPointer<CFontBank> p = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont); font = p.Data; block = p.Info; } ::operator delete(block);')]
'''
open(R+'ctl2_.py','w').write(t[:a]+E+t[b:].replace("'u.cpp'","'v.cpp'").replace("'u.obj'","'v.obj'").replace("'u.exe'","'v.exe'"))
# 0043cb60 : the test with a wrong function in the place of the template's
s=open(R+'et/0043cb60.cpp').read(); d='        Function destroy = *(Function*)table;\n'; assert s.count(d)==1
bad={'never':'return o;','twice':'if (f & 1) { operator delete(o); operator delete(o); } *(void**)o = g_table; return o;','table':'if (f & 1) operator delete(o); return o;','always':'*(void**)o = g_table; operator delete(o); return o;'}
import subprocess
for n,x in bad.items():
    u=s.replace('int main()','static void* g_table;\nstatic void* __fastcall Wrong(void* o, int, unsigned int f) { %s }\nint main()'%x).replace(d,'        g_table = table; Function destroy = &Wrong;\n'); open(R+'em/cb_%s.cpp'%n,'w').write(u)
open(R+'em/cb_right.cpp','w').write(s)
