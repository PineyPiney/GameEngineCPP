#pragma once

#include "AbstractResourceLoader.h"

void* pge::AbstractResourceLoader::operator[](const pge::ResourceKey& key) {
    return map[key];
}
void pge::AbstractResourceLoader::del() {
    map.clear();
}
