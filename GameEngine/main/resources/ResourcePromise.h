#pragma once

#include "ResourceFactory.h"

namespace pge {


	struct RenderShaderData {
		ResourceKey id;
		ResourceKey vertex;
		ResourceKey fragment;
		std::vector<ResourceKey> optional;
		RenderShaderParameters params;
	};


	template<typename R, typename D>
	class ResourcePromise {

	private:
		const D data;
		R* resource;

	public:

		ResourcePromise(const D& data): data(data){}

		bool ready() { return resource; }
		void loadResource(ResourceFactory* factory);
		R* fetch() { return resource; }
	};

	using RenderShaderPromise = ResourcePromise<RenderShader, RenderShaderData>;
}
