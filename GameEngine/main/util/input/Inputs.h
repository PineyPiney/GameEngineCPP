#pragma once

#include <optional>

#include <glm/glm.hpp>

#include "ControlType.h"
#include "knm/KeyboardInput.h"
#include "knm/MouseInput.h"
#include "gamepads/GamepadInput.h"
#include "InputState.h"

namespace pge {

    class Window;

    class Inputs : public Deletable {

    public:

        Inputs();

        void addInput(Input* input);

        void input();

        template<typename I>
        I* getInput();

        bool getMod(uint8_t mod) const;

        uint8_t getMods() const;

        void setMods(uint8_t mods);

        void del() override;

    private:
        std::vector<Input*> inputs = {};
        uint8_t modStates = 0;
    };
}

template<typename I>
I* pge::Inputs::getInput() {
    for (Input* input : inputs) {
        if (I* i = dynamic_cast<I*>((input))) return i;
    }
    return NULL;
}
