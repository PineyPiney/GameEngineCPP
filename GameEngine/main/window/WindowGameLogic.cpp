#pragma once

#include "WindowGameLogic.h"
//#include "../util/extension_functions/CollectionExtensions.h"



template<typename R>
pge::WindowRendererI& pge::WindowGameLogic<R>::getWindowRenderer() {
    return (pge::WindowRendererI&) this->renderer;
}
