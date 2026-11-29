#pragma once

#include "DeletableResourcesLoader.h"

void pge::DeletableResourcesLoader::del() {
	for (auto const& x : map) {
		((Deletable*)x.second)->del();
	}
}