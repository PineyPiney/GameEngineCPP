#pragma once

#include <sstream>

#include "GameObject.h"
#include "ObjectCollection.h"
#include "../util/maths/shapes/Rect2D.h"

pge::GameObject::GameObject(const std::string& name) : name(name) {

}

void pge::GameObject::init() {
    for (auto comp : components) comp->init();
}

void pge::GameObject::addTo(pge::ObjectCollection* objects) {
    //objects.gameItems.insert(*this);
}

void pge::GameObject::removeFrom(ObjectCollection* objects) {
    //objects.gameItems.erase(*this);
}

pge::Transform& pge::GameObject::getTransform() const {
    return transformComponent->transform;
}

glm::vec3& pge::GameObject::getPosition() const {
    return getTransform().getPosition();
}
void pge::GameObject::setPosition(const glm::vec3& pos) {
    getTransform().setPosition(pos);
}
glm::quat& pge::GameObject::getRotation() const {
    return getTransform().getRotation();
}
void pge::GameObject::setRotation(const glm::quat& rot) {
    getTransform().setRotation(rot);
}
glm::vec3& pge::GameObject::getScale() const {
    return getTransform().getScale();
}
void pge::GameObject::setScale(const glm::vec3& scl) {
    getTransform().setScale(scl);
}

int pge::GameObject::getLayer() const {
    return layer;
}
void pge::GameObject::setLayer(const int l) {
    if (l != layer && objects) {
        objects->operator[](layer);
    }
}

const glm::mat4& pge::GameObject::getWorldModel() const {
    return transformComponent->fetchWorldModel();
}


void pge::GameObject::addComponent(ComponentI* component) {
    components.push_back(component);
}

void pge::GameObject::addChild(GameObject* child) {
    children.push_back(child);
    child->parent = this;
}
void pge::GameObject::addAndInitChild(GameObject* child) {
    children.push_back(child);
    child->parent = this;
    child->init();
}
void pge::GameObject::addChildren(std::list<GameObject*> children) {
    for (auto c : children) {
        children.push_back(c);
        c->parent = this;
    }
}
void pge::GameObject::removeChild(GameObject* child) {
    children.remove(child);
    child->parent = NULL;
}
void pge::GameObject::removeAndDeleteChild(GameObject* child) {
    children.remove(child);
    child->parent = NULL;
    child->del();
}
void pge::GameObject::removeChildren(std::list<GameObject*> children) {
    for (auto c : children) {
        children.remove(c);
        c->parent = NULL;
    }
}


pge::GameObject* pge::GameObject::getChild(const std::string& name) const {
    for (auto c : children) {
        if (c->name == name) {
            return (GameObject*) &c;
        }
    }
    return NULL;
}


template<typename C>
bool pge::GameObject::hasComponent() const {
    for (auto& c : components) {
        if (dynamic_cast<C*>(&c)) return true;
    }
    return false;
}

pge::Component* pge::GameObject::getComponent(const std::string& id) const {
    auto stream = std::stringstream(id);
    std::string part;
    std::vector<std::string> parts = {};
    while (std::getline(stream, part, ' ')) {
        parts.push_back(part);
    }
    auto& first = parts[0];
    if (parts.size() == 1) {
        auto find = std::find_if(components.begin(), components.end(), [first](ComponentI* c) { return c->getId() == first; });
        return (find == components.end()) ? NULL : (Component*)  &(*find);
    }
    else {
        auto child = std::find_if(children.begin(), children.end(), [first](const GameObject* c) { return c->name == first; });
        if (child == children.end()) {
            return NULL;
        }
        else {
            return (*child)->getComponent(id.substr(first.size() + 1));
        }
    }
}

template<typename C>
C* pge::GameObject::getComponent() const {
    for (auto& c : components) {
        if (C* p = dynamic_cast<C*>(c)) return (C*) p;
    }
    return NULL;
}

pge::Shape* pge::GameObject::getShape() const {

    //getComponent<Collider2DComponent>() ? .let { return it.transformedBox }
    //getComponent<Collider3DComponent>() ? .let { return it.transformedBox }

    //val renderer = this.renderer
    //if (renderer != null) {
    //    return renderer.shape transformedBy worldModel.scale(Vec3(renderer.renderSize, 1f))
    //}

    return new Rect2D(glm::vec2(), glm::vec2(1.0f));
}

std::vector<pge::GameObject*> pge::GameObject::getLineage() const {
    GameObject* o = parent;
    if(!o) return {};

    std::vector<GameObject*> set = { o };
    while (true) {
        o = o->parent;
        if (!o) return set;
        set.push_back(o);
    }
}

void pge::GameObject::allDescendants(std::list<GameObject*>& list) {
    list.push_back(this);
    for (auto& c : children) c->allDescendants(list);
}
            
void pge::GameObject::allActiveDescendants(std::list<GameObject*>& list) {
    if(active) {
        list.push_back(this);
        for (auto& c : children) c->allActiveDescendants(list);
    }
}

void pge::GameObject::catchRenderingComponents(std::vector<GameObject*>& set) {
    if (active) {
        set.push_back(this);
        if (throwKidsAtRenderer) for (auto c : children) c->catchRenderingComponents(set);
    }
}

bool pge::GameObject::operator==(const GameObject& other) const {
    return name == other.name;
}

void pge::GameObject::del() {
    //for (auto o : objects) { o.gameItems.erase(*this); }
    for (auto comp : components) {
        comp->del();
        delete comp;
    }
}
