#pragma once

#include "Component.h"
#include "../transforms/Transform.h"

namespace pge {
    class TransformComponent : public Component {
    public:
        TransformComponent(GameObject& parent) : Component(parent) {}

        Transform transform = Transform();

        glm::vec3 getWorldPosition() const;
        void setWorldPosition(glm::vec3& pos);

        glm::quat getWorldRotation() const;
        void setWorldRotation(glm::quat& rot);

        glm::vec3 getWorldScale() const;
        void setWorldScale(glm::vec3& scl);

        const glm::mat4& fetchModel();
        const glm::mat4& fetchWorldModel();

        virtual std::list<Field> getFields() override;

    private:
        bool worldModelDirty = true;
        glm::mat4 worldModel;
        void dirtyWorldModel();
    };
}