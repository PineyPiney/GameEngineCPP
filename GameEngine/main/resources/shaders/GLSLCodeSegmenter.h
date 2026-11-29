#pragma once

#include <string>
#include <vector>

#include "../../util/extensions/string_extensions.h"

namespace pge {
	struct GLSLCodeSegment;

	struct GLSLCodeSegment {
		std::string code;
		std::vector<GLSLCodeSegment> bracketContents;
		std::string comment;
	};

	class GLSLCodeSegmenter {

	private:
		std::string code;

	public:

		GLSLCodeSegmenter(std::string code) : code(code) {}

		bool macro, singleLineComment, multilineComment;
		std::string currentComment;

		int i, lastIndex;

		
		std::vector<GLSLCodeSegment> root = {};
		std::vector<std::vector<GLSLCodeSegment>*> segmentTree { &root };
		
		std::vector<GLSLCodeSegment>* getCurrentSegment() { return segmentTree.back(); }

		bool inComment() const { return singleLineComment || multilineComment; }

		void addSegment(bool isComment) {
			std::string contents = pgeutil::trimmed(code.substr(lastIndex, i - lastIndex));
			if (isComment) {
				currentComment += contents;
			}
			else if (!contents.empty()) {
				getCurrentSegment()->push_back(GLSLCodeSegment{contents, {}, currentComment});
				currentComment.clear();
			}
		}

		void addSegment() { addSegment(inComment()); }

		void segmentCode() {
			while (i < code.length()) {
				char c = code[i];
				switch (c) {
				case '\n':
					if (singleLineComment) {
						addSegment(true);
						singleLineComment = false;
						lastIndex = ++i;
					}
					else if (macro) {
						addSegment(false);
						macro = false;
						lastIndex = ++i;
					}
					else ++i;
					break;
				case ';':
					if (!inComment()) {
						addSegment(false);
					}
					lastIndex = ++i;
					break;
				case '/':
					if (code[i + 1] == '/' && !inComment()) {
						addSegment(false);
						singleLineComment = true;
						lastIndex = (i += 2);
					}
					else if (code[i + 1] == '*' && !multilineComment) {
						addSegment(singleLineComment);
						singleLineComment = false;
						multilineComment = true;
						lastIndex = (i += 2);
					}
					else i++;
					break;
				case '*':
					if (code[i + 1] == '/' && multilineComment) {
						addSegment(true);
						multilineComment = false;
						lastIndex = (i += 2);
					}
					else i++;
					break;
				case '{':
					if (!inComment()) {
						addSegment(false);
						auto& parent = getCurrentSegment()->back();
						segmentTree.push_back(&parent.bracketContents);
						lastIndex = ++i;
					}
					else i++;
					break;
				case '}':
					if (!inComment()) {
						addSegment(false);
						segmentTree.pop_back();
						lastIndex = ++i;
					}
					else i++;
					break;
				case '#':
					if (!inComment()) {
						macro = true;
						lastIndex = i++;
					}
					else i++;
					break;
				default:
					i++;
				}
			}
		}
	};
}
