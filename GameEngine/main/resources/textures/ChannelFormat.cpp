#pragma once

#include <glad/glad.h>

#include "ChannelFormat.h"

namespace pge {
	const ChannelFormat ChannelFormat::BYTE = ChannelFormat("BYTE", GL_BYTE, 1);
	const ChannelFormat ChannelFormat::UBYTE = ChannelFormat("UBYTE", GL_UNSIGNED_BYTE, 1);
	const ChannelFormat ChannelFormat::SNORM8 = ChannelFormat("SNORM8", GL_BYTE, 1);
	const ChannelFormat ChannelFormat::UNORM8 = ChannelFormat("UNORM8", GL_UNSIGNED_BYTE, 1);
	const ChannelFormat ChannelFormat::SRGB8 = ChannelFormat("SRGB8", GL_UNSIGNED_BYTE, 1);

	const ChannelFormat ChannelFormat::SHORT = ChannelFormat("SHORT", GL_SHORT, 2);
	const ChannelFormat ChannelFormat::USHORT = ChannelFormat("USHORT", GL_UNSIGNED_SHORT, 2);
	const ChannelFormat ChannelFormat::SNORM16 = ChannelFormat("SNORM16", GL_SHORT, 2);
	const ChannelFormat ChannelFormat::UNORM16 = ChannelFormat("UNORM16", GL_UNSIGNED_SHORT, 2);

	const ChannelFormat ChannelFormat::INT = ChannelFormat("INT", GL_INT, 4);
	const ChannelFormat ChannelFormat::UINT = ChannelFormat("UINT", GL_UNSIGNED_INT, 4);

	const ChannelFormat ChannelFormat::H_FLOAT = ChannelFormat("H_FLOAT", GL_HALF_FLOAT, 2);
	const ChannelFormat ChannelFormat::FLOAT = ChannelFormat("FLOAT", GL_FLOAT, 4);

	const ChannelFormat ChannelFormat::UNORM565 = ChannelFormat("UNORM565", GL_UNSIGNED_SHORT_5_6_5, 2);
	const ChannelFormat ChannelFormat::UNORM4444 = ChannelFormat("UNORM4444", GL_UNSIGNED_SHORT_4_4_4_4, 2);
	const ChannelFormat ChannelFormat::UNORM5551 = ChannelFormat("UNORM5551", GL_UNSIGNED_SHORT_5_5_5_1, 2);
	const ChannelFormat ChannelFormat::UNORM1010102 = ChannelFormat("UNORM1010102", GL_UNSIGNED_INT_10_10_10_2, 4);
	const ChannelFormat ChannelFormat::UINT1010102 = ChannelFormat("UINT1010102", GL_UNSIGNED_INT_10_10_10_2, 4);


	const ChannelFormat ChannelFormat::UNORM24UINT8 = ChannelFormat("UNORM24UINT8", GL_UNSIGNED_INT_24_8, 4);
	const ChannelFormat ChannelFormat::FLOAT32UINT8 = ChannelFormat("FLOAT32UINT8", GL_FLOAT_32_UNSIGNED_INT_24_8_REV, 8);
	const ChannelFormat ChannelFormat::FLOAT111110 = ChannelFormat("FLOAT111110", -1, 4);

	const ChannelFormat* ChannelFormat::all[21] = {
		&BYTE,
		&UBYTE,
		&SNORM8,
		&UNORM8,
		&SRGB8,
		&SHORT,
		&USHORT,
		&SNORM16,
		&UNORM16,
		&INT,
		&UINT,
		&H_FLOAT,
		&FLOAT,
		&UNORM565,
		&UNORM4444,
		&UNORM5551,
		&UNORM1010102,
		&UINT1010102,
		&UNORM24UINT8,
		&FLOAT32UINT8,
		&FLOAT111110
	};
}