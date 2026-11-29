// CTCHeroExperience::OnSerialise(CPersistContext&, bool) -- persists the experience counters and the per-stat vectors, sizes the vectors and refreshes the abilities after a load
// Leaf: ?OnSerialise@CTCHeroExperience@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D8E30, 221 bytes, `ret 8` (vtable slot 1, catalogued "vfunc_1").
// Callees: CPersistContext::Transfer(const char*, long&, const long&) @ 0x00410BE0 (x3), CPersistContext::
//          TransferVector<unsigned long>(const char*, vector*) @ 0x005815D6 (x2), std::vector<long>::resize(n,
//          const long&) @ 0x004428F0 (x2), CTCHeroExperience::UpdateAbilitiesForAllStats(bool) @ 0x006D8AD0.
// Shape: the three `0` defaults share one zero register (ebx) and land in the `push ecx` word and then the dead
// `context` slot; each vector is resized only when its size differs (3 stats, 10 trainable stats; the size
// test folds to `and eax,-4 ; cmp eax,N*4`), the resize value a `0` temporary in the same dead slot. The
// abilities are refreshed unless the context is saving (Mode +0x18 is 1 or 3).
// Layout: retail CTCHeroExperience keeps 12-byte vectors (engine/CTCHeroExperience.h carries the 16-byte PDB
// containers): FishingLevel +0x0C, TotalExperiencePoints +0x10, ExperiencePointsAvailableToSpend +0x14,
// StatExperiencePoints +0x18, TrainableStatLevels +0x24 (PDB +0x28).
class CThing;

namespace std {                                       // STLport 4.6 vector<long> (12 bytes: start, finish, end of storage)
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    unsigned int size() const { return _M_finish - _M_start; }
    void resize(unsigned int __new_size, const _Tp& __x);   // 0x004428F0
};
}

class CPersistContext { public:
    unsigned char _pad00[0x18];
    long Mode;                                          // +0x18
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // 0x00410BE0 <long>
    template <class T> void TransferVector(const char* name, std::vector<T, std::allocator<T> >& value);   // 0x005815D6 <long> (Ego_r / FableWin ??$TransferVector@J@)
};

class CTCHeroExperience { public:
    virtual void v00();
    CThing*       ParentThing;                          // +0x04 CTCBase
    unsigned char _pad08[4];                            // +0x08 CTCBase flags
    long          FishingLevel;                         // +0x0C
    long          TotalExperiencePoints;                // +0x10
    long          ExperiencePointsAvailableToSpend;     // +0x14
    std::vector<long> StatExperiencePoints;             // +0x18
    std::vector<long> TrainableStatLevels;              // +0x24 (PDB +0x28)

    private:
    void UpdateAbilitiesForAllStats(bool notify);
    public:
       // 0x006D8AD0
    protected:
    virtual void OnSerialise(CPersistContext& context, bool);
    public:
};

void CTCHeroExperience::OnSerialise(CPersistContext& context, bool)
{
    context.Transfer<long>("FishingLevel", FishingLevel, 0);
    context.Transfer<long>("TotalExperiencePoints", TotalExperiencePoints, 0);
    context.Transfer<long>("ExperiencePointsAvailableToSpend", ExperiencePointsAvailableToSpend, 0);
    context.TransferVector("StatExperiencePoints", StatExperiencePoints);
    context.TransferVector("TrainableStatLevels", TrainableStatLevels);
    if (StatExperiencePoints.size() != 3)
        StatExperiencePoints.resize(3, 0);
    if (TrainableStatLevels.size() != 10)
        TrainableStatLevels.resize(10, 0);
    if (!context.IsSaving())
        UpdateAbilitiesForAllStats(true);
}