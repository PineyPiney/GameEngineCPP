#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace pge {

    class Transform {
    public:

        Transform(glm::vec3 position = glm::vec3(), glm::quat rotation = glm::quat(), glm::vec3 scale = glm::vec3(1.0f));

        virtual glm::vec3& getPosition() const;
        virtual void setPosition(const glm::vec3& position);
        virtual glm::quat& getRotation() const;
        virtual void setRotation(const glm::quat& rotation);
        virtual glm::vec3& getScale() const;
        virtual void setScale(const glm::vec3& scale);

        virtual void translate(const glm::vec3& move);
        virtual void rotate(const glm::quat& angle);
        virtual void scaleBy(const glm::vec3& mult);

        const glm::mat4& fetchModel();

        bool operator==(const Transform& other);

    protected:

        glm::vec3 position;
        glm::quat rotation;
        glm::vec3 scale;

        glm::mat4 model = glm::mat4(1.0f);
        bool dirtyModel = true;

        virtual void recalculateModel();
    };
}