#pragma once

#include <set>
#include <list>
#include <map>

#include "GameObject.h"
#include "menu_items/MenuItem.h"
//#include "util/collision/CollisionBox2D.h"

namespace pge {

    class ObjectCollection {

    public:

        ObjectCollection();

        std::map<int, std::list<GameObject*>> map = {};

        void addObject(GameObject* o);

        void removeObject(GameObject* o);

        void update(float interval);

        std::list<GameObject*> getAllObjects(int* layer = NULL, bool includeInactive = false);

        //std::list<Component> getAllComponents()

        //std::list<Interactable> getAllInteractables(bool sort = true);

        //std::set<CollisionBox2D> getAllCollisions();

        std::list<GameObject*>* getGameItems();
        std::list<GameObject*>* getGuiItems();

        std::list<GameObject*>* operator[](int layer);
        //operator fun set(layer : Int, set : MutableSet <
        //operator fun set(layer : Int, obj : GameObject)

        void del();
    };
}