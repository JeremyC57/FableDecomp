# hdr.py: writes the header texts of the kit from the reading tree's head into mv/inc (small switches, off by default)
import os
S='SCRATCH/'; H=S+'wt_cb3_t/rebuild/include/engine/'; O=S+'lanes/CB3/nx1/mv/inc/engine/'; os.makedirs(O,exist_ok=True)
for f in os.listdir(O): os.remove(O+f)
def go(n,ed,base=H):
    t=open(base+n,newline='').read()
    for a,b in ed:
        assert t.count(a)==1,(n,t.count(a),a); t=t.replace(a,b)
    open(O+n,'w',newline='').write(t)
go('CTCTavernGameCardBlackjack.h',[('''#ifdef FABLE_RETAIL_BLACKJACK_DEAL_PASS23
    // Both''','''#ifdef FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_ALLOC
    // Opt-in (row 0x004D5AAA): all three PDBs, public static. Declaration only: no layout change.
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);                       // 0x004D5AAA
#endif
#ifdef FABLE_RETAIL_BLACKJACK_DEAL_PASS23
    // Both''')])
go('CChestDef.h',[('''    virtual unsigned long GetSizeofClass();                               // slot 20 0x004D3840 ?GetSizeofClass@CChestDef@@UAEKXZ
''','''    virtual unsigned long GetSizeofClass();                               // slot 20 0x004D3840 ?GetSizeofClass@CChestDef@@UAEKXZ
#ifdef FABLE_RETAIL_CCHESTDEF_ALLOC
    // Opt-in (row 0x004D805C): all three PDBs, public. Declarations only: no layout change.
    CChestDef();                                                          // 0x004D3826
    static CDefClassBase* FABLE_FASTCALL Alloc();                         // 0x004D805C
#endif
''')])
go('CUserProfileManager.h',[('''class CUserProfileManager {
public:
''','''#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_DEVICERESETCALLBACK
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CDeviceResetCallback.h"
// Opt-in (row 0x00406800): the two bases of retail's RTTI, CBaseClassNonCopyable at +0x00 and CDeviceResetCallback at +0x04. Not together with
// another switch of this header that lays out members.
class CUserProfileManager : public CBaseClassNonCopyable, public CDeviceResetCallback {
protected:
    // All three PDBs, protected virtual; the class table 0x0122E230 of the second base.
    virtual void OnPreDeviceReset();                                      // slot 0 0x004067F0
    virtual bool OnPostDeviceReset();                                     // slot 1 0x00406800
#else
class CUserProfileManager {
#endif
public:
#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_DELETETEMPSAVESFORPROFILE
    // Opt-in (row 0x00406770): all three PDBs, public. Declaration only: no layout change.
    void DeleteTempSavesForProfile(const CWideString& profile);           // 0x00406770
#endif
#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_LOAD
    // Opt-in (row 0x0040D350): all three PDBs. Declarations only: no layout change.
    void Load();                                                          // 0x0040D350
    static bool FABLE_FASTCALL VerifySignature(const CWideString& file);  // 0x00409730
protected:
    void LoadGameState(class CAFile& file);                               // 0x0040BCA0
public:
#endif
''')])
go('CDisplayEngine.h',[('''#ifdef FABLE_RETAIL_CDISPLAYENGINE_DORENDER
''','''#ifdef FABLE_RETAIL_CDISPLAYENGINE_CHANGETEXTURECOLOURDEPTH
    // Opt-in (row 0x00434DC0): all three PDBs, public. Declaration only: no layout change.
    void ChangeTextureColourDepth(long depth);                           // 0x00434DC0
#endif
#ifdef FABLE_RETAIL_CDISPLAYENGINE_DORENDER
''')])
go('NUISystem_CManager.h',[('''enum EEngine2DLayer {''','''#if defined(FABLE_RETAIL_CMANAGER_SHOWERRORMESSAGE) && !defined(FABLE_RETAIL_CMANAGER_ERRORMESSAGE)
// Opt-in (row 0x0041E61B): the global enum and the free function, as FABLE_RETAIL_CMANAGER_ERRORMESSAGE declares them behind the class.
enum ERRORMESSAGE_TYPE { EMT_CONTROLLER_DISCONNECT, EMT_DIRTY_DISC };      // all three PDBs
void FABLE_FASTCALL ShowErrorMessage(ERRORMESSAGE_TYPE type);             // 0x0041E61B
#endif
enum EEngine2DLayer {'''),('''#ifdef FABLE_RETAIL_CMANAGER_ERRORMESSAGE
// Retail opt-in (chunk 1022''','''#if defined(FABLE_RETAIL_CMANAGER_SHOWERRORMESSAGE) && !defined(FABLE_RETAIL_CMANAGER_ERRORMESSAGE)
// Opt-in (row 0x0041E61B): all three PDBs, public. Declaration only: no layout change.
public: void ShowErrorMessage(ERRORMESSAGE_TYPE type);                    // 0x0041DB84
#endif
#ifdef FABLE_RETAIL_CMANAGER_ERRORMESSAGE
// Retail opt-in (chunk 1022'''),('''enum ERRORMESSAGE_TYPE { };
''','''#ifdef FABLE_RETAIL_CMANAGER_ERRORMESSAGE_ENUMERATORS                         // opt-in (row 0x0042DC94): the enumerators of all three PDBs
enum ERRORMESSAGE_TYPE { EMT_CONTROLLER_DISCONNECT, EMT_DIRTY_DISC };
#else
enum ERRORMESSAGE_TYPE { };
#endif
''')])
go('CNewFrontendGameComponent.h',[('''    void Update();                                                       // 0x0042DC94
''','''    void Update();                                                       // 0x0042DC94
#ifdef FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_ISCONTROLLERDISCONNECTED
    // Opt-in (row 0x0042DC94): all three PDBs, private. Declaration only: no layout change.
    bool IsControllerDisconnected();                                     // 0x0042DC63
#endif
''')])
go('NPlayerGui_CDrawNPCName.h',[('''#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_DRAW
''','''#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HIDESCREENSHOTMESSAGE
    // Opt-in (row 0x004379F0): FableWin.pdb and Ego_d.pdb, public, expanded in Fable.exe (0x004379F6). No layout change.
    void HideScreenshotMessage() { ScreenShotMessageCounter = -1; }
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_DRAW
''')])
go('NUISystem_CKeyRedefiner.h',[('''protected:
    CText* PActionText; ''','''#ifdef FABLE_RETAIL_CKEYREDEFINER_RESETBUTTONCOUNTS
    // Opt-in (row 0x00557840): all three PDBs, a public static function and two private static counters. No layout change.
private:
    static long ContextButtonCount;                         // 0x013B8ACC
    static long QuickAccessButtonCount;                     // 0x013B8AD0
public:
    static void FABLE_FASTCALL ResetButtonCounts();         // 0x00557840
#endif
protected:
    CText* PActionText; ''')])
