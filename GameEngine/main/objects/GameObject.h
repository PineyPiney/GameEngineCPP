#pragma once

#include <string>
#include <vector>
#include <list>

#include "Initialisable.h"
#include "components/TransformComponent.h"
#include "../util/maths/shapes/Shape.h"

namespace pge {

    class ObjectCollection;

    class GameObject : public Initialisable {

    private:
        int layer;
        TransformComponent* transformComponent = new TransformComponent(*this);
        std::list<ComponentI*> components = { transformComponent };
        std::list<GameObject*> children = {};

    public:
        std::string name;
        GameObject* parent = NULL;
        bool active = true;
        bool throwKidsAtRenderer = true;

        ObjectCollection* objects = NULL;


        GameObject(const std::string& name = "GameObject");

        virtual void init() override;

        void addTo(ObjectCollection* objects);

        void removeFrom(ObjectCollection* objects);

        TransformComponent* getTransformComponent() const { return transformComponent; }

        Transform& getTransform() const;

        glm::vec3& getPosition() const;
        void setPosition(const glm::vec3& pos);
        glm::quat& getRotation() const;
        void setRotation(const glm::quat& rot);
        glm::vec3& getScale() const;
        void setScale(const glm::vec3& scl);

        int getLayer() const;
        void setLayer(int l);

        const std::list<ComponentI*>& getComponents(){ return components;}

        const glm::mat4& getWorldModel() const;

        void addComponent(ComponentI* component);

        void addChild(GameObject* child);
        void addAndInitChild(GameObject* child);
        void addChildren(std::list<GameObject*> children);
        void removeChild(GameObject* child);
        void removeAndDeleteChild(GameObject* child);
        void removeChildren(std::list<GameObject*> children);


        pge::GameObject* getChild(const std::string& name) const;

        template<typename C>
        bool hasComponent() const;

        pge::Component* getComponent(const std::string& id) const;

        template<typename C>
        C* getComponent() const;

        pge::Shape* getShape() const;

        std::vector<pge::GameObject*> getLineage() const;

        void allDescendants(std::list<GameObject*>& list);
        
        void allActiveDescendants(std::list<GameObject*>& list);

        void catchRenderingComponents(std::vector<GameObject*>& set);

        bool operator==(const GameObject& other) const;

        virtual void del() override;
    };
}