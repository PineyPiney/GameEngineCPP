#pragma once

#include "ComponentField.h"
#include "../menu_items/MenuItem.h"

namespace pge {
    typedef Field F;
    class FieldEditor : public MenuItem {
    public:

        FieldEditor(Component component, std::string fullId, glm::vec2 origin, glm::vec2 size);

        std::string fullId;
        std::string id;
        F field;

        virtual void init() override;

        virtual void update() = 0;

    private:
        std::string removeIDCollectionNumber();
    };

    /*
                    open class DefaultFieldEditor<T, F : Field<T>>(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : FieldEditor<T, F>(component, id, origin, size) {

                        val textField = ActionTextField<ActionTextFieldComponent<*>>(Vec2(0f, 0f), Vec2(1f, 1f)) {
                            f, _, _ ->
                                try {
                                field.parse(component, f.text) ? .let{ field.setter(it) }
                                    callback(fullId, f.text)
                            }
                            catch (_: Exception) {

                            }
                        }

                        override fun addChildren() {
                            addChild(textField)
                        }

                        override fun update() {
                            textField.text = field.serialise(field.getter())
                        }
                    }

                    open class FloatFieldEditor(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : FieldEditor<Float, FloatField>(component, id, origin, size) {

                        val textField = ActionTextField<TextFieldComponent>(Vec2(0f, 0f), Vec2(1f, 1f)) {
                            f, _, _ ->
                                try {
                                val value = java.lang.Float.parseFloat(f.text)
                                    field.setter(value)
                                    callback(fullId, field.serialise(value))
                            }
                            catch (_: NumberFormatException) {

                            }
                        }

                        override fun addChildren() {
                            addChild(textField)
                        }

                        override fun update() {
                            textField.text = field.getter().toString()
                        }
                    }

                    open class DoubleFieldEditor(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : FieldEditor<Double, DoubleField>(component, id, origin, size) {

                        val textField = ActionTextField<TextFieldComponent>(Vec2(0f, 0f), Vec2(1f, 1f)) {
                            f, _, _ ->
                                try {
                                val value = java.lang.Double.parseDouble(f.text)
                                    field.setter(value)
                                    callback(fullId, field.serialise(value))
                            }
                            catch (_: NumberFormatException) {

                            }
                        }

                        override fun addChildren() {
                            addChild(textField)
                        }

                        override fun update() {
                            textField.text = field.getter().toString()
                        }
                    }

                    open class VecFieldEditor<T : Vec1Vars<Float>, out F : Field<T>>(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit, vecSize : Int, copy : (T)->T, inSet : T.(Int, Float)->Unit) : FieldEditor<T, F>(component, id, origin, size) {

                        val fields = Array<ActionTextField<*>>(vecSize) {
                            ActionTextField<ActionTextFieldComponent<*>>(Vec2((size.x * it / vecSize), 0f), Vec2(size.x / vecSize, 1f)) {
                                f, _, _ ->
                                    try {
                                    val newVal = copy(field.getter())
                                        newVal.inSet(it, java.lang.Float.parseFloat(f.text))
                                        field.setter(newVal)
                                        callback(fullId, field.serialise(newVal))
                                }
                                catch (_: NumberFormatException) {

                                }
                            }
                        }

                        override fun addChildren() {
                            addChild(*fields)
                        }

                        override fun update() {
                            val v = field.getter()
                                fields.forEachIndexed{ index, actionTextField ->
                                    actionTextField.text = v[index].toString()
                            }
                        }
                    }

                    open class Vec2FieldEditor(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : VecFieldEditor<Vec2, Vec2Field>(component, id, origin, size, callback, 2, ::Vec2, Vec2::set)
                        open class Vec3FieldEditor(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : VecFieldEditor<Vec3, Vec3Field>(component, id, origin, size, callback, 3, ::Vec3, Vec3::set)
                        open class Vec4FieldEditor(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : VecFieldEditor<Vec4, Vec4Field>(component, id, origin, size, callback, 4, ::Vec4, Vec4::set)


                        open class QuatFieldEditor(component : Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit) : FieldEditor<Quat, QuatField>(component, id, origin, size) {

                        val xField = ActionTextField<ActionTextFieldComponent<*>>(Vec2(0f, 0f), Vec2(size.x * 0.25f, 1f)) {
                            f, _, _ ->
                                try {
                                val v = field.getter()
                                    val newVal = Quat(v.w, java.lang.Float.parseFloat(f.text), v.y, v.z)
                                    field.setter(newVal)
                                    callback(fullId, field.serialise(newVal))
                            }
                            catch (_: NumberFormatException) {

                            }
                        }

                        val yField = ActionTextField<ActionTextFieldComponent<*>>(Vec2(size.x * 0.25f, 0f), Vec2(size.x * 0.25f, 1f)) {
                            f, _, _ ->
                                try {
                                val v = field.getter()
                                    val newVal = Quat(v.w, v.x, java.lang.Float.parseFloat(f.text), v.z)
                                    field.setter(newVal)
                                    callback(fullId, field.serialise(newVal))
                            }
                            catch (_: NumberFormatException) {

                            }
                        }

                        val zField = ActionTextField<ActionTextFieldComponent<*>>(Vec2(size.x * 0.5f, 0f), Vec2(size.x * 0.25f, 1f)) {
                            f, _, _ ->
                                try {
                                val v = field.getter()
                                    val newVal = Quat(v.w, v.x, v.y, java.lang.Float.parseFloat(f.text))
                                    field.setter(newVal)
                                    callback(fullId, field.serialise(newVal))
                            }
                            catch (_: NumberFormatException) {

                            }
                        }

                        val wField = ActionTextField<ActionTextFieldComponent<*>>(Vec2(size.x * 0.75f, 0f), Vec2(size.x * 0.25f, 1f)) {
                            f, _, _ ->
                                try {
                                val v = field.getter()
                                    val newVal = Quat(java.lang.Float.parseFloat(f.text), v.x, v.y, v.z)
                                    field.setter(newVal)
                                    callback(fullId, field.serialise(newVal))
                            }
                            catch (_: NumberFormatException) {

                            }
                        }

                        val fields = arrayOf(xField, yField, zField, wField)

                            override fun addChildren() {
                            addChild(*fields)
                        }

                        override fun update() {
                            val v = field.getter()
                                xField.text = v.x.toString()
                                yField.text = v.y.toString()
                                zField.text = v.z.toString()
                                wField.text = v.w.toString()
                        }
                    }

                    class CollectionFieldEditor<T, C : Collection<T>>(component : Component, id : String, origin : Vec2, size : Vec2, val editor : FieldCreator<T>, callback : (String, String)->Unit) : FieldEditor<C, CollectionField<T, C>>(component, id, origin, size) {

                        val fields = field.getter().mapIndexed{ i, _ ->
                            editor(component, "$id#$i", origin, size, callback)
                        }

                            override fun addChildren() {
                            addChildren(fields)
                        }

                        override fun update() {
                            val v = field.getter()
                                v.forEachIndexed{ index, t ->
                                    fields[index].update()
                            }
                        }
                    }
                    */
}