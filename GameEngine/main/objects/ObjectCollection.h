#pragma once

#include <set>
#include <map>

#include "ObjectCollectionLayer.h"
//#include "util/collision/CollisionBox2D.h"

namespace pge {

    class ObjectCollection {

    public:

        ObjectCollection();

        std::map<int, ObjectCollectionLayer> map = {};

        void addObject(GameObject* o);

        void removeObject(GameObject* o);

        void update(float interval);

        std::vector<GameObject*> getAllObjects(int* layer = NULL, bool includeInactive = false);

        //std::list<Component> getAllComponents()

        //std::list<Interactable> getAllInteractables(bool sort = true);

        //std::set<CollisionBox2D> getAllCollisions();

        ObjectCollectionLayer& getGameItems();
        ObjectCollectionLayer& getGuiItems();

        ObjectCollectionLayer& operator[](int layer);
        //operator fun set(layer : Int, set : MutableSet <
        //operator fun set(layer : Int, obj : GameObject)

        void del();
    };
}