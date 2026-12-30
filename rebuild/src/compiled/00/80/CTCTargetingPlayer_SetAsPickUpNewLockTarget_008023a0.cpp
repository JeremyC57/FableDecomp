// SetAsPickUpNewLockTarget @ 008023a0
// Leaf: ?SetAsPickUpNewLockTarget@CTCTargetingPlayer@@QAEXXZ
class CTCTargetingPlayer { public: void SetAsPickUpNewLockTarget();
    char pad[0x3c];
    unsigned char f3c;   // +0x3c
    char pad2[3];        // align to +0x40
    unsigned int f40;    // +0x40
    unsigned int f44;    // +0x44
};

class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870 ?GetFrame@CWorld@@SIJXZ

void CTCTargetingPlayer::SetAsPickUpNewLockTarget()
{
    f3c = 1;
    f40 = 0;
    f44 = ((unsigned int)CWorld::GetFrame());
}