go('CThingManager.h',[('''#ifdef FABLE_RETAIL_CTHINGMANAGER_REMOVEFROMGAMEOBJECTLIST
''','''#ifdef FABLE_RETAIL_CTHINGMANAGER_ADDTOLISTS
    // Opt-in (rows 0x0051DF60, 0x0051DF70): all three PDBs, public. Declarations only: no layout change.
public:
    void AddToPhysicalList(class CThingPhysical& thing);                 // 0x0051DF60
    void AddToGameObjectList(class CThingGameObject& thing);             // 0x0051DF70
#endif
#ifdef FABLE_RETAIL_CTHINGMANAGER_REMOVEFROMGAMEOBJECTLIST
''')])
go('CTCHeroStats.h',[('''#ifdef FABLE_RETAIL_CTCHEROSTATS_KICK_PASS23
''','''#ifdef FABLE_RETAIL_CTCHEROSTATS_RESETDEATHDEFAULTS
    // Opt-in (rows 0x0057A5A5, 0x0057A5B6, 0x00896FD0, 0x008970F0): all three PDBs, public. Declarations only: no layout change.
    void ResetDeathRecoverMarkerNameToDefault();                          // 0x0057A5A5
    void ResetWhetherToFailQuestOnDeathToDefault();                       // 0x0057A5B6
#endif
#ifdef FABLE_RETAIL_CTCHEROSTATS_KICK_PASS23
''')])
go('CSoundThemeDef.h',[('''    CRGBColour EditColour;                        // +0x3c
''','''#ifdef FABLE_RETAIL_CSOUNDTHEMEDEF_COPY
    // Opt-in (row 0x0045C549): all three PDBs, public; Copy is slot 19 of the class table. Declarations only: no layout change.
    CSoundThemeDef& operator=(const CSoundThemeDef& other);                // 0x0045C54E
    virtual void Copy(const CDefClassBase* other);                         // 0x0045C549
#endif
    CRGBColour EditColour;                        // +0x3c
''')])
go('CBlendedParticleEffectSet.h',[('''    float Particle2Value;                                                // +0x0c
''','''    float Particle2Value;                                                // +0x0c
#ifdef FABLE_RETAIL_CBLENDEDPARTICLEEFFECTSET_TRANSFERBINARYOUT
    // Opt-in (row 0x00469309): all three PDBs, public. Declaration only: no layout change.
    void TransferBinaryOut(class CDataOutputStream& stream) const;       // 0x00469345
#endif
''')])
go('CPersistTraits.h',[('''#ifdef FABLE_RETAIL_CPERSISTTRAITS_HEROSTATINCREASEDATA_BINARYOUT
''','''#ifdef FABLE_RETAIL_CPERSISTTRAITS_CBLENDEDPARTICLEEFFECTSET_BINARYOUT
// Opt-in (row 0x00469309 GFSerialiseMapBinaryOut<CBlendedParticleEffectSet, long>): ?TransferBinaryOut@?$CPersistTraits@VCBlendedParticleEffectSet@@@@QAEXAAVCDataOutputStream@@
// ABVCBlendedParticleEffectSet@@@Z (FableWin.pdb, Ego_d.pdb), expanded in retail. Needs FABLE_RETAIL_CBLENDEDPARTICLEEFFECTSET_TRANSFERBINARYOUT.
#include "engine/CBlendedParticleEffectSet.h"
template<> class CPersistTraits<CBlendedParticleEffectSet> {
public:
    CBlendedParticleEffectSet DefaultVal;
    void TransferBinaryOut(CDataOutputStream& stream,const CBlendedParticleEffectSet& value) { value.TransferBinaryOut(stream); }
};
#endif
#ifdef FABLE_RETAIL_CPERSISTTRAITS_CHEROMARRIAGEINFO_BINARYOUT
// Opt-in (row 0x0057F109 GFSerialiseVectorBinaryOut<CHeroMarriageInfo>): ?TransferBinaryOut@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCDataOutputStream@@ABVCHeroMarriageInfo@@@Z
// (all three PDBs), out of line at 0x0057A3CD. Declaration only.
#include "engine/CHeroMarriageInfo.h"
template<> class CPersistTraits<CHeroMarriageInfo> {
public:
    CHeroMarriageInfo DefaultVal;
    void TransferBinaryOut(CDataOutputStream& stream,const CHeroMarriageInfo& value);             // 0x0057A3CD
};
#endif
#ifdef FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYOUT
// Opt-in (row 0x00472841 GFSerialiseMapBinaryOut<CCharString, long>): ?TransferBinaryOut@?$CPersistTraits@VCCharString@@@@QAEXAAVCDataOutputStream@@ABVCCharString@@@Z (FableWin.pdb,
// Ego_d.pdb), expanded in retail: the text with its end mark. Needs FABLE_RETAIL_CCHARSTRING and fable_string.h.
#include "engine/CDataOutputStream.h"
template<> class CPersistTraits<CCharString> {
public:
    CCharString DefaultVal;
    void TransferBinaryOut(CDataOutputStream& stream,const CCharString& value) { stream.WriteNullTerminatedString(value); }
};
#endif
#ifdef FABLE_RETAIL_CPERSISTTRAITS_HEROSTATINCREASEDATA_BINARYOUT
''')])
go('CSubtitleRenderer.h',[('''        ~CSetTextInfo();                                                 // 0x0043E3D0
''','''#ifndef FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO_IMPLICIT_DTOR            // opt-in (row 0x00440B40): the PDBs flag it compiler-generated, retail expands it there
        ~CSetTextInfo();                                                 // 0x0043E3D0
#endif
''')])
go('CEngineLocalDetailLayerDef.h',[('''    virtual ~CEngineLocalDetailLayerDef();  ''','''#ifdef FABLE_RETAIL_CENGINELOCALDETAILLAYERDEF_COPY_CTOR_DECL
    // Opt-in (row 0x00479C94): the copy constructor, called out of line. Declaration only: no layout change.
    CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other);   // 0x004773F1
#endif
    virtual ~CEngineLocalDetailLayerDef();  ''')])
