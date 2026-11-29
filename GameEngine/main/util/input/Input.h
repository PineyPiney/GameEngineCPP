#pragma once

#include "../../objects/Deletable.h"

namespace pge {
	class Input : public Deletable {
	public:
		virtual void update() = 0;
	};
}
