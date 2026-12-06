#pragma once

#include <functional>
#include <glm/glm.hpp>

#include "Uniform.h"

namespace pge {

    class Texture;
    class Uniforms {

    public:
        std::vector<Uniform> uniforms;

        Uniforms(std::vector<Uniform> uniforms) : uniforms(uniforms) {}

        void set(const char* name, std::function<const void* ()> getter) {
            Uniform* uniform = operator[](name);
            if (uniform) uniform->getter = [getter](Renderer*) { return getter(); };
        }

        void set(const char* name, std::function<const void* (Renderer*)> getter) {
            Uniform* uniform = operator[](name);
            if (uniform) uniform->getter = getter;
        }

        template<typename U, typename E>
        void setv(const char* name, std::function<E* (int*)> getter) {

        }

        Uniform* operator[](const char* name) {
            for (auto& uniform : uniforms) {
                if (uniform.name == name) {
                    return &uniform;
                }
            }
            return NULL;
        }

        bool empty() const { return uniforms.empty(); }

        std::vector<Uniform>::iterator begin() {
            return uniforms.begin();
        }
        std::vector<Uniform>::iterator end() {
            return uniforms.end();
        }

        /*
        void setBoolUniform(const char* name, std::function<bool()> getter);
        
        void setBoolsUniform(const char* name, std::function<bool* (int*)> getter);
        
        void setIntUniform(const char* name, std::function<int()> getter);
        
        void setIntsUniform(const char* name, std::function<int* (int*)> getter);
        
        void setUIntUniform(const char* name, std::function<unsigned int()> getter);
        
        void setUIntsUniform(const char* name, std::function<unsigned int* (int*)> getter);
        
        void setFloatUniform(const char* name, std::function<float()> getter);
        
        void setFloatsUniform(const char* name, std::function<float* (int*)> getter);

        
        void setVec2UniformR(const char* name, std::function<glm::vec2(Renderer)> getter);

        void setVec2Uniform(const char* name, std::function<glm::vec2()> getter);
        
        void setVec2iUniformR(const char* name, std::function<glm::ivec2(Renderer)> getter);

        void setVec2iUniform(const char* name, std::function<glm::ivec2()> getter);
        
        void setVec2sUniform(const char* name, std::function<glm::vec2* (int*)> getter);
        
        void setVec2isUniform(const char* name, std::function<glm::ivec2* (int*)> getter);

        
        void setVec3UniformR(const char* name, std::function<glm::vec3(Renderer)> getter);

        void setVec3Uniform(const char* name, std::function<glm::vec3()> getter);
        
        void setVec3iUniform(const char* name, std::function<glm::ivec3()> getter);
        
        void setVec3sUniform(const char* name, std::function<glm::vec3* (int*)> getter);
        
        void setVec3isUniform(const char* name, std::function<glm::ivec3* (int*)> getter);


        void setVec4UniformR(const char* name, std::function<glm::vec4(Renderer)> getter);

        */
        void setVec4Uniform(const char* name, std::function<const glm::vec4*()> getter);
        
        /*
        void setVeci4Uniform(const char* name, std::function<glm::ivec4()> getter);
        
        void setVec4sUniform(const char* name, std::function<glm::vec4* (int*)> getter);
        
        void setVec4isUniform(const char* name, std::function<glm::ivec4* (int*)> getter);

        */

        void setMat4UniformR(const char* name, std::function<const glm::mat4*(Renderer*)> getter);

        void setMat4Uniform(const char* name, std::function<const glm::mat4*()> getter);
        
        //void setMat4sUniform(const char* name, std::function<glm::mat4* (int*)> getter);

        void setTextureUniform(const char* name, std::function<const Texture* ()> getter) {
            set(name, getter);
        }

        static void parseUniform(const std::string& name, const std::string& type, std::vector<Uniform>& dst);
    };
}