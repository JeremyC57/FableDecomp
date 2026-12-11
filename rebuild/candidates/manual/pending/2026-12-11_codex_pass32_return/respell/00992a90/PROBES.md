# Registered sound bank companion

The Anniversary 360 lib_sound_manager_base.cpp nested class and long-key CVectorMap instantiations are documented in the shared CASoundManager.h. Retail RegisterSoundBank and RegisterAtmosSoundBank create, copy and destroy the 32-byte nested value at pair+4. The typed STLport 4.6 algorithm and its dependencies in RESOLVED.tsv reproduce the complete specialization.

The complete VC7.1 RTM 78-byte body matches retail after physical operand replay. RESOLVED.tsv lists its 4 operands. COMDATS.tsv records every selectable external code copy. Both the standalone and selected-object /Od fixtures passed.

The four-byte key marker is descriptive and preserved from the previously landed source. The two 78-byte bodies disassemble to the same instructions with the same resolved callees. The retail executable contains neither a direct call or tail jump nor an absolute pointer to either function. The available evidence cannot identify the key type of either copy. The second element of both pairs is the original registered-bank record.
