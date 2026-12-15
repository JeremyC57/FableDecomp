// CAmbientEmitter::Initialize() -- take an input snapshot from the cursor's input source, then hand the pointer turn (GetVolume) and the snapshot's pressed state for 0 to the renderer object at the end of the cursor's owner chain
// Leaf: ?Initialize@CAmbientEmitter@@QAEXXZ
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C203A0 ??0CMessageListOwner_00c203a0@@QAE@XZ (was ??0CSnapshotPartA@@QAE@XZ); 0x00C20390 ??0SEventRecord@@QAE@XZ (was ??0CSnapshotPartB@@QAE@XZ); 0x00C0B420 ?Apply@CTarget@@QAEXMG@Z (was ?Render@CCursorRenderer@@QAEXMG@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44AB0, 134 bytes (`ret`).
// Callees: the snapshot's two out-of-line part ctors @ 0x00C203A0 (0x1c bytes) / 0x00C20390 (0x10 bytes) (catalog labels
// "CAtmosProcess" / "CNavigationLayer" are propagated), the definition's CAmbientDef::ApplyTo(out, false, false) @ 0x00C383D0
// (returns `out`, `ret 0Ch`), the snapshot's GetPressed(long) @ 0x00C27BC0, CAmbientEmitter::GetVolume @ 0x00C44A90
// (float), the renderer call (float, long) @ 0x00C0B420.
// Names are descriptive (no PDB layout for this CAmbientEmitter). GetPressed returns a 16-bit mask (`or ax,word ptr [esi+4]`):
// declared `long` the pushed result let `mov ecx,esi` sink below the push.
// Shape: one 0x50-byte frame record with an inline ctor (the two part ctors plus integer zero stores sharing edi and
// two 1.0f immediates; the stores after the second part ctor sink below the next call's pushes); the renderer call's
// arguments evaluate right to left (GetPressed, then GetVolume) and the owner chain is fetched last.
#include "libpk/CPKVoiceParams.h"   // CAmbientDef::ApplyTo (0x00C383D0) takes the voice record
struct CMessageListOwner_00c203a0 {                     // 0x1c bytes
    unsigned char _body[0x1c];
    CMessageListOwner_00c203a0();                       // 0x00C203A0
};
struct SEventRecord {                     // 0x10 bytes
    long          a;
    long          b;
    long          c;
    unsigned char d;
    SEventRecord();                       // 0x00C20390
};
struct SInputSnapshot {                     // 0x50 bytes
    CMessageListOwner_00c203a0 m_partA;                 // +0x00
    long           m_1c;                    // +0x1c
    long           m_20;                    // +0x20
    float          m_scaleX;                // +0x24
    float          m_scaleY;                // +0x28
    long           m_2c;                    // +0x2c
    SEventRecord m_partB;                 // +0x30
    long           m_40;                    // +0x40
    short          m_44;                    // +0x44
    long           m_48;                    // +0x48
    long           m_4c;                    // +0x4c
    SInputSnapshot()
        : m_1c(0), m_20(0), m_scaleX(1.0f), m_scaleY(1.0f), m_2c(0), m_40(0), m_44(0), m_48(0), m_4c(0)
    {
    }
    unsigned short GetPressed(long index);  // 0x00C27BC0 (returns the 16-bit pressed mask in ax)
};

// The 0x50-byte snapshot is the libpk voice record CPKVoiceParams (0x00C383D0 fills it); this row still models its layout locally.
struct CAmbientDef {
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);   // 0x00C383D0 (descriptive, pass 33 kit g65)
};
struct CTarget {
    void Apply(float turn, unsigned short pressed);  // 0x00C0B420
};
struct CChain3 { unsigned char _pad[0x34]; CTarget* m_pRenderer; };   // renderer at +0x34
struct CChain2 { unsigned char _pad[4]; CChain3* m_p; };                       // +0x04
struct CChain1 { CChain2* m_p; };
struct CChain0 { CChain1* m_p; };
struct COwner  { CChain0* m_p; };

struct CAmbientEmitter {
    COwner*       m_pOwner;                 // +0x00
    CAmbientDef*  Definition;               // +0x04
    float GetVolume() const;                // 0x00C44A90 ?GetVolume@CAmbientEmitter@@QBEMXZ (chunk 687, descriptive; naming wave 20: `this` is the libpk ambient emitter, the member name Initialize stays descriptive)
    void Initialize();
};

void CAmbientEmitter::Initialize()
{
    SInputSnapshot snapshot;
    Definition->ApplyTo(reinterpret_cast<CPKVoiceParams&>(snapshot), false, false);
    m_pOwner->m_p->m_p->m_p->m_p->m_pRenderer->Apply(GetVolume(), snapshot.GetPressed(0));
}