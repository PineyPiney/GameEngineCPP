#pragma once

#include <string>
#include <list>

#include "Initialisable.h"
#include "components/TransformComponent.h"
#include "../util/maths/shapes/Shape.h"

namespace pge {

    class ObjectCollection;

    class GameObject : public Initialisable {
    public:
        std::string name;
        GameObject* parent = NULL;
        bool active = true;

        ObjectCollection* objects = NULL;

        TransformComponent* transformComponent = new TransformComponent(*this);
        std::list<ComponentI*> components = { transformComponent };
        std::list<GameObject> children = {};

        GameObject(std::string name = "GameObject");

        virtual void init() override;

        void addTo(ObjectCollection* objects);

        void removeFrom(ObjectCollection* objects);

        TransformComponent* getTransformComponent() const;

        Transform& getTransform() const;

        glm::vec3& getPosition() const;
        void setPosition(const glm::vec3& pos);
        glm::quat& getRotation() const;
        void setRotation(const glm::quat& rot);
        glm::vec3& getScale() const;
        void setScale(const glm::vec3& scl);

        int getLayer() const;
        void setLayer(int l);

        const glm::mat4& getWorldModel() const;

        void addComponent(ComponentI* component);

        void addChild(GameObject child);
        void addAndInitChild(GameObject child);
        void addChildren(std::list<GameObject> children);
        void removeChild(GameObject child);
        void removeAndDeleteChild(GameObject child);
        void removeChildren(std::list<GameObject> children);


        pge::GameObject* getChild(std::string name) const;

        template<typename C>
        bool hasComponent() const;

        pge::Component* getComponent(std::string id) const;

        template<typename C>
        C* getComponent() const;

        pge::Shape* getShape() const;

        std::list<pge::GameObject*> getLineage() const;

        std::list<pge::GameObject*> allDescendants(std::list<GameObject*> list = {}) const;

        std::list<pge::GameObject*> allActiveDescendants(std::list<GameObject*> list = {}) const;

        bool operator==(const GameObject& other) const;

        virtual void del() override;

    private:
        int layer = 0;
    };
}