// CTCOnHeroPush::IsAngry() const -- the hero has pushed the creature further than the anger distance
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BBA50, length 25 bytes.
// Globals: the anger distance float @ 0x01383744.
// PDB CTCOnHeroPush: DistPushed +0x0c, PushDir +0x10, FrameSincePushed +0x1c.
// Shape: `fcomp ; test ah,41h ; jne` = `!(DistPushed <= limit)`; `mov eax,1` / `xor eax,eax` is VC7.1's materialised compare result.
// Leaf: ?IsAngry@CTCOnHeroPush@@QBE_NXZ
// NF542 (2026-11-30; item 2, F539-4): the self ?IsAngry@CTCOnHeroPush@@QBEJXZ respelled to Ego_r.pdb / FableWin.pdb
//   ?IsAngry@CTCOnHeroPush@@QBE_NXZ (bool return; the table binds it here, witness 0x0092B800). Body form: `return DistPushed > limit;`
//   compiles to the same `mov eax,1` / `xor eax,eax` bytes; the if / return-true form gives `mov al,1` (22 B, NF537's probe).
//   engine/CTCOnHeroPush.h does not declare IsAngry (NF533-1).
extern float g_angryPushDistance;                   // 0x01383744

struct CTCBase_007bba50 {
    virtual void v00();
    unsigned char _pad04[8];
};

class CTCOnHeroPush : public CTCBase_007bba50 { public:
    float DistPushed;                               // +0x0c
    float PushDir[3];                               // +0x10
    long  FrameSincePushed;                         // +0x1c
    bool IsAngry() const;
};

bool CTCOnHeroPush::IsAngry() const
{
    return DistPushed > g_angryPushDistance;
}