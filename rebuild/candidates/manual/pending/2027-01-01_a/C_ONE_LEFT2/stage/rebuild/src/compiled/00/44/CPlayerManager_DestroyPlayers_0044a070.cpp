// Leaf: ?DestroyPlayers@CPlayerManager@@AAEXXZ
// CPlayerManager::DestroyPlayers() -- uninitialise player 0..n-1 (each looked up by number, the neutral player standing in for a missing one), delete every player, empty the player vector and reset the neutral/main player numbers
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044A070, length 202 bytes (+ int3 padding), plain `ret`.
// Identity: Ego_r.pdb `?DestroyPlayers@CPlayerManager@@AAEXXZ`.
// Callees: CPlayer::Uninitialise 0x00487AF0, the player's virtual scalar deleting destructor (slot 0, `push 1`),
// memmove 0x00BFEAE6 (STLport __copy_trivial inside vector::erase), the player-number global 0x013760B0.
// Layout: Players +0x0C (retail STLport vector<CPlayer*>, 12 bytes), PlayerNeutral +0x18, MainPlayer +0x1C
// (engine/CPlayerManager.h); CPlayer::Number +0x28 (engine/CPlayer.h).
// Shape: GetPlayer(long) (0x004498C0 out of line) is inlined: a signed indexed search over a count taken once, walking
// a pointer beside the index, the hit re-indexed from the first element, the miss falling back to Players[PlayerNeutral]. Both outer loops
// use unsigned indices against a size() re-derived after every call. clear() is the STLport `erase(begin(), end())`
// whose trivial pointer copy is `last == first ? result : memmove(result, first, n) + n`. The two number resets
// re-read the global (it may alias the first store).
// Option S thin row: the unit is the row of GetPlayer 0x004498C0, which this function expands; DestroyPlayers stands there.
#include "../src/compiled/00/44/CPlayerManager_GetPlayer_004498c0.cpp"
