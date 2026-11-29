#pragma once

#include "AbstractResourceLoader.h"

namespace pge {
    class DeletableResourcesLoader : AbstractResourceLoader {

        virtual void del() override;
    };
}