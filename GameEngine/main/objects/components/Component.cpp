#pragma once

#include "Component.h"

void pge::Component::setValue(std::string key, std::string value) {
    auto fields = getFields();
    auto field = std::find_if(fields.begin(), fields.end(), [key](Field f) { return f.id == key; });
    if (field != fields.end()) ((Field&)*field).set(this, value);
}

//template<typename F>
//F* pge::Component::getField(std::string id) {
//    auto fields = getFields();
//    auto field = std::find_if(fields.begin(), fields.end(), [id](Field f) { return f.id == id; });
//    return field == fields.end() ? NULL : dynamic_cast<F*>(&*field);
//}

void pge::Component::copyFieldsTo(ComponentI* dst) {

}

//override fun <T> copyFieldTo(dst: ComponentI, field : Field<T>);

//override fun <T> getMatchingField(other: ComponentI, field : Field<T>);


/*


    @Throws(InstantiationError::class)
    override fun copy(newParent: GameObject): Component{
        val clazz = this::class
        val constructors = clazz.constructors

        val oClass = GameObject::class.java
        val smallConst = constructors.firstOrNull { it.parameters.size == 1 && it.parameters[0].type.javaType == oClass }

        val newComponent: Component =
            if(smallConst != null) smallConst.call(newParent)
            else{
                val constructor = clazz.primaryConstructor ?: constructors.first()
                val params = mutableMapOf<KParameter, Any?>()

                for(param in constructor.parameters){
                    if(param.type.javaType == oClass) params[param] = newParent
                    else {
                        val memberProperty = clazz.memberProperties.firstOrNull { it.name == param.name && it.returnType.isSupertypeOf(param.type) }
                        if(memberProperty != null) params[param] = memberProperty.call(this)
                        else {
                            throw InstantiationError("Could not copy Component Class $clazz, did not have a default constructor and could not find backing field for parameter ${param.name}")
                        }
                    }
                }

                constructor.callBy(params)
            }

        copyFieldsTo(newComponent)
        return newComponent
    }

    override fun copyFieldsTo(dst: ComponentI){
        for(f in fields){
            copyFieldTo(dst, f)
        }
    }

    override fun <T> copyFieldTo(dst: ComponentI, field: Field<T>){
        val dstField = getMatchingField(dst, field)
        if(dstField == null) {
            GameEngineI.warn("Copying component $this, $dst did not have field ${field.id}")
            return
        }
        field.copyTo(dstField)
    }

    override fun <T> getMatchingField(other: ComponentI, field: Field<T>): Field<T>?{
        return try{
            other.fields.firstOrNull{ it.id == field.id } as? Field<T>
        } catch (e: Exception){
            null
        }
    }

    override fun delete() {

    }

    override fun toString(): String {
        return "Component[$id]"
    }
    */