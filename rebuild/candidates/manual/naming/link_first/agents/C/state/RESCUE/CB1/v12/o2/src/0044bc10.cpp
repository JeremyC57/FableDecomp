// CPlayer::CPlayer() -- the default constructor: the compiler makes it, every member starts empty
// Leaf: ??0CPlayer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044BC10, 533 bytes. Its one call stands at 0x0044A1D0. Class table: 0x01231CC4 (RTTI .?AVCPlayer@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb; Ego_r.pdb and FableWin.pdb list the constructor in player_manager.obj.
// Callees: CInitBaseClass::CInitBaseClass 0x0099A310, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, malloc 0x00BFEA0E (the list's sentinel node).
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYER_LIFETIME
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_PLAYER_MODES_LIST
#define FABLE_RETAIL_CCAMERA
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR             // the default constructor of CCamera
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CPlayer.h"

namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 write the constructor
struct Two { CPlayer First[2]; };
void MakeTwo() { new Two; }
}
