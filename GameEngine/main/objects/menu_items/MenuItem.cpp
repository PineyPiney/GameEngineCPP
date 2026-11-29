#pragma once

#include "MenuItem.h"

pge::MenuItem::MenuItem(std::string name) : GameObject(name) {

}

void pge::MenuItem::init() {
    GameObject::init();
    setLayer(1);
}

void pge::MenuItem::os(glm::vec2& origin, glm::vec2& size) {
    setPosition(glm::vec3(origin, .0f));
    setScale(glm::vec3(size, 1.0f));
}
void pge::MenuItem::os(glm::vec3& origin, glm::vec2& size) {
    setPosition(origin);
    setScale(glm::vec3(size, 1.0f));
}



/*
abstract class MenuItem : Initialisable, Storable, Drawable, Shaded {

    override var visible: Boolean = true

    override val objects: MutableSet<ObjectCollection> = mutableSetOf()

    override val origin: Vec2 = Vec2()
    override val size: Vec2 = Vec2(1)

    open val shape: VertexShape = menuShape
    override var shader: Shader = opaqueColourShader
        set(value) {
            field = value
            uniforms = field.compileUniforms()
        }
    override var uniforms = Uniforms.default
        set(value) {
            field = value
            setUniforms()
        }

    override fun init() {
        uniforms = shader.compileUniforms()
    }

    override fun setUniforms(){
        uniforms.setMat4Uniform("model") { model }
    }

    override fun draw() {
        shader.use()
        shader.setUniforms(uniforms)

        shape.bindAndDraw()
    }

    fun relative(x: Number, y: Number) = origin + (size * Vec2(x, y))
    fun relative(pos: Vec2) = origin + (size * pos)

    override fun addTo(objects: ObjectCollection) {
        objects.guiItems.add(this)
    }

    override fun removeFrom(objects: ObjectCollection) {
        objects.guiItems.remove(this)
    }

    override fun delete() {
        for(it in objects) { it.guiItems.remove(this)}
    }

    companion object{
        val opaqueTextureShader: Shader = ShaderLoader.getShader(ResourceKey("vertex/menu"), ResourceKey("fragment/texture_opaque"))
        val transparentTextureShader: Shader = ShaderLoader.getShader(ResourceKey("vertex/menu"), ResourceKey("fragment/texture"))
        val opaqueColourShader: Shader = ShaderLoader.getShader(ResourceKey("vertex/menu"), ResourceKey("fragment/colour_opaque"))
        val translucentColourShader: Shader = ShaderLoader.getShader(ResourceKey("vertex/menu"), ResourceKey("fragment/colour"))
        val menuShape: VertexShape = VertexShape.cornerSquareShape2D
    }
}
*/