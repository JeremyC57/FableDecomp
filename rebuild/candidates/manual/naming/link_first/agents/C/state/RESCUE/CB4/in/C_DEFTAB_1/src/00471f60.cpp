// COpinionDeedReactionDef::COpinionDeedReactionDef(const COpinionDeedReactionDef& other) -- copy constructor: def base, own vtable, the attitude list, the animation name word and the dialogue tag
// Leaf: ??0COpinionDeedReactionDef@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471F60, 51 bytes.
// Name: Ego_r.pdb 0x0047C9D4, FableWin.pdb 0x01A2D2CC. It stores the class table 0x012361DC (RTTI name COpinionDeedReactionDef).
// Class: engine/COpinionDeedReactionDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/COpinionDeedReactionDef.h"
#pragma optimize("s", on)

COpinionDeedReactionDef::COpinionDeedReactionDef(const COpinionDeedReactionDef& other)
    : CParentDefClassBase(other),
      Attitudes(other.Attitudes),
      Animation(other.Animation),
      DialogueTag(other.DialogueTag)
{
}
