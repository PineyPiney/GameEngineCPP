#include "OpenglShaderParser.h"

namespace pge {

	void OpenglShaderParser::addUniform(const DataType* type, const string& name) {
		if (const DataType::Struct* s = dynamic_cast<const DataType::Struct*>(type)) {
			for (auto& [n, p] : s->variables) {
				addUniform(p.first, name + '.' + n);
			}
		}
		else uniforms[name] = type->toString();
	}
}