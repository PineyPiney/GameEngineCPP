#include "GLSLType.h"

namespace pge {
	const GLSLType GLSLType::BOOL("bool", 4, "b");
	const GLSLType GLSLType::INT("int", 4, "i");
	const GLSLType GLSLType::UINT("uint", 4, "u");
	const GLSLType GLSLType::INT64_T("int64_t", 8, "i64");
	const GLSLType GLSLType::UINT64_T("uint64_t", 8, "u64");
	const GLSLType GLSLType::FLOAT("float", 4, "");
	const GLSLType GLSLType::DOUBLE("double", 8, "d");
	const GLSLType GLSLType::all[7] = { BOOL, INT, UINT, INT64_T, UINT64_T, FLOAT, DOUBLE };
}