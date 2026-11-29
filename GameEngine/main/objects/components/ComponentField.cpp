#pragma once

#include <ostream>

#include "ComponentField.h"

pge::Field::Field(std::string id, FieldCreator editor, std::function<T()> getter, std::function<void(T)> setter, std::function<std::string(T)> serialise, std::function<T(Component, std::string)> parse, std::function<T(T)> copy) :
	id(id), editor(editor), getter(getter), setter(setter), serialise(serialise), parse(parse), copy(copy) {

}

void pge::Field::set(Component* component, std::string& value) {

}

void pge::Field::copyTo(Field& other) {

}


std::ostream& pge::Field::operator<<(std::ostream& str) {
	str << "ComponentField[" << id << ']';
	return str;
}
