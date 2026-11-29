#pragma once

#include "ResourceFactory.h"
#include "ResourcesLoader.h"

pge::ResourceFactory* pge::ResourceFactory::getInstance() { return ResourcesLoader::exists() ? ResourcesLoader::getInstance().factory : NULL; }