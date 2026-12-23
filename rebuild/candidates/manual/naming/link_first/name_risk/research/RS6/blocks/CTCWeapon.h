// engine/CTCWeapon.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CTCWeapon
#ifdef FABLE_RETAIL_CTCWEAPON_GETANIMATIONSPEEDVALUE_DECL
public:
    float GetAnimationSpeedValue() const;
#endif
// class CTCWeapon
#ifdef FABLE_RETAIL_CTCWEAPON_GETSHEATHEANIM_DECL
public:
    CCharString const& GetSheatheAnim() const;
#endif
// class CTCWeapon
#ifdef FABLE_RETAIL_CTCWEAPON_GETUNSHEATHEANIM_DECL
public:
    CCharString const& GetUnsheatheAnim() const;
#endif
// class CTCWeapon
#ifdef FABLE_RETAIL_CTCWEAPON_GETWEAPONCLASS_DECL
public:
    EWeaponClass GetWeaponClass() const;
#endif
// class CTCWeapon
#ifdef FABLE_RETAIL_CTCWEAPON_ISCAPABLEOFSTEALTHATTACKBY_DECL
public:
    bool IsCapableOfStealthAttackBy(CThing const&) const;
#endif
