#pragma once

#include "WindowGameLogic.h"
//#include "../util/extension_functions/CollectionExtensions.h"



template<typename R>
pge::WindowRenderer& pge::WindowGameLogic<R>::getWindowRenderer() {
    return (pge::WindowRenderer&) this->renderer;
}
