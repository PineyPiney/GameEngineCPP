#include "ResourcePromise.h"

namespace pge {

	void RenderShaderPromise::loadResource(ResourceFactory* factory) {
		resource = factory->createRenderShader(data.id, data.vertex, data.fragment, data.optional, data.params);
		if (resource) resource->reload();
	}
}