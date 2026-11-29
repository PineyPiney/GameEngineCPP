#pragma once

#include "RendererI.h"
#include "../GameLogicI.h"

void pge::RendererI::clear(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
}
