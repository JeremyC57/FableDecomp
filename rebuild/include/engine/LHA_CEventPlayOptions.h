#ifndef FABLE_ENGINE_LHA_CEVENTPLAYOPTIONS_H
#define FABLE_ENGINE_LHA_CEVENTPLAYOPTIONS_H
// Retail opt-in (Codex pass 17): original Ego_r LHA class records, exact member types and offsets.
namespace LHA {
class CVector {public:float X,Y,Z;CVector():X(0),Y(0),Z(0){}};
class CResourceOptions {public:
 float Gain,Pitch,PitchVar,MinDist,MaxDist;
 unsigned int Priority;int LoopCount;unsigned short GainSendFaders,PitchSendFaders;unsigned int Group;bool Interruptable;float Probability;
 CResourceOptions():Gain(1),Pitch(1),PitchVar(0),MinDist(1),MaxDist(20),Priority(1),LoopCount(0),GainSendFaders(0),PitchSendFaders(0),Group(0),Interruptable(true),Probability(1){}
};
class CEventPlayOptions {public:
 unsigned int EmitterId,UserData;float Gain,Pitch;bool Is3D;CVector Pos;float Pan;bool HeadRelative;
 unsigned short WhichParams,WhichCallbacks,WhichGainSendFaders,WhichPitchSendFaders;
 CResourceOptions Params;
 CEventPlayOptions();
#ifdef FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_SENDFADERS
 // Names and parameter types: type records of Ego_r.pdb, Ego_d.pdb and FableWin.pdb (the class's method list; no PDB has a symbol for them).
 void OverrideGainFaderSend(unsigned int index,bool set);  // 0x00C0A8A0 (WhichGainSendFaders +0x2a / Params.GainSendFaders +0x4c)
 void OverridePitchFaderSend(unsigned int index,bool set); // 0x00C0A8C0 (WhichPitchSendFaders +0x2c / Params.PitchSendFaders +0x4e)
#endif
#ifdef FABLE_RETAIL_LHA_CEVENTPLAYOPTIONS_PARAMSETTERS
 // Opt-in (row 0x00AABF60 CSoundEmitterLH::PlaySample): two of the out-of-line parameter setters; each stores one member of Params and sets its bit
 // in WhichParams. Names and parameter types as above. Declarations only.
 void OverrideLoopCount(int loopCount);                    // 0x00C0A860 (bit 0x20, Params.LoopCount +0x48)
 void OverrideInterruptable(bool interruptable);           // 0x00C0A880 (bit 0x80, Params.Interruptable +0x54)
#endif
};
}
#endif
