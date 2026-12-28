A=("float sqr_radius = (position - Center).GetSquaredMagnitude();\n            if (sqr_radius > max_sqr_radius)","float sqr_radius = (points[c_point] - Center).GetSquaredMagnitude();\n            if (sqr_radius > max_sqr_radius)")
D=("0.75f","0.75")
X=("#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ\n","")
V={'d':[D],'x':[X],'dx':[D,X],'dxa':[D,X,A],'nof':[D,X,("return GFRoot","return GFRoot")] if 0 else [D,("C3DVector best_center = Center;","C3DVector best_center;\n    best_center.X = Center.X; best_center.Y = Center.Y; best_center.Z = Center.Z;")]}
