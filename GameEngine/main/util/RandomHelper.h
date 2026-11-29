#pragma once

#include <functional>

template<typename T, typename I>
I createMask(const std::function<bool(T&)> pred, const std::list<T>& values) {
	I i = 0;
	uint8_t pos = 0;
	for (T value : values) {
		if (pred(value)) i |= (1 << pos);
		pos++;
	}
	return i;
}


