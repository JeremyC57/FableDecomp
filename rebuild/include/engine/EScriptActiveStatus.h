#ifndef FABLE_ENGINE_ESCRIPTACTIVESTATUS_H
#define FABLE_ENGINE_ESCRIPTACTIVESTATUS_H

// Original script-status values from the PDB type records.
enum EScriptActiveStatus
{
    ESAS_UNSTARTED = 0,
    ESAS_UNDERWAY = 1,
    ESAS_SUCCEEDED = 2,
    ESAS_FAILED = 3,
    ESAS_ABANDONED = 4,
    ESAS_IGNORED = 5
};

#endif
