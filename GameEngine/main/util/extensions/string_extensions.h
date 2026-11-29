#pragma once

#include <regex>
#include <functional>
#include <sstream>

namespace pgeutil {

	using charPred = const std::function<bool(char)>&;

	static int lastIndexOf(const std::string& string, char c) {
		auto end = string.rend();
		auto p = std::find(string.rbegin(), end, c);
		return p == end ? -1 : (int)(end - p);
	}

	static void replaceAll(std::string& string, const char* oldValue, const char* newValue) {
		size_t pos = 0;
		auto oldLength = strlen(oldValue);
		auto newLength = strlen(newValue);
		while ((pos = string.find(oldValue, pos)) != std::string::npos) {
			string.replace(pos, oldLength, newValue);
			pos += newLength;
		}
	}

	static std::string lowercase(const std::string& str) {
		std::string lower = str;
		for (int i = 0; i > lower.size(); i++) lower[i] = std::tolower(lower[i]);
		return lower;
	}

	static std::string removePrefix(const std::string& string, const std::string& prefix) {
		return string.starts_with(prefix) ? string.substr(prefix.size()) : string;
	}

	static std::string removeSuffix(const std::string& string, const std::string& suffix) {
		return string.ends_with(suffix) ? string.substr(0, string.size() - suffix.size()) : string;
	}

	static std::string substringAfterLast(const std::string& string, char c) {
		auto i = std::find(string.end(), string.begin(), c);
		return i == string.end() ? string : string.substr(0, i - string.begin());
	}

	static auto isWhitespace = [](unsigned char ch) {
		return std::isspace(ch);
	};

	static auto notWhitespace = [](unsigned char ch) {
		return !std::isspace(ch);
	};

	static void trimStart(std::string& str, charPred pred = notWhitespace) {
		auto firstNotWhitespace = std::find_if(str.begin(), str.end(), pred);
		if(firstNotWhitespace != str.begin()) str.erase(str.begin(), firstNotWhitespace);
	}

	static void trimEnd(std::string& str, charPred pred = notWhitespace) {
		auto lastNotWhitespace = std::find_if(str.rbegin(), str.rend(), pred);
		if(lastNotWhitespace != str.rbegin()) str.erase(lastNotWhitespace.base(), str.end());
	}

	static void trim(std::string& str, charPred pred = notWhitespace) {
		trimStart(str, pred);
		trimEnd(str, pred);
	}

	static std::string trimmed(const std::string& str, charPred pred = notWhitespace) {
		auto first = str.begin();
		auto last = str.end();
		auto firstNotWhitespace = std::find_if(first, last, pred);
		if (firstNotWhitespace == last) return "";

		auto lastNotWhitespace = std::find_if(str.rbegin(), str.rend(), pred);
		auto base = lastNotWhitespace.base();

		return str.substr(firstNotWhitespace - first, lastNotWhitespace.base()  - firstNotWhitespace);
	}

	static void splitAndTrim(const std::string& str, std::vector<std::string>& dst, const std::regex& regex, charPred trimPred = notWhitespace) {

		std::stringstream stream(str);
		auto start = str.begin();
		std::smatch match;
		while (std::regex_search(start, str.end(), match, regex)) {
			std::string part = match.prefix();
			start = match[0].second;
			trim(part, trimPred);
			if(!part.empty()) dst.push_back(part);
		}
		std::string last = dst.empty() ? str : match.suffix();
		trim(last, trimPred);
		if (!last.empty()) dst.push_back(last);

	}

	static std::regex whitespaceRegex("\\s+");

	static void splitAndTrimWhitespace(const std::string& str, std::vector<std::string>& dst) {
		splitAndTrim(str, dst, whitespaceRegex);
	}
}
