#pragma once

#include <list>
#include <string>

#include "ComponentField.h"
#include "../Initialisable.h"

namespace pge {

    class GameObject;

    class ComponentI : public Initialisable {

    private:
        GameObject& parent;

    public:

        

        ComponentI(GameObject& parent): parent(parent) {}

        virtual const std::string& getId() const = 0;

        GameObject& getParent() const { return parent; }

        virtual std::list<Field> getFields() { return {}; }

        virtual void setValue(std::string key, std::string value) = 0;

        virtual void copyFieldsTo(ComponentI* dst) = 0;

        //template<typename F>
        //void copyFieldTo(ComponentI, dst, field : Component.Field<T>);

        //fun <T> getMatchingField(other: ComponentI, field : Component.Field<T>) : Component.Field<T> ?

    };
}