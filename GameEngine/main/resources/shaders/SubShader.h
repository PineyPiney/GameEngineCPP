#pragma once

#include <map>
#include <string>

#include <glad/glad.h>

#include "../Resource.h"

namespace pge {

    class SubShader : Resource {
    public:

        SubShader();
        SubShader(GLuint id, std::map<std::string, std::string> uniforms);
        SubShader(SubShader& subShader);

        GLuint id;
        std::map<std::string, std::string> uniforms;

        virtual void del();
    };
}