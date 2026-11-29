#pragma once

#include "Transform.h"

class Transform3D : public Transform<glm::vec3, glm::vec3, glm::vec3> {
public:

    Transform3D(glm::vec3 position = glm::vec3(), glm::vec3 rotation = glm::vec3(), glm::vec3 scale = glm::vec3(1));


    virtual void translate(glm::vec3 move) override;
    virtual void rotate(R angle) override;
    virtual void scale(S mult) override;

    override fun translate(move: Vec3){
        position plusAssign move
        recalculateModel()
    }

    override fun rotate(angle: Vec3){
        rotation plusAssign angle
        recalculateModel()
    }

    override fun scale(mult: Vec3){
        scale timesAssign mult
        recalculateModel()
    }

    override fun recalculateModel(){
        model = I.translate(position)
            .rotate(rotation.x, Vec3(1, 0, 0))
            .rotate(rotation.y, Vec3(0, 1, 0))
            .rotate(rotation.z, Vec3(0, 0, 1))
            .scale(scale)
    }

    override fun copy(): Transform3D = Transform3D(position.copy(), rotation.copy(), scale.copy()).apply { recalculateModel() }

    companion object{
        val origin; get() = Transform3D()
    }
}