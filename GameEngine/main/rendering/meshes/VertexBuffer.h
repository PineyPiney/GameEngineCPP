#pragma once

#include <map>

#include "VertexAttribute.h"

#include "../../objects/Deletable.h"

namespace pge {

	using offsets = std::map<const VertexAttribute*, int>;

	struct VertexBufferData {
		void* data;
		int64_t dataSize;
		offsets attributes;

		int getStride() const {
			int stride = 0;
			for (auto& [attrib, offset] : attributes) {
				stride = std::max(stride, offset + attrib->getBytes());
			}
			return stride;
		}
	};

	class VertexBuffer : public Deletable {
	public:
		int stride;
		offsets attributes;

		VertexBuffer(int stride, const offsets& attributes) : stride(stride), attributes(attributes) {}

		bool hasAttribute(const VertexAttribute* attrib) const { return attributes.contains(attrib); }

		virtual void* getData(int64_t* size) const = 0;

		void* getAttribute(const VertexAttribute* attrib, int* size) const {
			int64_t bufferSize;
			void* data = getData(&bufferSize);
			if (!attributes.contains(attrib)) {
				*size = 0;
				return NULL;
			}
			*size = bufferSize / stride;
			int attribSize = attrib->getBytes();

			// If this is the only attribute then there's no point copying all the attribute data to new memory
			if (attribSize == stride) return data;

			int step = (int) attributes.find(attrib)->second;
			void* attribData = malloc(*size * attribSize);
			for (int i = 0; i < *size; i++) {
				std::memcpy((unsigned char*) attribData + (i * attribSize), (unsigned char*) data + (i * stride + step), attribSize);
			}
			free(data);
			return attribData;
		}

		template<typename V>
		std::vector<V> getAttributeVector(const VertexAttribute* attrib) const {
			int64_t bufferSize;
			void* data = getData(&bufferSize);
			if (!attributes.contains(attrib)) {
				free(data);
				return std::vector<V>{};
			}
			int vectorSize = bufferSize / stride;

			int attribSize = attrib->getBytes();
			// If this is the only attribute then the data can all be copied in one go
			if (attribSize == stride) {
				std::vector<V> vector((V*) data, ((V*) data) + vectorSize);
				free(data);
				return vector;
			}

			int step = (int)attributes.find(attrib)->second;
			void* attribData = malloc(vectorSize * attribSize);
			std::vector<V> vector;
			vector.reserve(vectorSize);
			for (int i = 0; i < vectorSize; i++) {
				auto index = (unsigned char*)data + (i * stride + step);
				vector.push_back(*((V*)index));
			}
			free(data);
			return vector;
		}
	};
}