#pragma once

#include <string>

namespace pge {

	class ChannelFormat {

	private:
		const std::string name;
		int opengl;
		int bytes;

		ChannelFormat(const std::string name, int opengl, int bytes) : name(name), opengl(opengl), bytes(bytes) {}
		ChannelFormat(const ChannelFormat& other) = delete;

	public:

		const std::string getName() const { return name; }
		int getOpengl() const { return opengl; }
		int getBytes() const { return bytes; }

		bool operator==(const ChannelFormat& other) const {
			return this == &other;
		}
		static const ChannelFormat BYTE;
		static const ChannelFormat UBYTE;
		static const ChannelFormat SNORM8;
		static const ChannelFormat UNORM8;
		static const ChannelFormat SRGB8;
		static const ChannelFormat SHORT;
		static const ChannelFormat USHORT;
		static const ChannelFormat SNORM16;
		static const ChannelFormat UNORM16;
		static const ChannelFormat INT;
		static const ChannelFormat UINT;
		static const ChannelFormat H_FLOAT;
		static const ChannelFormat FLOAT;
		static const ChannelFormat UNORM565;
		static const ChannelFormat UNORM4444;
		static const ChannelFormat UNORM5551;
		static const ChannelFormat UNORM1010102;
		static const ChannelFormat UINT1010102;
		
		//Depth
		static const ChannelFormat UNORM24UINT8;
		static const ChannelFormat FLOAT32UINT8;
		static const ChannelFormat FLOAT111110;

		static const ChannelFormat* all[21];
	};
}