go('CFrontendGameComponent.h',[('''    void GetWorldNames();                                                     // 0x00495890
''','''    void GetWorldNames();                                                     // 0x00495890
#ifdef FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CHANGESELECTION
    // Opt-in (row 0x00494380): all three PDBs, private. Declaration only: no layout change.
    bool ChangeSelection(NGameComponentHelpers::ECursorMovement movement);    // 0x00494380
#endif
''')])
go('NGraphicAppearance_CTCGraphicAppearance.h',[(''' long FrameUpdatedWasRenderedFlag;
''','''#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG   // opt-in (row 0x004BC620): the const member below writes it
 mutable
#endif
 long FrameUpdatedWasRenderedFlag;
'''),(''' unsigned char SelfIlluminating:1,ForceResendEveryRenderFrame:1,ResendPrimsEveryRenderFrame:1,DisableOcclusionTesting:1,DrawAfterWater:1,CachedStaticFocalPos:1,RenderedLastFrame:1,PrimitivesDrawn:1;
''','''#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG
 mutable
#endif
 unsigned char SelfIlluminating:1,ForceResendEveryRenderFrame:1,ResendPrimsEveryRenderFrame:1,DisableOcclusionTesting:1,DrawAfterWater:1,CachedStaticFocalPos:1,RenderedLastFrame:1,PrimitivesDrawn:1;
'''),('''public:
 const CEngineGraphic& GetMainGraphic()const{return MainGraphic;}
''','''#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG
 // Opt-in (rows 0x004BC620, 0x004BD200): all three PDBs, protected. Declaration only: no layout change.
 void UpdateRenderedLastFrameFlag()const;                                // 0x004BC620
#endif
public:
 const CEngineGraphic& GetMainGraphic()const{return MainGraphic;}
''')])
go('CEnginePrimitiveHandle.h',[('''#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#ifdef''','''#ifdef FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_WASRENDERED
    // Opt-in (row 0x004BC620): FableWin.pdb and Ego_d.pdb, public, expanded in Fable.exe (0x004BC63C). No layout change.
    bool WasRendered() const { return !Data.IsNull() && Data->WasRendered(); }
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#ifdef''')])
go('CThingMapManager.h',[('''    C2DExtentsI Dimensions;
''','''    C2DExtentsI Dimensions;
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL
    // Opt-in (rows 0x00637980, 0x00637A10): all three PDBs, protected. Declaration only: no layout change.
    void RemoveMapwhoNodeFromCell(CThingMapCell& cell, CMapwhoNode& node);   // 0x00637980
#endif
'''),('''public:
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_DEBUGDRAW
''','''public:
#if defined(FABLE_RETAIL_CTHINGMAPMANAGER_CTOR_DTOR) && defined(FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27)
    // Opt-in (rows 0x005191E0, 0x0051A080): all three PDBs, public. Declarations only: no layout change.
    CThingMapManager();                                                  // 0x005191E0
    virtual ~CThingMapManager();                                         // 0x0051A0A0
#endif
#ifdef FABLE_RETAIL_CTHINGMAPMANAGER_DEBUGDRAW
''')])
go('CTCInventoryQuests.h',[('''class CTCInventoryQuests : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
''','''class CTCInventoryQuests : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_GETQUESTPOSITIONANDREMOVEIT
    // Opt-in (row 0x0061A2C0): all three PDBs, public. Declaration only: no layout change.
public:
    long GetQuestPositionAndRemoveIt(long quest_def_index);              // 0x0061A2C0
private:
#endif
''')])
go('CQuestManager.h',[('''        bool IsBetweenQuestStartAndFinishScreens() const;        // 0x004AF290
''' if False else '''    bool IsBetweenQuestStartAndFinishScreens() const;        // 0x004AF290
''','''    bool IsBetweenQuestStartAndFinishScreens() const;        // 0x004AF290
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES
    // Opt-in (rows 0x004B1110, 0x00891870): all three PDBs, public. Declaration only: no layout change.
    bool IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const;   // 0x004B1110
#endif
''')])
t=open(O+'NGraphicAppearance_CTCGraphicAppearance.h').read(); a='''class CTCGraphicAppearance : public CTCBase {
'''; assert t.count(a)==1
open(O+'NGraphicAppearance_CTCGraphicAppearance.h','w').write(t.replace(a,a+'''#ifdef FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DRAW
    // Opt-in (rows 0x00771230, 0x0083BA70, 0x00703590): all three PDBs, public. Declarations only: no layout change.
public:
    void Draw(const CEnginePrimitivePrepareInfo& info);                  // 0x004BE4E0
#ifndef FABLE_RETAIL_CTHINGMARKER_DRAW_PASS29
    void Draw(const CEnginePrimitivePrepareInfo& info, const class C3DPositionInterpolator& position, const class C3DOrientationInterpolator& orientation);   // 0x004BE490
#endif
private:
#endif
'''))
go('CTCInGameMenu.h',[('''    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);             // 0x004D559D
''','''    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);             // 0x004D559D
#ifdef FABLE_RETAIL_CTCINGAMEMENU_RECEIVINGINPUT
    // Opt-in (rows 0x0047D6F2, 0x00690480): all three PDBs, public. Declarations only: no layout change.
    bool IsAnySliderReceivingInput() const;                          // 0x0047D483
    bool IsQuitMenuReceivingInput() const;                           // 0x0047D537
    bool IsLoadMenuReceivingInput() const;                           // 0x0047D648
    bool IsSaveMenuReceivingInput() const;                           // 0x0047D6F2
    void CloseInGameMenuViaGameEvent();                              // 0x0047D21C
    friend class CInputProcessInGameMenu;                            // 0x00690480 reads the private SaveGameIndex; no PDB has an accessor (friends stand in no PDB: inferred)
#endif
''')])
go('CWorld.h',[('''    static long __fastcall GetFrame();                       // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
''',None)] ) if False else None
t=open(H+'CWorld.h',newline='').read(); a='''    static long __fastcall GetFrame();                       // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
'''; i=t.index(a)+len(a)
open(O+'CWorld.h','w',newline='').write(t[:i]+'''#ifdef FABLE_RETAIL_CWORLD_GETFRAMEASSTRING
    // Opt-in (row 0x006EDC50): all three PDBs, public static. Declaration only: no layout change.
    static CCharString FABLE_FASTCALL GetFrameAsString();    // 0x0049D880
#endif
#ifdef FABLE_RETAIL_CWORLD_GETFRAMESTARTED3DRENDERING
    // Opt-in (row 0x004BD200): FableWin.pdb and Ego_d.pdb, public, expanded in Fable.exe (0x004BD290). No layout change.
    long GetFrameStarted3DRendering() const { return FrameStarted3DRendering; }
#endif
'''+t[i:])
# CCombatManager.h: on top of the text of C_NTEXT_2, which lands first (its switch declares RegisterAttackingCombatant)
import subprocess,shutil
B2=S+'lanes/CB3/nx1/cure/base2/'; os.makedirs(B2,exist_ok=True); shutil.copy(H+'CCombatManager.h',B2+'CCombatManager.h'); subprocess.check_call(['patch','-s','--no-backup-if-mismatch',B2+'CCombatManager.h',S+'swarm/hdr/C_NTEXT_2/CCombatManager.diff'])
go('CCombatManager.h',[('''#ifdef FABLE_RETAIL_CCOMBATMANAGER_SETUPPLACEMENTWHEEL
 // Opt-in (hand4a''','''#ifdef FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATANT
 // Opt-in (row 0x006EDC50): private; GetWorld stands in FableWin.pdb (combat_manager.hpp, line 259) and Ego_d.pdb, UpdateAttackingCombatantsList in all three PDBs. No layout change.
 // Not together with FABLE_RETAIL_CCOMBATMANAGER_SETUPPLACEMENTWHEEL, which has GetWorld too.
private:
 CWorld& GetWorld() const { return World; }
 void UpdateAttackingCombatantsList(CCombatantInfo& info, bool force);                                                // 0x006ED030
public:
#endif
#ifdef FABLE_RETAIL_CCOMBATMANAGER_SETUPPLACEMENTWHEEL
 // Opt-in (hand4a''')],B2)
