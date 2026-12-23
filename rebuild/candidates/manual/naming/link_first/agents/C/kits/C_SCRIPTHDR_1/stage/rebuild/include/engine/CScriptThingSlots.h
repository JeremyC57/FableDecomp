// engine/CScriptThingSlots.h: the virtual functions of CScriptThing in slot order, for a row that must keep a class model of its own
// (retail expands other copies of the constructor or destructor there). Same declarations as engine/CScriptThing.h; a row states no slot itself.
// Use: inside the class body, after `public:`; no include guard, it is included once per range:
//     #define FABLE_SLOT_FIRST 7
//     #define FABLE_SLOT_LAST 20
//     #include "engine/CScriptThingSlots.h"
// Before the class: #include "engine/fable_slot_types.h".
#if FABLE_SLOT_FIRST <= 1 && 1 <= FABLE_SLOT_LAST
    virtual const CCharString& GetName() const;  // slot 1  0x004AA8B0
#endif
#if FABLE_SLOT_FIRST <= 2 && 2 <= FABLE_SLOT_LAST
    virtual CCharString GetDefName() const;  // slot 2  0x004AA8D0
#endif
#if FABLE_SLOT_FIRST <= 3 && 3 <= FABLE_SLOT_LAST
    virtual CCharString GetDataString() const;  // slot 3  0x004AA900
#endif
#if FABLE_SLOT_FIRST <= 4 && 4 <= FABLE_SLOT_LAST
    virtual void SetDataString(const CCharString&);  // slot 4  0x004AA930
#endif
#if FABLE_SLOT_FIRST <= 5 && 5 <= FABLE_SLOT_LAST
    virtual C3DVector GetFocalPos() const;  // slot 5  0x004AA940
#endif
#if FABLE_SLOT_FIRST <= 6 && 6 <= FABLE_SLOT_LAST
    virtual const C3DVector& GetPos() const;  // slot 6  0x004AA980
#endif
#if FABLE_SLOT_FIRST <= 7 && 7 <= FABLE_SLOT_LAST
    virtual C3DVector GetHomePos() const;  // slot 7  0x004AA9A0
#endif
#if FABLE_SLOT_FIRST <= 8 && 8 <= FABLE_SLOT_LAST
    virtual CCharString GetCurrentMapName() const;  // slot 8  0x004AA9E0
#endif
#if FABLE_SLOT_FIRST <= 9 && 9 <= FABLE_SLOT_LAST
    virtual CCharString GetHomeMapName() const;  // slot 9  0x004AAA10
#endif
#if FABLE_SLOT_FIRST <= 10 && 10 <= FABLE_SLOT_LAST
    virtual float GetAngleXY() const;  // slot 10  0x004AAA40
#endif
#if FABLE_SLOT_FIRST <= 11 && 11 <= FABLE_SLOT_LAST
    virtual CThing* GetPThing() const;  // slot 11  0x004AAA60
#endif
#if FABLE_SLOT_FIRST <= 12 && 12 <= FABLE_SLOT_LAST
    virtual unsigned __int64 GetPThingUniqueID() const;  // slot 12  0x004AAA70
#endif
#if FABLE_SLOT_FIRST <= 13 && 13 <= FABLE_SLOT_LAST
    virtual EAIStateGroupType GetCurrentStateGroupType() const;  // slot 13  0x004AAA90
#endif
#if FABLE_SLOT_FIRST <= 14 && 14 <= FABLE_SLOT_LAST
    virtual EScriptAIPriority GetCurrentScriptPriority() const;  // slot 14  0x004AAAA0
#endif
#if FABLE_SLOT_FIRST <= 15 && 15 <= FABLE_SLOT_LAST
    virtual bool IsSneaking() const;  // slot 15  0x004AAAB0
#endif
#if FABLE_SLOT_FIRST <= 16 && 16 <= FABLE_SLOT_LAST
    virtual bool IsAwareOfHero() const;  // slot 16  0x004AAAC0
#endif
#if FABLE_SLOT_FIRST <= 17 && 17 <= FABLE_SLOT_LAST
    virtual bool MsgIsTriggeredBy(const CCharString&) const;  // slot 17  0x004AAAD0
