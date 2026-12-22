#ifndef FABLE_ENGINE_CTCWOUND_H
#define FABLE_ENGINE_CTCWOUND_H
// Original classes/signatures: both PDB type records in evidence/00839940.
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCWOUND_CWOUND
#include "engine/CWoundMorphs.h"
class CTCTextureDecal;
#endif
// Declared callable interface only; no instance is constructed or sized by this row.
class CTCWound:public CTCBase {public:
#ifdef FABLE_RETAIL_CTCWOUND_CWOUND
 // Retail opt-in: the nested wound record (Ego_r.pdb, 68 bytes) and its methods in the PDB spellings (Ego_r.pdb / FableWin.pdb:
 // the strength getters and UpdateDecal protected, Update public). Declarations only.
 class CWound {
 public:
  void Update(CTCTextureDecal& decals);                                                                       // 0x00757570
 protected:
  float GetWoundStrength() const;                                                                             // 0x007572D0
  float GetScarStrength() const;                                                                              // 0x00757340
  void UpdateDecal(CTCTextureDecal& decals,long& entry_id,long decal,long texture_index,float strength);      // 0x00757440
  CWoundMorphs::CEntry Desc;                                                                                  // +0x00
  unsigned long Duration;                                                                                     // +0x28
  long WoundTextureDecalEntryID,WoundBumpDecalEntryID,ScarTextureDecalEntryID,ScarBumpDecalEntryID;           // +0x2C..+0x38
  long MorphIndex;                                                                                            // +0x3C
  bool Dead,HadUpdate;                                                                                        // +0x40 / +0x41
 };
#endif
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_WOUND;}
 bool AddPossibleWoundGivenStrikePoint(const C3DVector&);
};
#endif
