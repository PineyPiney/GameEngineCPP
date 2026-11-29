#pragma once

#include <glm/gtc/matrix_transform.hpp>

#include "Transform.h"

pge::Transform::Transform(glm::vec3 position, glm::quat rotation, glm::vec3 scale) : position(position), rotation(rotation), scale(scale) {}

glm::vec3& pge::Transform::getPosition() const{
    return (glm::vec3&) this->position;
}

void pge::Transform::setPosition(const glm::vec3& position){
    this->position = position;
    dirtyModel = true;
}

glm::quat& pge::Transform::getRotation() const{
    return (glm::quat&)this->rotation;
}

void pge::Transform::setRotation(const glm::quat& rotation){
    this->rotation = rotation;
    dirtyModel = true;
}

glm::vec3& pge::Transform::getScale() const{
    return (glm::vec3&)this->scale;
}

void pge::Transform::setScale(const glm::vec3& scale) {
    this->scale = scale;
    dirtyModel = true;
}

void pge::Transform::translate(const glm::vec3& move){
    position += move;
    dirtyModel = true;
}
void pge::Transform::rotate(const glm::quat& angle){
    rotation *= angle;
    dirtyModel = true;
}
void pge::Transform::scaleBy(const glm::vec3& mult) {
    scale += mult;
    dirtyModel = true;
}

const glm::mat4& pge::Transform::fetchModel() {
    if (dirtyModel) {
        recalculateModel();
        dirtyModel = false;
    }
    return model;
}


bool pge::Transform::operator==(const pge::Transform& other) {
    return this->position == other.position &&
        this->rotation == other.rotation &&
        this->scale == other.scale;
}

void pge::Transform::Transform::recalculateModel() {
    model = glm::scale(
        glm::translate(glm::mat4(1.0f), position) * glm::mat4_cast(rotation), scale
    );
}
