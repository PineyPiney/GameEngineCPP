#pragma once

#include "TransformComponent.h"
#include "../GameObject.h"
#include "../../util/maths/glm_maths.h"

glm::vec3 pge::TransformComponent::getWorldPosition() const {
    return getParent().parent ? getTranslation(getParent().getWorldModel()) : transform.getPosition();
}
void pge::TransformComponent::setWorldPosition(glm::vec3& pos) {
    auto pp = getParent().parent;
    if (pp) transform.setPosition(getTranslation(setTranslation(getParent().getWorldModel(), pos) / pp->getWorldModel()));
}

glm::quat pge::TransformComponent::getWorldRotation() const {
    return getParent().parent ? getRotation(getParent().getWorldModel()) : transform.getRotation();
}
void pge::TransformComponent::setWorldRotation(glm::quat& rot) {
    auto pp = getParent().parent;
    if (pp) transform.setRotation(getRotation(setRotation(getParent().getWorldModel(), rot) / pp->getWorldModel()));
}

glm::vec3 pge::TransformComponent::getWorldScale() const {
    return getParent().parent ? getScale(getParent().getWorldModel()) : transform.getScale();
}
void pge::TransformComponent::setWorldScale(glm::vec3& scl) {
    auto pp = getParent().parent;
    if (pp) transform.setScale(getScale(setScale(getParent().getWorldModel(), scl) / pp->getWorldModel()));
}

const glm::mat4& pge::TransformComponent::fetchModel() {
    return transform.fetchModel();
}

const glm::mat4& pge::TransformComponent::fetchWorldModel() {
    if (worldModelDirty) {
        worldModel = getParent().parent == NULL ? transform.fetchModel() : getParent().parent->getWorldModel() * transform.fetchModel();
        worldModelDirty = false;
    }
    return worldModel;
}

std::list<pge::Field> pge::TransformComponent::getFields() {
    return {};
}

void pge::TransformComponent::dirtyWorldModel() {
    std::list<GameObject*> descendants;
    getParent().allDescendants(descendants);
    for (auto obj : descendants) obj->getTransformComponent()->worldModelDirty = true;
}

/*

    override val fields: Array<Field<*>> = arrayOf(
        Vec3Field("vlt", ::velocity){ velocity = it },
        Vec3Field("pos", transform::position){ transform.position = it },
        Vec3Field("scl", transform::scale){ transform.scale = it },
        QuatField("rtn", transform::rotation){ transform.rotation = it }
    )
*/