go('CBBBFileException.h',[(''' CBBBFileException(CCharString,EFileExceptionType);
''',''' CBBBFileException(CCharString,EFileExceptionType);
#ifdef FABLE_RETAIL_CBBBFILEEXCEPTION_CTOR_INLINE
 // Opt-in (row 0x00A5B260): the two inline accessors are not needed there; the body of the constructor stands behind the class.
#endif
''')]) if False else None
go('CTCCarryable.h',[('''    bool          ForceFragility;                                    // +0x0c
#ifdef''','''    bool          ForceFragility;                                    // +0x0c
#ifdef FABLE_RETAIL_CTCCARRYABLE_CARRIEDPOSITIONINTERPOLATORS
    // Opt-in (row 0x00703590): all three PDBs, public. Declaration only: no layout change.
    bool GetCarriedPositionInfo(class C3DPositionInterpolator& position, class C3DOrientationInterpolator& orientation, float time) const;   // 0x00705B00
#endif
#ifdef''')])
go('CTCPhysicsBase.h',[('''public:
#ifndef FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR   // opt-in (row 0x006B0730): the class records in Ego_r.pdb and FableWin.pdb mark''','''public:
#ifdef FABLE_RETAIL_CTCPHYSICSBASE_GETINTERPOLATORS
    // Opt-in (row 0x00703590): all three PDBs, public. Declarations only: no layout change.
    void GetPositionInterpolator(class C3DPositionInterpolator& position) const;             // 0x006B0250
    void GetOrientationInterpolator(class C3DOrientationInterpolator& orientation) const;    // 0x006B0460
#endif
#ifndef FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR   // opt-in (row 0x006B0730): the class records in Ego_r.pdb and FableWin.pdb mark''')])
go('CTCParticleAttachmentTracker.h',[('''    void SetParticleAsAttached(CThing&);
''','''    void SetParticleAsAttached(CThing&);
#ifdef FABLE_RETAIL_CTCPARTICLEATTACHMENTTRACKER_UPDATEATTACHEDPARTICLES
    // Opt-in (row 0x00703590): all three PDBs, public. Declaration only: no layout change.
    void UpdateAttachedParticles(float time);                        // 0x0071A9C0
#endif
''')])
# CInputEvent.h: the hunk of C_NTEXT_2 (swarm/hdr/C_NTEXT_2/CInputEvent.diff), same switch, same text
import subprocess,shutil
shutil.copy(H+'CInputEvent.h',O+'CInputEvent.h'); subprocess.check_call(['patch','-s','--no-backup-if-mismatch',O+'CInputEvent.h','SCRATCH/swarm/hdr/C_NTEXT_2/CInputEvent.diff'])
# two new headers (cure of 29 December): every member of the class records in the PDBs
open(O+'CTCSoundAtmosphere.h','w').write('''#ifndef FABLE_ENGINE_CTCSOUNDATMOSPHERE_H
#define FABLE_ENGINE_CTCSOUNDATMOSPHERE_H
// CTCSoundAtmosphere and CTCSoundAtmosphereVillage: members, access and order from the class records of all three PDBs; class tables 0x01271DFC and
// 0x0124111C of Fable.exe. The destructors, copy constructors and assignments are the compiler's own in the PDBs, so none is declared.
#include <stddef.h>
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CSoundAtmospheresDef;
class CTCSoundAtmosphere : public CTCBase {
public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_SOUND_ATMOSPHERE; }
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21 0x004DCE6F
    CTCSoundAtmosphere(CThing& thing);                                   // 0x007F5370
    virtual void OnInitialActivate();                                    // slot 6 0x007F53A0
    virtual bool HasFrameUpdate() const;                                 // slot 8 0x004DCE75
    virtual void FrameUpdate();                                          // slot 9 0x007F53B0
    virtual float GetGain(const CCharString& name) = 0;                  // slot 28
protected:
    float TimeUntilNextUpdate;                                           // +0x0C
private:
    CDefPointer<const CSoundAtmospheresDef> PDef;                        // +0x10
};
FABLE_STATIC_ASSERT(sizeof(CTCSoundAtmosphere) == 0x14);

class CTCSoundAtmosphereVillage : public CTCSoundAtmosphere {
public:
    static CTCBase* FABLE_FASTCALL Alloc(CThing& thing);                 // 0x004DF1CC
    static CCharString FABLE_FASTCALL StatGetClassTypeName();            // 0x004D6122
    virtual CCharString GetClassTypeName() const;                        // slot 22 0x004DCE78
    CTCSoundAtmosphereVillage(CThing& thing) : CTCSoundAtmosphere(thing) { }   // 0x004DCE57
    virtual void OnInitialActivate();                                    // slot 6 0x007F50B0
    virtual float GetGain(const CCharString& name);                      // slot 28 0x007F5150
private:
    long NumLivingSpaces;                                                // +0x14
    long NumVillageMembers;                                              // +0x18
};
FABLE_STATIC_ASSERT(sizeof(CTCSoundAtmosphereVillage) == 0x1C);
#endif
''')
open(O+'CThingFilter_InArea.h','w').write('''#ifndef FABLE_ENGINE_CTHINGFILTER_INAREA_H
#define FABLE_ENGINE_CTHINGFILTER_INAREA_H
// Base, members and access from the class records of all three PDBs. ??0CThingFilter_InArea@@QAE@ABVC2DBoxF@@@Z stands in FableWin.pdb and Ego_d.pdb:
// expanded in Fable.exe.
#include "rebuild_abi.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
class CThingFilter_InArea : public std::unary_function<CThing, bool> {
public:
    CThingFilter_InArea(const C2DBoxF& area) : Area(area) { }
    bool operator()(const CThing& thing) const;                          // 0x006A7990
private:
    C2DBoxF Area;                                                        // +0x00
};
FABLE_STATIC_ASSERT(sizeof(CThingFilter_InArea) == 0x10);
#endif
''')
