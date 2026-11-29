#pragma once

#include <map>

#include "../util/ResourceKey.h"
#include "../objects/Deletable.h"

namespace pge {
    class AbstractResourceLoader : public Deletable {
    public:
        AbstractResourceLoader(){}

        void* missing = NULL;

        void* operator[](const ResourceKey& key);

        virtual void del() override;

    protected:
        std::map<ResourceKey, void*> map = {};
    };
}