#endif
#if FABLE_SLOT_FIRST <= 18 && 18 <= FABLE_SLOT_LAST
    virtual bool MsgIsKilledBy(const CCharString&) const;  // slot 18  0x004AAAF0
#endif
#if FABLE_SLOT_FIRST <= 19 && 19 <= FABLE_SLOT_LAST
    virtual CScriptThing MsgWhoKilledMe() const;  // slot 19  0x004ABE60
#endif
#if FABLE_SLOT_FIRST <= 20 && 20 <= FABLE_SLOT_LAST
    virtual bool MsgIsUsedBy(const CCharString&) const;  // slot 20  0x004AAB10
#endif
#if FABLE_SLOT_FIRST <= 21 && 21 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitBy(const CCharString&) const;  // slot 21  0x004AAB30
#endif
#if FABLE_SLOT_FIRST <= 22 && 22 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByWithFlourish(const CCharString&) const;  // slot 22  0x004AAB50
#endif
#if FABLE_SLOT_FIRST <= 23 && 23 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByWithDecapitate(const CCharString&) const;  // slot 23  0x004AAB70
#endif
#if FABLE_SLOT_FIRST <= 24 && 24 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const;  // slot 24  0x004AAB90
#endif
#if FABLE_SLOT_FIRST <= 25 && 25 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const;  // slot 25  0x004AABB0
#endif
#if FABLE_SLOT_FIRST <= 26 && 26 <= FABLE_SLOT_LAST
    virtual CScriptThing MsgWhoHitMe() const;  // slot 26  0x004ABEC0
#endif
#if FABLE_SLOT_FIRST <= 27 && 27 <= FABLE_SLOT_LAST
    virtual bool MsgIsTalkedToBy(const CCharString&) const;  // slot 27  0x004AABD0
#endif
#if FABLE_SLOT_FIRST <= 28 && 28 <= FABLE_SLOT_LAST
    virtual CScriptThing MsgWhoTalkedToMe() const;  // slot 28  0x004ABF00
#endif
#if FABLE_SLOT_FIRST <= 29 && 29 <= FABLE_SLOT_LAST
    virtual bool MsgExpressionPerformedTo(CCharString&) const;  // slot 29  0x004AABF0
#endif
#if FABLE_SLOT_FIRST <= 30 && 30 <= FABLE_SLOT_LAST
    virtual CScriptThing MsgWhoExpressedToMe() const;  // slot 30  0x004ABF40
#endif
#if FABLE_SLOT_FIRST <= 31 && 31 <= FABLE_SLOT_LAST
    virtual long MsgHowLongWasExpressionPerformed() const;  // slot 31  0x004AAC10
#endif
#if FABLE_SLOT_FIRST <= 32 && 32 <= FABLE_SLOT_LAST
    virtual bool MsgIsKnockedOutBy(const CCharString&) const;  // slot 32  0x004AAC20
#endif
#if FABLE_SLOT_FIRST <= 33 && 33 <= FABLE_SLOT_LAST
    virtual CScriptThing MsgWhoKnockedMeOut() const;  // slot 33  0x004ABF80
#endif
#if FABLE_SLOT_FIRST <= 34 && 34 <= FABLE_SLOT_LAST
    virtual bool MsgReceivedMoney(long&) const;  // slot 34  0x004AAC40
#endif
#if FABLE_SLOT_FIRST <= 35 && 35 <= FABLE_SLOT_LAST
    virtual bool MsgIsPresentedWithItem(CCharString&) const;  // slot 35  0x004AAC60
#endif
#if FABLE_SLOT_FIRST <= 36 && 36 <= FABLE_SLOT_LAST
    virtual bool MsgReceivedInventoryItem() const;  // slot 36  0x004AAC80
#endif
#if FABLE_SLOT_FIRST <= 37 && 37 <= FABLE_SLOT_LAST
    virtual bool MsgPerformedSpecialAbility(EHeroAbility) const;  // slot 37  0x004AACA0
