// Leaf: ?Copy@CCombatAbilityGetHitCounterAttackDef@@UAEXPBVCDefClassBase@@@Z
class CDefClassBase { public:
    virtual void v00();                                   // the def vptr (+0); N3 S1_LV1
    unsigned char _b[0x24];
    CDefClassBase& operator=(const CDefClassBase& other);   // 0x00431F10
};
struct CMemberDef {
    unsigned char _m[0x20];
    void Copy(CMemberDef* other);
};
class CCombatAbilityGetHitCounterAttackDef : public CDefClassBase { public:
    CMemberDef m_member; // at +0x28
    unsigned char _tail[0x48 - 0x28 - 0x20];
    virtual void Copy(const CDefClassBase* other);
};

// Naming (N3 S1_LV1): the RTTI slot self ?Copy@CCombatAbilityGetHitCounterAttackDef@@UAEXPBVCDefClassBase@@@Z (one PDB: FableWin).
void CCombatAbilityGetHitCounterAttackDef::Copy(const CDefClassBase* other)
{
    CDefClassBase::operator=(*other);
    this->m_member.Copy(&((CCombatAbilityGetHitCounterAttackDef*)other)->m_member);
}