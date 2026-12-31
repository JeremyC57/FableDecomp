// NPlayerGui::CDrawSpiritScores::Draw -- draw each available player's score with a black shadow.
// Naming (NF480 r2a, 2026-11-28): the global at 0x013961E8 is bound under its PDB data name VIRTUAL_SCREEN_WIDTH (was g_CoordinateWidth; rename2 reject, T3 rename2).
// Native00644424,258bytes. Actual PlayerGui/PlayerManager/Player/FontBank/CWideString headers.
// Calls4498C0 GetPlayer(long),44A2A0 GetSpiritScoreText(long,CWideString&)const (PDB donor445C20, wrong native propagated DrawGetEnvironmentInfo name),
// 449B60 GetMultiplayerColour(long)const,438010 Draw2DText (thunk to64B6DA). Draw2DText signature PDB44AAD0: const vector/string/font/colour&,float,EEngine2DLayer,bool.
// Main component header unavailable; its native font pointer1614C is used without claiming
// a proved full-layout correspondence (donor PCutSceneMainFont occupies same offset).
// Globals13961E8/13961F0 are double coordinate scales; literals retain widened float precision.
// No actual 2D vector/colour/PrepareInfo header. Colour's real hidden-return ABI is proven
// 449B60(resultbuffer,index),ret8,EAX=resultbuffer; nontrivial constructor preserves it.
// Leaf: ?Draw@CDrawSpiritScores@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
#pragma optimize("y",off)
#pragma optimize("s",on)
#define FABLE_RETAIL_CPLAYERMANAGER_MULTIPLAYERCOLOUR   // NF289: GetMultiplayerColour 0x00449B60 from CPlayerManager.h (Ego_r + FableWin QBE)
class CRGBColour;   // NF289: the opt-in declares `class ::CRGBColour GetMultiplayerColour(long) const`; the class is defined below
#define FABLE_RETAIL_CPLAYERGUI_DRAW2DTEXT_DECL   // 0x00438010 (Ego_r)
enum EEngine2DLayer { NativeLayer67 = 67 };
class C2DVector;
#include "fable_string.h"
#include "engine/CPlayerGui.h"
#define FABLE_RETAIL_CPLAYERMANAGER_GETSPIRITSCORETEXT_DECL
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CFontBank.h"
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#include "engine/NPlayerGui_CDrawSpiritScores.h"
#include "fable_string.h"
class CEnginePrimitivePrepareInfo;
class C2DVector { public:float X,Y;C2DVector(){}C2DVector(float x,float y):X(x),Y(y){} C2DVector operator+(const C2DVector&v)const{return C2DVector(X+v.X,Y+v.Y);}};
class CRGBColour { public:unsigned char Blue,Green,Red,Alpha;CRGBColour(unsigned char r,unsigned char g,unsigned char b,unsigned char a=255){Red=r;Green=g;Blue=b;Alpha=a;}};
struct MainComponentFontView {unsigned char UnrecoveredPrefix[0x1614c];CFontBank* Font;const CFontBank&GetFont()const{return *Font;}};
extern double VIRTUAL_SCREEN_WIDTH,VIRTUAL_SCREEN_HEIGHT;
#ifdef _MSC_VER
FABLE_STATIC_ASSERT(sizeof(CRGBColour)==4);
FABLE_STATIC_ASSERT(offsetof(MainComponentFontView,Font)==0x1614c);
#endif
void NPlayerGui::CDrawSpiritScores::Draw(const CEnginePrimitivePrepareInfo&){
 Drawing=true;C2DVector position(float(VIRTUAL_SCREEN_WIDTH*double(.4f)),float(VIRTUAL_SCREEN_HEIGHT*double(.83f)));
 for(long i=0;i<4;++i){CWideString text;PlayerManager.GetPlayer(i);
  if(PlayerManager.GetSpiritScoreText(i,text)){
   CRGBColour colour=PlayerManager.GetMultiplayerColour(i);
   PlayerGui.Draw2DText(position+C2DVector(250.0f,250.0f),text,reinterpret_cast<const MainComponentFontView&>(Component).GetFont(),CRGBColour(0,0,0),1.0f,NativeLayer67,true);
   PlayerGui.Draw2DText(position,text,reinterpret_cast<const MainComponentFontView&>(Component).GetFont(),colour,1.0f,NativeLayer67,true);
   position.X+=float(VIRTUAL_SCREEN_WIDTH*double(.12f));
  }
 }
}