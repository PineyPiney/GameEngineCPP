#pragma once

#include <string>
#include <functional>
#include <glm/glm.hpp>

namespace pge {

    class Component;

    typedef std::function<int(Component, std::string, glm::vec2, glm::vec2, std::function<void(std::string, std::string)>)> FieldCreator;// = (component: Component, id : String, origin : Vec2, size : Vec2, callback : (String, String)->Unit)->Component.FieldEditor<T, Component.Field<T>>

    typedef int T;
    //template<typename T>
    class Field {
    public:

        Field(std::string id, FieldCreator editor, std::function<T()> getter, std::function<void(T)> setter, std::function<std::string(T)> serialise, std::function<T(Component, std::string)> parse, std::function<T(T)> copy = [](T t) { return t; });

        std::string id;
        FieldCreator editor;
        std::function<T()> getter;
        std::function<void(T)> setter;
        std::function<std::string(T)> serialise;
        std::function<T(Component, std::string)> parse;
        std::function<T(T)> copy;

        void set(Component* component, std::string& value);

        void copyTo(Field& other);


        std::ostream& operator<<(std::ostream& str);

        /*
                        class IntField(id : String, getter : ()->Int, setter : (Int)->Unit) : Field<Int>(id,
                            ::DefaultFieldEditor, getter, setter, { i->i.asHexString }, { _, s->s.intValue(16) })
                            class FloatField(id : String, getter : ()->Float, setter : (Float)->Unit) : Field<Float>(id,
                                ::FloatFieldEditor, getter, setter,
                                ::float2String, { _, s -> string2Float(s) }) {

                            companion object{
                                fun float2String(f: Float) : String{
                                    val n = f.asIntBits
                                    val a = CharArray(4) { x -> ((n shr(24 - (x * 8))) and 255).c }
                                    return String(a)
                                }
                                fun string2Float(s : String) : Float{
                                    var i = 0
                                    for (a in 0..3) {
                                        try {
                                            i += s[a].i shl(24 - (a * 8))
                                        }
                                        catch (e: StringIndexOutOfBoundsException) {
                                            GameEngineI.logger.warn("Couldn't parse encoded float string $s length ${s.length}")
                                        }
                                    }
                                    return Float.fromBits(i)
                                }
                            }
                        }
                        class DoubleField(id : String, getter : ()->Double, setter : (Double)->Unit) : Field<Double>(id,
                            ::DoubleFieldEditor, getter, setter,
                            ::double2String, { _, s -> string2Float(s) }) {

                            companion object{
                                fun double2String(d: Double) : String{
                                    val n = d.asLongBits
                                    val a = CharArray(8) { x -> ((n shr(56 - (x * 8))) and 255).c }
                                    return String(a)
                                }
                                fun string2Float(s : String) : Double{
                                    var i = 0L
                                    for (a in 0..7) {
                                        try {
                                            i += s[a].i shl(56 - (a * 8))
                                        }
                                        catch (e: StringIndexOutOfBoundsException) {
                                            GameEngineI.logger.warn("Couldn't parse encoded double string $s length ${s.length}")
                                        }
                                    }
                                    return Double.fromBits(i)
                                }
                            }
                        }
                        class BooleanField(id : String, getter : ()->Boolean, setter : (Boolean)->Unit) : Field<Boolean>(id,
                            ::DefaultFieldEditor, getter, setter, { b->b.i.toString() }, { _, s->s.toBoolean() })
                            class Vec2Field(id : String, getter : ()->Vec2, setter : (Vec2)->Unit) : Field<Vec2>(id,
                                ::Vec2FieldEditor, getter, setter, { v->v.toString(",", FloatField.Companion::float2String) }, { _, s ->
                                try {
                                    Vec2.fromString(s, false, FloatField.Companion::string2Float)
                                }
                                catch (e: NumberFormatException) {
                                    Vec2()
                                }
                                }, { Vec2(it.x, it.y) })
                            class Vec3Field(id : String, getter : ()->Vec3, setter : (Vec3)->Unit) : Field<Vec3>(id,
                                ::Vec3FieldEditor, getter, setter, { v->v.toString(",", FloatField.Companion::float2String) }, { _, s->Vec3.fromString(s, false,
                                    FloatField.Companion::string2Float
                                ) }, { Vec3(it.x, it.y, it.z) })
                                    class Vec4Field(id : String, getter : ()->Vec4, setter : (Vec4)->Unit) : Field<Vec4>(id,
                                        ::Vec4FieldEditor, getter, setter, { v->v.toString(",", FloatField.Companion::float2String) }, { _, s->Vec4.fromString(s, false,
                                            FloatField.Companion::string2Float
                                        ) }, { Vec4(it.x, it.y, it.z, it.w) })
                                    class QuatField(id : String, getter : ()->Quat, setter : (Quat)->Unit) : Field<Quat>(id,
                                        ::QuatFieldEditor, getter, setter, { q->q.toString(",", FloatField.Companion::float2String) }, { _, s->Quat.fromString(s, false,
                                            FloatField.Companion::string2Float
                                        ) }, { Quat(it.w, it.x, it.y, it.z) })
                                    class GameObjectField<T : GameObject ? >(id : String, getter : ()->T, setter : (T)->Unit) : Field<T>(id,
                                        ::DefaultFieldEditor, getter, setter,
                                        Companion::serialise,
                                        Companion::parse
                                        ) {

                                    companion object{
                                        fun <T: GameObject ? > serialise(o: T) : String{
                                            return o ? .name ? : "Storable"
                                        }
                                        fun <T : GameObject ? > parse(c : Component, s : String) : T ? {
                                            return c.parent.objects ? .getAllObjects() ? .firstOrNull { it.name == s } as ? T
                                        }
                                    }
                                }
                                class CollectionField<T, C : Collection<T>>(id : String, getter : ()->C, setter : (C)->Unit, val separator : String, serialise : (T)->String, parse : (Component, String)->T ? , collectionConverter : (List<T>)->C, val subEditor : FieldCreator<T>) : Field<C>(id, { c, i, o, s, cb->CollectionFieldEditor(c, i, o, s, subEditor, cb) }, getter, setter, { it.joinToString(separator, transform = serialise) }, { c, s ->
                                    collectionConverter(s.split(separator).mapNotNull { parse(c, it) })
                                    })

                                    val components : Array<(GameObject)->Component> = arrayOf(
                                        ::TransformComponent,
                                        ::SpriteComponent,
                                        ::ColouredSpriteComponent,
                                        )

                                    val components2D : Array<(GameObject2D)->Component> = arrayOf(
                                        ::Collider2DComponent
                                    )
                                    */
    };
}