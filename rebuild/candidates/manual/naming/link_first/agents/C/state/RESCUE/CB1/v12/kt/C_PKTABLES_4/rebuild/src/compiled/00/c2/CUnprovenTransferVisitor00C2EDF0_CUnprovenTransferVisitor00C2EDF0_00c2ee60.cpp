// CEventRecordWriter::CEventRecordWriter(PKSerialiseCParser* archive) -- a visitor that writes the event records of a bank
// Leaf: ??0CEventRecordWriter@@QAE@PAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EE60; stores the class table 0x012B498C. Called by CRecordList<CEventRecord>::Transfer 0x00C2FC70.
// Identity: descriptive; this part of libpk has no PDB and no RTTI.
// Naming (kit C_BANKREC_1): the self was ??0CUnprovenTransferVisitor_00C2EDF0@@QAE@PAVPKSerialiseCParser@@@Z.
#include "libpk/CBankRecordVisitors.h"

CEventRecordWriter::CEventRecordWriter(PKSerialiseCParser* archive)
    : Archive(archive), Failures(0)
{
}
