#ifndef FABLE_ENGINE_CEXPLOSIONRING_H
#define FABLE_ENGINE_CEXPLOSIONRING_H
#ifdef FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
class CExplosionRing {
public:
 float RingRadius;
 long NumExplosions;
 float AngleOffset,SecondsBeforeSpawnNewRing;
#ifdef FABLE_RETAIL_CEXPLOSIONRING_BINARY_ONE
 // Opt-in (rows 0x004EB1A8, 0x004EB219, 0x004EB2B8), no layout change: Ego_r.pdb / FableWin.pdb ?TransferBinaryIn@CExplosionRing@@QAEXAAVCMemoryDataInputStream@@@Z
 // (0x004EB2B8) and ?TransferBinaryOut@CExplosionRing@@QAEXAAVCDataOutputStream@@@Z (0x004EB1D9); the constructor is inline in Fable.exe (0x004EB219).
 CExplosionRing() : RingRadius(1.0f), NumExplosions(1), AngleOffset(0.0f), SecondsBeforeSpawnNewRing(1.0f) {}
 void TransferBinaryIn(class CMemoryDataInputStream& stream);
 void TransferBinaryOut(class CDataOutputStream& stream);
#endif
};
#endif
#endif