#endif
#if FABLE_SLOT_FIRST <= 38 && 38 <= FABLE_SLOT_LAST
    virtual bool MsgPerformedAnySpecialAbility() const;  // slot 38  0x004AACC0
#endif
#if FABLE_SLOT_FIRST <= 39 && 39 <= FABLE_SLOT_LAST
    virtual bool MsgPerformedAnyAggressiveSpecialAbility() const;  // slot 39  0x004AACE0
#endif
#if FABLE_SLOT_FIRST <= 40 && 40 <= FABLE_SLOT_LAST
    virtual bool MsgPerformedAnyNonAggressiveSpecialAbility() const;  // slot 40  0x004AAD00
#endif
#if FABLE_SLOT_FIRST <= 41 && 41 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString&) const;  // slot 41  0x004AAD20
#endif
#if FABLE_SLOT_FIRST <= 42 && 42 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const;  // slot 42  0x004AAD40
#endif
#if FABLE_SLOT_FIRST <= 43 && 43 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const;  // slot 43  0x004AAD60
#endif
#if FABLE_SLOT_FIRST <= 44 && 44 <= FABLE_SLOT_LAST
    virtual bool MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const;  // slot 44  0x004AAD80
#endif
#if FABLE_SLOT_FIRST <= 45 && 45 <= FABLE_SLOT_LAST
    virtual bool MsgOpenedChest() const;  // slot 45  0x004AADA0
#endif
#if FABLE_SLOT_FIRST <= 46 && 46 <= FABLE_SLOT_LAST
    virtual bool MsgHitEnemyWithMeleeWeapon() const;  // slot 46  0x004AADC0
#endif
#if FABLE_SLOT_FIRST <= 47 && 47 <= FABLE_SLOT_LAST
    virtual bool MsgHitFriendWithMeleeWeapon() const;  // slot 47  0x004AADE0
#endif
#if FABLE_SLOT_FIRST <= 48 && 48 <= FABLE_SLOT_LAST
    virtual bool MsgHitEnemyWithRangedWeapon() const;  // slot 48  0x004AAE00
#endif
#if FABLE_SLOT_FIRST <= 49 && 49 <= FABLE_SLOT_LAST
    virtual bool MsgHitFriendWithRangedWeapon() const;  // slot 49  0x004AAE20
#endif
#if FABLE_SLOT_FIRST <= 50 && 50 <= FABLE_SLOT_LAST
    virtual bool MsgHitEnemyWithBareHands() const;  // slot 50  0x004AAE40
#endif
#if FABLE_SLOT_FIRST <= 51 && 51 <= FABLE_SLOT_LAST
    virtual bool MsgHitFriendWithBareHands() const;  // slot 51  0x004AAE60
#endif
#if FABLE_SLOT_FIRST <= 52 && 52 <= FABLE_SLOT_LAST
    virtual bool MsgAttackedWithMeleeWeaponWithoutHittingAnything() const;  // slot 52  0x004AAE80
#endif
#if FABLE_SLOT_FIRST <= 53 && 53 <= FABLE_SLOT_LAST
    virtual bool MsgAttackedWithBareHandsWithoutHittingAnything() const;  // slot 53  0x004AAEA0
#endif
#if FABLE_SLOT_FIRST <= 54 && 54 <= FABLE_SLOT_LAST
    virtual bool MsgTalkedToAnyone() const;  // slot 54  0x004AAEC0
#endif
#if FABLE_SLOT_FIRST <= 55 && 55 <= FABLE_SLOT_LAST
    virtual bool MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const;  // slot 55  0x004AAEE0
#endif
#if FABLE_SLOT_FIRST <= 56 && 56 <= FABLE_SLOT_LAST
    virtual bool MsgPerformedFlourish() const;  // slot 56  0x004AAF00
#endif
#if FABLE_SLOT_FIRST <= 57 && 57 <= FABLE_SLOT_LAST
    virtual bool MsgPerformedSuccessfulFlourish() const;  // slot 57  0x004AAF20
#endif
#if FABLE_SLOT_FIRST <= 58 && 58 <= FABLE_SLOT_LAST
    virtual bool MsgOnMoralityChanged(long&) const;  // slot 58  0x004AAF40
