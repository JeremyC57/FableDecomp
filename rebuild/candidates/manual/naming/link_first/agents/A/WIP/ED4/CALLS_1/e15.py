import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
p='rebuild/tests/00/64/NPlayerGuiCDrawMorality_Draw_006448a4_test.cpp'; open(p,'wb').write(subprocess.run(['git','show','HEAD:'+p],capture_output=True,check=True).stdout)
t,n=rd(p)
for x,y in (('0x006448A4 DrawMoralityNative::Draw','0x006448A4 NPlayerGui::CDrawMorality::Draw'),
 ('struct DrawMoralityNative { void Draw(const CEnginePrimitivePrepareInfo&); };','namespace NPlayerGui { class CDrawMorality { public: void Draw(const CEnginePrimitivePrepareInfo&); }; }'),
 ('struct PlayerGuiDefNative;\nPlayerGuiDefNative* __fastcall PeekGuiDef() { return (PlayerGuiDefNative*)g_def; }','class CPlayerGuiDef;\nclass CPlayerGui { public: static const CPlayerGuiDef& __fastcall PeekGuiDef(); };\nconst CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef() { return *(const CPlayerGuiDef*)g_def; }'),
 ('DrawMoralityNative* d = (DrawMoralityNative*)self;','NPlayerGui::CDrawMorality* d = (NPlayerGui::CDrawMorality*)self;')):
    assert t.count(x)==1,x; t=t.replace(x,y)
wr(p,t,n)
