// NUISystem::CParticleEffect: class body of headers/NUISystem_CParticleEffect.h (complete header there)
class CParticleEffect : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CParticleEffect();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual void Initialise();
    virtual void ChangeState(unsigned long);
    virtual void Update(float);

public:
    CParticleEffect(long);
    CParticleEffect(const CParticleEffect&);
    void GetDataFromDef();                                          // 0x00543FA0
protected:
    CParticleEmitter* PHandle;                                      // +0x15c
    unsigned long EffectIndex;                                      // +0x160
};
