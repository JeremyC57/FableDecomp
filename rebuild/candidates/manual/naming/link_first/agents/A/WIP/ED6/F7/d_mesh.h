extern "C" void __fastcall RowMeshEnded(void** self) { row_object::GiveBack(self + 2); RowBaseEnded(self); }   // C3DMeshObject::~C3DMeshObject 0x004C3200
#pragma comment(linker, "/alternatename:??1C3DMeshObject@@UAE@XZ=@RowMeshEnded@4")
