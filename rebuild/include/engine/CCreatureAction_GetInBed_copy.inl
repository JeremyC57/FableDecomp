CCreatureAction_GetInBed::CCreatureAction_GetInBed(const CCreatureAction_GetInBed& other)
    : CCreatureActionBase(other),
      PBed(other.PBed),
      AnimGroup(other.AnimGroup),
      SleepAnimName(other.SleepAnimName),
      BedGetInAnim(other.BedGetInAnim),
      BedSleepAnim(other.BedSleepAnim)
{
}
CCreatureActionBase* CCreatureAction_GetInBed::Clone() const { return new CCreatureAction_GetInBed(*this); }