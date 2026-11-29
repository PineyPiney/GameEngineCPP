#pragma once

#include "SubShader.h"
pge::SubShader::SubShader() : id(0), uniforms({}) {

}

pge::SubShader::SubShader(GLuint id, std::map<std::string, std::string> uniforms): id(id), uniforms(uniforms) {

}

pge::SubShader::SubShader(pge::SubShader& subShader) : id(subShader.id), uniforms(subShader.uniforms) {

}

void pge::SubShader::del() {
    glDeleteShader(id);
}