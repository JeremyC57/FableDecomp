#ifndef FABLE_ENGINE_CTCCHEST_H
#define FABLE_ENGINE_CTCCHEST_H
// Chunk 1010 (row 0x00896390 CGameScriptInterface::OpenChest): the chest component (interface TCI_CONTAINER 0x3C, the
// `mov [esp+10h],3Ch ; call 0x0040F020` lookup) as script code reaches it. Methods only, no layout (the row holds a pointer):
//   ?GetOpenAnimNameForCreature@CTCChest@@QBE?AVCCharString@@XZ  0x00750240 (FableWin.pdb; the landed row spells it GetOpenAnimationForCreature)
//   ?Open@CTCChest@@QAEXXZ                                        0x00750540 (FableWin.pdb; landed row CTCChest_Open_00750540)
//   ?Close@CTCChest@@QAEXXZ                                       0x007506C0 (FableWin.pdb; landed row CTCChest_Close_007506C0)
// Needs the polymorphic CTCBase (FABLE_RETAIL_CTCBASE); defines it when the includer has not.
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
class CCharString;
#ifdef FABLE_RETAIL_VT_CTCCHEST
// Opt-in (kit C_CTCPLAIN_1): the whole class of the class records of Ego_r.pdb and FableWin.pdb over CTCContainerRewardHero; class table 0x0126957C, 28 slots, 0x3C bytes.
// Members: Ego_r.pdb, 64 bytes; its vector is 16 bytes, Fable.exe's 12, so its offsets run 4 higher.
#include "engine/CTCContainerRewardHero.h"
#include "engine/CIntelligentPointer.h"
class COpenCloseHelper {                                                 // 0x14 bytes; functions, members and their access: the class records of Ego_r.pdb and FableWin.pdb. Fable.exe expands the two with a body here
public:
    COpenCloseHelper() { InitClosed(); TotalTimeToOpen = 1.0f; TotalTimeToClose = 1.0f; }
    COpenCloseHelper(float, float);
    void Reset(float, float);
    float GetOpenCloseTransitionAmount(float) const;
    float GetOpenCloseTransitionAmount() const;
    float GetUpdateTransitionAmount() const;
    void Open();
    bool IsOpened() const;
    bool IsOpening() const;
    void Close();
    bool IsClosed() const;
    bool IsClosing() const;
    bool IsFrameUpdateNeeded();
    void FrameUpdate(float);
    void InitOpened();
    void InitClosed() { Opened = false; Closed = true; OpenCloseTransitionAmount = LastOpenCloseTransitionAmount = 0.0f; Opening = false; Closing = false; }
private:
    bool Opened, Closed, Opening, Closing;                               // +0x00
    float OpenCloseTransitionAmount, LastOpenCloseTransitionAmount;      // +0x04
    float TotalTimeToOpen, TotalTimeToClose;                             // +0x0c
};
class CTCChest : public CTCContainerRewardHero {
public:
    virtual CCharString GetClassTypeName() const;                        // 22 0x00750930
    CTCChest(CThing&);                                                   // 0x007508D0
    virtual ~CTCChest();                                                 //  0 0x00750980; 0x00750850
    virtual void OnCreate();                                             //  4 0x00750730
    virtual void FrameUpdate();                                          //  9 0x00750780
    virtual bool HasFrameUpdate() const;                                 //  8 0x00750950
    virtual void BulletTimeFrameUpdate();                                // 10 0x00750960
    virtual void OnInitialActivate();                                    //  6 0x00750530
    virtual bool IsComponentSerialisable() const;                        // 23 0x00750970
    virtual void OnSerialise(CPersistContext&, bool);                    //  1 0x00750010
    void Open();                                                         // 0x00750540
    void Close();                                                        // 0x007506C0
    bool IsOpen() const;
    bool IsOpening() const;
    bool IsClosed() const;
    long GetNumberOfKeysToUnlock(CCharString&) const;                    // 0x00750050
    void DisplayLockedMessage() const;
    CCharString GetOpenAnimNameForCreature() const;                      // 0x00750240
private:
    void UpdateAnimation(float);
    void InitClosed();                                                   // 0x007502D0
    void SetTargetable(bool);
    COpenCloseHelper            ChestOpener;                             // +0x1c
    bool                        ChestOpen;                               // +0x30
    CIntelligentPointer<CThing> POpenParticle;                           // +0x31
};
FABLE_STATIC_ASSERT_AT(11, sizeof(CTCChest) == 0x3c);
#else
#ifdef FABLE_RETAIL_CTCCHEST_MEMBERS
#include "engine/CIntelligentPointer.h"
// Add-only opt-in (rows 0x00750050 GetNumberOfKeysToUnlock / 0x00750540 Open): Ego_r.pdb COpenCloseHelper and the CTCChest members after the container base.
class COpenCloseHelper {
public:
    void Open() { Opened = false; Closed = false; Opening = true; Closing = false; }   // ?Open@COpenCloseHelper@@QAEXXZ, inline in retail
private:
    bool Opened, Closed, Opening, Closing;                               // +0x00
    float OpenCloseTransitionAmount, LastOpenCloseTransitionAmount;      // +0x04
    float TotalTimeToOpen, TotalTimeToClose;                             // +0x0c
};
#pragma pack(push, 1)
#endif
class CTCChest : public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCCHEST_MEMBERS
    long GetNumberOfKeysToUnlock(CCharString& key_name) const;           // 0x00750050 ?GetNumberOfKeysToUnlock@CTCChest@@QBEJAAVCCharString@@@Z
#ifndef FABLE_RETAIL_CTCCHEST_SETTARGETABLE_ONE
    void SetPushableByHero(bool pushable);                               // 0x007502A0
#endif
private:
    unsigned char _pad_0x0c[0x1c - 0x0c];                                // +0x0c container base members (not modelled)
    COpenCloseHelper ChestOpener;                                        // +0x1c
    bool ChestOpen;                                                      // +0x30
    CIntelligentPointer<CThing> POpenParticle;                           // +0x31
#ifdef FABLE_RETAIL_CTCCHEST_SETTARGETABLE_ONE
    void SetTargetable(bool targetable);                                 // 0x007504E0 ?SetTargetable@CTCChest@@AAEX_N@Z (FableWin.pdb)
#endif
public:
#endif
    CCharString GetOpenAnimNameForCreature() const;                      // 0x00750240
    void Open();                                                         // 0x00750540
    void Close();                                                        // 0x007506C0
#ifdef FABLE_RETAIL_CTCCHEST_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x00750950
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x00750970
public:
#endif
#ifdef FABLE_RETAIL_CTCCHEST_VSLOTS2
// agentFAM04 (2026-11-11): retail virtuals and the non-virtual they call (Ego_r.pdb / FableWin.pdb spellings; TLC vtable slots aligned with the Xbox 360 Test PDB order). Declarations only (no layout change).
public:
    virtual void OnInitialActivate();                                    // slot 6, 0x00750530 (tail call to InitClosed)
    virtual void BulletTimeFrameUpdate();                                // slot 10, 0x00750960 (the slot-9 FrameUpdate)
private:
    void InitClosed();                                                   // 0x007502D0 ?InitClosed@CTCChest@@AAEXXZ
public:
#endif // FABLE_RETAIL_CTCCHEST_VSLOTS2
};
#ifdef FABLE_RETAIL_CTCCHEST_MEMBERS
#pragma pack(pop)
#endif
#endif // FABLE_RETAIL_VT_CTCCHEST
#endif
