#pragma once

#include "FileResourcesLoader.h"
#include "DirectorySource.h"
#include "OpenglResourceFactory.h"
#include "../util/GameEngineLogger.h"
#include "../util/SystemValues.h"

pge::FileResourcesLoader::FileResourcesLoader(std::string file) : ResourcesLoader(new OpenglResourceFactory(), { new DirectorySource(file) }), file(file) {
    this->streamList = this->createStreamList();
}

std::set<std::string> pge::FileResourcesLoader::createStreamList(){
    if (!std::filesystem::is_directory(file)) return { file };

    std::set<std::string> set = {};

    std::string parentDir = file + s;
    int preLen = (int)parentDir.length();
    for (auto &child : std::filesystem::recursive_directory_iterator(file)) {
        if (std::filesystem::is_directory(child)) continue;

        std::string fullPath = lowercaseExtension(std::filesystem::canonical(child.path()).string());
        std::string relPath = fullPath._Starts_with(parentDir) ? fullPath.substr(preLen) : fullPath;
        set.insert(relPath);
    }

    return set;
}

std::optional<std::ifstream> pge::FileResourcesLoader::getStream(std::string name) {
    std::string path = file + s + name;
    try {
        std::ifstream stream;
        stream.open(path);

        return stream;
    }
    catch (std::ifstream::failure&) {
        GameEngineLogger::warn("Could not find resources file at $path");
        return {};
    }
}