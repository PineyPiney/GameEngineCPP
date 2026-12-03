#pragma once

#include <list>

#include "GameObject.h"

namespace pge {
	class ObjectCollectionLayer : public std::list<GameObject*> {

	};
}
