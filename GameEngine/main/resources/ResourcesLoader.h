#pragma once

#include <map>
#include <functional>

#include "ResourceFactory.h"
#include "Source.h"
#include "shaders/ShaderLoader.h"
//#include "textures/TextureLoader.h"
//#include "audio/AudioLoader.h"
//#include "video/VideoLoader.h"
//#include "models/ModelLoader.h"

#include "../util/SystemValues.h"

namespace pge {

	class ResourcesLoader {

	private:
		inline static ResourcesLoader* INSTANCE = NULL;

	public:

		ResourceFactory* factory;
		const std::vector<Source*> sources;
		std::string shaderLocation;
		std::string textureLocation;
		std::string fontLocation;
		std::string audioLocation;
		std::string videoLocation;
		std::string modelLocation;
		
		std::set<std::string> streamList;
		
		ResourcesLoader(ResourceFactory* factory, const std::vector<Source*> sources);

		~ResourcesLoader() {
			for (auto source : sources) delete source;
		}
		
		virtual std::optional<std::ifstream> getStream(std::string name) = 0;
		
		std::map<std::string, std::ifstream* > getStreams();
		
		void loadInitialResources();
		void loadResources();
		
		void loadShaders();
		void loadTextures(std::map<std::string, std::ifstream*> streamMap);
		void loadAudio(std::map<std::string, std::ifstream*> streamMap);
		void loadVideos();
		void loadModels(std::map<std::string, std::ifstream> streamMap);
				
		void cleanUp() const;
		
		
		static std::string lowercaseExtension(std::string file);
		
		static double timeAction(std::function<void()> action);
		static double timeActionM(std::function<void()> action);

		static std::pair<char*, unsigned int> resourceToBytes(std::ifstream& stream);

		static inline bool exists() { return INSTANCE; }
		static ResourcesLoader& getInstance() { return *INSTANCE; }

		class Streams {

		public:
			ResourcesLoader& loader;
			const std::string& prefix;
			const std::vector<std::string> extensions;
			std::vector<std::pair<Source*, std::vector<std::string>>> sources = {};

			Streams(ResourcesLoader& loader, const std::string& prefix, const std::vector<std::string> extensions = {}): loader(loader), prefix(prefix), extensions(extensions) {
				for (auto& source : loader.sources) {
					std::vector<std::string> vector = {};
					for (auto& stream : source->streamList) {
						if (stream.starts_with(prefix) && (extensions.empty() || std::find(extensions.begin(), extensions.end(), pgeutil::substringAfterLast(stream, '.')) != extensions.end())) {
							vector.push_back(stream);
						}
					}

					if (!vector.empty()) sources.push_back(std::pair(source, vector));
				}
			}

			void useEachStream(std::function<void(const std::string&, std::istream&)> action) {
				for (auto& [source, streams] : sources) {
					for (auto& streamName : streams) {
						auto stream = source->getStream(streamName);
						if (stream) {
							action(pgeutil::removePrefix(streamName, prefix), *stream);
							delete stream;
						}
					}
				}
			}
		};
	};
}