#pragma once

#include "ShaderModule.h"
#include "Shader.h"
#include "parameters/RenderShaderParameters.h"

#include "../../rendering/RenderingManager.h"
#include "../../util/ResourceKey.h"
#include "../../util/RandomHelper.h"

namespace pge {

	class ResourceFactory;

	class RenderShader : public Shader {

	private:
		uint8_t screenMask = 0, lightMask = 0;
		const RenderShaderParameters parameters;

	public:
		const ResourceKey id;


		RenderShader(const ResourceKey& id, const RenderShaderParameters parameters) : 
			id(id), parameters(parameters) {
		   
		}

		bool hasView() const { return screenMask & 1; }
		bool hasProj() const { return screenMask & 2; }
		bool hasGUI() const { return screenMask & 4; }
		bool hasPort() const { return screenMask & 8; }
		bool hasPos() const { return screenMask & 16; }

		bool hasDirL() const { return lightMask & 1; }
		bool hasPointL() const { return lightMask & 2; }
		bool hasSpotL() const { return lightMask & 4; }


		virtual const ShaderModule* getVertex() const = 0;
		virtual const ShaderModule* getFragment() const = 0;
		virtual const ShaderModule** getStages() const = 0;
		virtual int getNumStages() const = 0;

		std::vector<const ShaderModule*> getAllModules() const override {
			auto vertex = getVertex();
			auto fragment = getFragment();
			if (!vertex || !fragment) return {};

			std::vector<const ShaderModule*> modules = { vertex, fragment };
			return modules;
		}

		const RenderShaderParameters& getParameters() const { return parameters; }

		virtual void reload() = 0;

		void updateMasks() {
			auto modules = getAllModules();

			auto lambda = [modules](std::string& uni) {
				return std::any_of(modules.begin(), modules.end(), [uni](const ShaderModule* const module) {
					//module..contains(uni);
					return true;
				});
			};
			screenMask = createMask<std::string, uint8_t>(lambda, { "view", "projection", "guiProjection", "viewport", "viewPos" });
			lightMask = createMask<std::string, uint8_t>(lambda, { "dirLight.direction", "pointLight.position", "spotLight.position" });
		}

		virtual void draw(Mesh* mesh, RenderingManager* api) const = 0;

		const ShaderModule* getModule(const ShaderStage& stage) const {

			if (stage == ShaderStage::VERTEX) return getVertex();
			else if (stage == ShaderStage::FRAGMENT) return getFragment();

			auto stages = getStages();
			auto stagesEnd = stages + getNumStages();
			for (int i = 0; i < getNumStages(); i++) {
				auto module = stages[i];
				if (module->getStage() == stage) return module;
			}
			return NULL;
		}

		inline static RenderShader* missing = NULL;

		static void initDefaultShader(ResourceFactory* loader);
	};
}
