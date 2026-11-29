#pragma once

#include <algorithm>
#include <functional>
#include <vector>

namespace pgeutil {

	using std::vector;
	using std::function;

	template<typename A, typename B>
	static vector<B> map(const vector<A>& vec, const function<B(const A&)>& func) {
		vector<B> dst;
		dst.reserve(vec.size());
		for (const A& a : vec) dst.push_back(func(a));
		return dst;
	}
}