#pragma once

#include "Deletable.h"

namespace pge {
	class Initialisable : public Deletable {
	public:
		virtual void init() = 0;
	};
}
