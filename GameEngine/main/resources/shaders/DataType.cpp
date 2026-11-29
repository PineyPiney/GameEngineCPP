#include "DataType.h"

namespace pge {

	bool pge::DataType::getRange(string name, int index, int& start, int& size) const {
		auto dotI = name.find('.');
		auto name0 = dotI == string::npos ? name : name.substr(0, dotI);
		auto braI = name0.find('[');
		int arrayIndex;
		if (braI == string::npos) arrayIndex = -1;
		else {
			auto endBraI = name0.find(']', braI);
			string indexStr = name0.substr(++braI, endBraI - braI);
			arrayIndex = std::stoi(indexStr);
		}

		if (const Struct* s = dynamic_cast<const Struct*>(this)) {
			if (!s->variables.contains(name0)) return false;
			auto& [type, offset] = s->variables.at(name0);
			if (dotI != string::npos) {
				if (!type->getRange(name.substr(0, dotI + 1), arrayIndex, start, size)) return false;
				start += offset;
				return true;
			}
			else {
				start = offset;
				size = type->getSize();
				return true;
			}
		}
		else if (const Array* a = dynamic_cast<const Array*>(this)) {

			int arrayOffset;
			if (!a->getOffset(index, arrayOffset)) return false;
			if (!a->type->getRange(name.substr(0, dotI + 1), arrayIndex, start, size)) return false;
			start += arrayOffset;
			return true;
		}
		else {
			start = 0;
			size = getSize();
			return true;
		}
	}
}