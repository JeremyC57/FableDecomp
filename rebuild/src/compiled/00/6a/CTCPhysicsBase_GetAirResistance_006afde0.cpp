// CTCPhysicsBase::GetAirResistance() -- returns the float at +0x34 of the object at +0x38
// Leaf: ?GetAirResistance@CTCPhysicsBase@@QBEMXZ
// Name fix (NF513, HP16 NAME_FIXES): public const, ?GetAirResistance@CTCPhysicsBase@@QBEMXZ in Ego_r.pdb and FableWin.pdb (was QAE).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006AFDE0, oracle length 7 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax, dword ptr [ecx + 0x38] ; fld dword ptr [eax + 0x34] ; ret 
// Tiny-body shape `GetFloatThrough` synthesised from the instruction pattern (the class comes from the
// vtable-slot/manifest label when it is a plain class name, else the method is landed under a
// descriptive placeholder); member names are descriptive. 
struct CTarget {
    unsigned char _pad[0x34];
    float m_value;                         // +0x34
};

class CTCPhysicsBase { public:
    unsigned char _pad[0x38];
    CTarget* m_object;                     // +0x38
    float GetAirResistance() const;
};

float CTCPhysicsBase::GetAirResistance() const
{
    return m_object->m_value;
}