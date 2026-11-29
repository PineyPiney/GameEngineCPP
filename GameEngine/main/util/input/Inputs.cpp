#pragma once

#include "../../window/Window.h"
#include "../../Timer.h"

pge::Inputs::Inputs() {

}

void pge::Inputs::addInput(Input* input) {
    inputs.push_back(input);
}

void pge::Inputs::input() {
    for (Input* input : inputs) input->update();
}

bool pge::Inputs::getMod(uint8_t mod) const {
    return (modStates & mod) > 1;
}
uint8_t pge::Inputs::getMods() const {
    return modStates;
}

void pge::Inputs::setMods(uint8_t mods){
    modStates = mods;
}

void pge::Inputs::del() {
    for (auto input : inputs) {
        input->del();
    }
}