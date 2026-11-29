#pragma once

#include "ObjectCollection.h"

pge::ObjectCollection::ObjectCollection(){}

void pge::ObjectCollection::addObject(GameObject* o) {
    // Add the object to this

    auto list = operator[](o->getLayer());
    list->push_back(o);

    // Add this to the object
    o->objects = this;
}

void pge::ObjectCollection::removeObject(GameObject* o) {
    // Remove the object from this
    o->removeFrom(this);

    // Remove this from the object
    o->objects = NULL;
}

void pge::ObjectCollection::update(float interval) {

}

std::list<pge::GameObject*> pge::ObjectCollection::getAllObjects(int* layer, bool includeInactive) {
    std::function<std::list<GameObject*>(GameObject, std::list<GameObject*>)> func = includeInactive ? &GameObject::allDescendants : &GameObject::allActiveDescendants;
    std::list<pge::GameObject*> list;
    for (auto& [_, value] : map) {
        for (auto& obj : value) list.push_back(obj);
    }
    return list;
}

//std::list<Interactable> getAllInteractables(bool sort = true);

//std::set<CollisionBox2D> getAllCollisions();

std::list<pge::GameObject*>* pge::ObjectCollection::getGameItems() {
    return this->operator[](0);
}
std::list<pge::GameObject*>* pge::ObjectCollection::getGuiItems() {
    return this->operator[](1);
}

std::list<pge::GameObject*>* pge::ObjectCollection::operator[](int layer) {
    auto loc = map.find(layer);
    if (loc == map.end()) {
        map[layer] = {};
        return &(map[layer]);
    }
    else return &(loc->second);
}

void pge::ObjectCollection::del() {
    for (auto& [_, list] : map) {
        for (auto& obj : list) delete obj;
    }
}
/*
open class ObjectCollection {

    open val gameItems = mutableSetOf<GameObject>()
    open val guiItems = mutableSetOf<MenuItem>()

    open fun addObject(o: Storable?){
        // Add the object to this
        o?.addTo(this)

        // Add this to the object
        o?.objects?.add(this)
    }
    open fun removeObject(o: Storable?){
        // Remove the object from this
        o?.removeFrom(this)

        // Remove this from the object
        o?.objects?.remove(this)
    }


    open fun update(interval: Float){
        val time = Timer.time
        getAllObjects().forEachInstance<Updateable>{
            it.update(interval, time)
        }
    }

    open fun getAllObjects(): Set<Initialisable>{
        return guiItems + gameItems
    }

    fun getAllInteractables(sort: Boolean = true): Set<Interactable>{
        val items = getAllObjects().filterIsInstance<Interactable>()
        return (if(sort) items.sortedByDescending { it.importance } else items).toSet()
    }

    fun getAllCollisions(): Set<CollisionBox2D>{
        return getAllObjects().filterIsInstance<Collidable>().map { it.collider }.toSet()
    }

    fun delete(){
        getAllObjects().delete()
    }
}
*/