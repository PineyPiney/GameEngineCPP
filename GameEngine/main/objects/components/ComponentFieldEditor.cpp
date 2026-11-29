#pragma once

#include "ComponentFieldEditor.h"

pge::FieldEditor::FieldEditor(Component component, std::string fullId, glm::vec2 origin, glm::vec2 size): MenuItem("FieldEditor"), fullId(fullId), field(*component.getField<F>(removeIDCollectionNumber())) {
    id = fullId.substr(fullId.find_last_of('.') + 1);

    os(origin, size);
}

void pge::FieldEditor::init() {
    MenuItem::init();
    update();
}

std::string pge::FieldEditor::removeIDCollectionNumber() {
    return id.substr(0, id.find('#'));
}