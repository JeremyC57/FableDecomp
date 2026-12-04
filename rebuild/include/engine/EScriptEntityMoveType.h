#ifndef FABLE_ENGINE_ESCRIPTENTITYMOVETYPE_H
#define FABLE_ENGINE_ESCRIPTENTITYMOVETYPE_H
// Original enumeration: identical Ego_r and FableWin TPI values; native 00903f30 selects 3,5,1.
// Ego_r LF_ENUM 0x2BA4 and FableWin LF_ENUM 0x2419 use T_INT4 (0x74).
// Script movement values cross a 32-bit signed ABI, including unnamed inputs.
enum EScriptEntityMoveType
#if __cplusplus >= 201103L || (defined(_MSC_VER) && _MSC_VER >= 1700)
    : int
#endif
{
    ENTITY_MOVE_WALK = 0,
    ENTITY_MOVE_RUN = 1,
    ENTITY_MOVE_SNEAK = 2
};
#endif
