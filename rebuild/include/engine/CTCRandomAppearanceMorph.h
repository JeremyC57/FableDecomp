#ifndef FABLE_ENGINE_CTCRANDOMAPPEARANCEMORPH_H
#define FABLE_ENGINE_CTCRANDOMAPPEARANCEMORPH_H
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/NGraphicAppearance_CAGraphicAppearanceComponent.h"
#include "engine/CCountedPointer.h"
namespace NGraphicAppearance {class CPrimitive;}
class CTCSkeletalMorph;
// Both original complete records; retail arrays shrink16->12 and native fields10/18/1c/28.
class CTCRandomAppearanceMorph : public CTCAppearanceMorphBase, public NGraphicAppearance::CAGraphicAppearanceComponent {
#ifdef FABLE_RETAIL_VT_CTCRANDOMAPPEARANCEMORPH
// Opt-in (rows 0x00728000 and 0x00727B40): the constructor, the destructor and every virtual function of the class records of Ego_r.pdb and FableWin.pdb;
// class tables 0x0126653C and 0x01266520. Declarations only.
public:
 virtual CCharString GetClassTypeName() const;                               // 22 0x007284C0
 CTCRandomAppearanceMorph(CThing&);                                          // 0x00728000
 virtual ~CTCRandomAppearanceMorph();                                        //  0 0x00728590; 0x00727B40
 virtual CMeshMorphSet* GetMeshTextureMorphs() const;                        // 29 0x007284F0
 virtual void OnSerialise(CPersistContext&, bool);                           //  1 0x00727BC0
 virtual bool IsComponentSerialisable() const;                               // 23 0x007284E0
 virtual void OnCreate();                                                    //  4 0x00728470
 // The records also have GetPropertiesStruct and SetFromPropertiesStruct; Fable.exe has no slot for them.
 virtual void Copy(const CTCBase&);                                          // 12 0x00728400
 virtual void OnAppearanceClear();                                           // component base, 1 0x00727BF0
 virtual bool OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance&, const NGraphicAppearance::CGraphicAppearanceDrawInfo&);   // 0 0x00727D00
 virtual void GetMeshesUsed(std::vector<NGraphicAppearance::CMeshInfo>&) const;             // 2 0x00727C20
#endif
#ifdef FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_SETAPPEARANCESEED
public:
 // Opt-in (row 0x008BC1A0): ?SetAppearanceSeed@CTCRandomAppearanceMorph@@QAEXK@Z. Declaration only: no layout change.
 void SetAppearanceSeed(unsigned long seed);                                 // 0x00728460
#endif
#ifdef FABLE_RETAIL_DECAPITATE_PASS29
public:
 static CCharString FABLE_FASTCALL StatGetClassTypeName(){return CCharString("CTCRandomAppearanceMorph");}
 void UpdateDecapitationStatus();
#endif
#if defined(FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_GETMESHTEXTUREMORPHS) && !defined(FABLE_RETAIL_VT_CTCRANDOMAPPEARANCEMORPH)
public:
 // Opt-in (row 0x007284F0): ?GetMeshTextureMorphs@CTCRandomAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ, the slot-29
 // override (vftable 0x0126653C). Both PDBs list it; declaration only, no layout change.
 virtual CMeshMorphSet* GetMeshTextureMorphs() const;
#endif
private:
 void UpdateMorphSet();
 CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet> PMeshMorphSet;
 unsigned long Seed;
 std::vector<NGraphicAppearance::CPrimitive*> PrimHandles;
 CTCSkeletalMorph* PTCSkeletalMorph;
#ifdef FABLE_RETAIL_CTCRANDOMAPPEARANCEMORPH_SELFROWS_HP_G1PP2_2
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x007283F0: ?UpdateDecapitationStatus@CTCRandomAppearanceMorph@@QAEXXZ
public:
    void UpdateDecapitationStatus();
#endif
};
FABLE_STATIC_ASSERT_AT(17, sizeof(CTCRandomAppearanceMorph)==0x2c);
#endif
