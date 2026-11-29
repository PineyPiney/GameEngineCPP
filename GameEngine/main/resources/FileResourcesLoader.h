#pragma once

#include <optional>

#include "ResourcesLoader.h"

namespace pge {

    class FileResourcesLoader : public ResourcesLoader {

    public:

        FileResourcesLoader(std::string file);

        std::string file;

        std::set<std::string> createStreamList();

        std::optional<std::ifstream> getStream(std::string name) override;
    };
}