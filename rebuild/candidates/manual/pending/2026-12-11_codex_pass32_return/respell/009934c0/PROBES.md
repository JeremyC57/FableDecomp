# Registered sound bank companion

The Anniversary 360 lib_sound_manager_base.cpp nested class and long-key CVectorMap instantiations are documented in the shared CASoundManager.h. Retail RegisterSoundBank and RegisterAtmosSoundBank create, copy and destroy the 32-byte nested value at pair+4. The typed STLport 4.6 algorithm and its dependencies in RESOLVED.tsv reproduce the complete specialization.

The complete VC7.1 RTM 387-byte body matches retail after physical operand replay. RESOLVED.tsv lists its 13 operands. COMDATS.tsv records every selectable external code copy. Both the standalone and selected-object /Od fixtures passed.