#endif
#if FABLE_SLOT_FIRST <= 59 && 59 <= FABLE_SLOT_LAST
    virtual bool MsgOnCutSceneAnimEvent(CCharString&) const;  // slot 59  0x004AAF60
#endif
#if FABLE_SLOT_FIRST <= 60 && 60 <= FABLE_SLOT_LAST
    virtual bool MsgIsKicked() const;  // slot 60  0x004AAF80
#endif
#if FABLE_SLOT_FIRST <= 61 && 61 <= FABLE_SLOT_LAST
    virtual bool IsUnconscious() const;  // slot 61  0x004AAFA0
#endif
#if FABLE_SLOT_FIRST <= 62 && 62 <= FABLE_SLOT_LAST
    virtual bool IsUsable() const;  // slot 62  0x004AAFC0
#endif
#if FABLE_SLOT_FIRST <= 63 && 63 <= FABLE_SLOT_LAST
    virtual bool IsBeingCarriedBy(const CCharString&) const;  // slot 63  0x004AAFE0
#endif
#if FABLE_SLOT_FIRST <= 64 && 64 <= FABLE_SLOT_LAST
    virtual bool IsOpenDoor() const;  // slot 64  0x004AB000
#endif
#if FABLE_SLOT_FIRST <= 65 && 65 <= FABLE_SLOT_LAST
    virtual bool IsSummonedCreature() const;  // slot 65  0x004AB020
#endif
#if FABLE_SLOT_FIRST <= 66 && 66 <= FABLE_SLOT_LAST
    virtual void SetAsUsable(bool);  // slot 66  0x004AB040
#endif
#if FABLE_SLOT_FIRST <= 67 && 67 <= FABLE_SLOT_LAST
    virtual void SetFriendsWithEverythingFlag(bool);  // slot 67  0x004AB060
#endif
#if FABLE_SLOT_FIRST <= 68 && 68 <= FABLE_SLOT_LAST
    virtual bool GetActivationTriggerStatus() const;  // slot 68  0x004AB080
#endif
#if FABLE_SLOT_FIRST <= 69 && 69 <= FABLE_SLOT_LAST
    virtual void SetActivationTriggerStatus(bool);  // slot 69  0x004AB0A0
#endif
#if FABLE_SLOT_FIRST <= 70 && 70 <= FABLE_SLOT_LAST
    virtual void SetToKillOnLevelUnload(bool);  // slot 70  0x004AB0C0
#endif
#if FABLE_SLOT_FIRST <= 71 && 71 <= FABLE_SLOT_LAST
    virtual void UpdateThingAttachment();  // slot 71  0x004AB0E0
#endif
#if FABLE_SLOT_FIRST <= 72 && 72 <= FABLE_SLOT_LAST
    virtual void IncrementScriptCounter();  // slot 72  0x004AB0F0
#endif
#if FABLE_SLOT_FIRST <= 73 && 73 <= FABLE_SLOT_LAST
    virtual void DecrementScriptCounter();  // slot 73  0x004AB100
#endif
#if FABLE_SLOT_FIRST <= 74 && 74 <= FABLE_SLOT_LAST
    virtual long GetScriptCounter();  // slot 74  0x004AB110
#endif
#if FABLE_SLOT_FIRST <= 75 && 75 <= FABLE_SLOT_LAST
    virtual bool IsAlive() const;  // slot 75  0x004AB130
#endif
#if FABLE_SLOT_FIRST <= 76 && 76 <= FABLE_SLOT_LAST
    virtual bool IsDead() const;  // slot 76  0x004AA890
#endif
#if FABLE_SLOT_FIRST <= 77 && 77 <= FABLE_SLOT_LAST
    virtual bool IsNull() const;  // slot 77  0x004AB150
#endif
#if FABLE_SLOT_FIRST <= 78 && 78 <= FABLE_SLOT_LAST
    protected: virtual bool IsEqualTo(const CScriptThing&) const; public:  // slot 78  0x004AA8A0
#endif
#undef FABLE_SLOT_FIRST
#undef FABLE_SLOT_LAST
