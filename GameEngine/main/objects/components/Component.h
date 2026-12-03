#pragma once

#include <functional>
#include <ostream>
#include <glm/glm.hpp>

#include "ComponentI.h"

namespace pge {

    class Component : public ComponentI {
    public:

        Component(GameObject& parent): ComponentI(parent) {}

        //val parentPath = parent

        virtual void init() override {}

        const std::string& getId() const override {
            return typeid(*this).name();
        }

        virtual void setValue(std::string key, std::string value) override;

        //template<typename F>
        //F* getField(std::string id);

        void copyFieldsTo(ComponentI* dst) override;

        //override fun <T> copyFieldTo(dst: ComponentI, field : Field<T>);

        //override fun <T> getMatchingField(other: ComponentI, field : Field<T>);

        virtual void del() override {}

        std::ostream& operator<<(std::ostream& str) {
            return str << "Component[" << getId() << "]";
        }
    };
}

//fun <C: Component> C.applied(): C{
//    parent.components.add(this)
//    return this
//}