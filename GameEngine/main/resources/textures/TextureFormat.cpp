#pragma once

#include <glad/glad.h>
#include <vulkan/vulkan.h>

#include "TextureFormat.h"

namespace pge {
	const TextureFormat TextureFormat::R8("R8", GL_R8, GL_RED, ChannelFormat::UNORM8, VK_FORMAT_R8_UNORM, 1);
	const TextureFormat TextureFormat::R16("R16", GL_R16, GL_RED, ChannelFormat::UNORM16, VK_FORMAT_R16_UNORM, 2);
	const TextureFormat TextureFormat::R8S("R8S", GL_R8_SNORM, GL_RED, ChannelFormat::SNORM8, VK_FORMAT_R8_SNORM, 1);
	const TextureFormat TextureFormat::R16S("R16S", GL_R16_SNORM, GL_RED, ChannelFormat::SNORM16, VK_FORMAT_R16_SNORM, 2);
	const TextureFormat TextureFormat::R16F("R16F", GL_R16F, GL_RED, ChannelFormat::H_FLOAT, VK_FORMAT_R16_SFLOAT, 2);
	const TextureFormat TextureFormat::R32F("R32F", GL_R32F, GL_RED, ChannelFormat::FLOAT, VK_FORMAT_R32_SFLOAT, 4);
	const TextureFormat TextureFormat::R8I("R8I", GL_R8I, GL_RED_INTEGER, ChannelFormat::BYTE, VK_FORMAT_R8_SINT, 1);
	const TextureFormat TextureFormat::R8UI("R8UI", GL_R8UI, GL_RED_INTEGER, ChannelFormat::UBYTE, VK_FORMAT_R8_UINT, 1);
	const TextureFormat TextureFormat::R16I("R16I", GL_R16I, GL_RED_INTEGER, ChannelFormat::SHORT, VK_FORMAT_R16_SINT, 2);
	const TextureFormat TextureFormat::R16UI("R16UI", GL_R16UI, GL_RED_INTEGER, ChannelFormat::USHORT, VK_FORMAT_R16_UINT, 2);
	const TextureFormat TextureFormat::R32I("R32I", GL_R32I, GL_RED_INTEGER, ChannelFormat::INT, VK_FORMAT_R32_SINT, 4);
	const TextureFormat TextureFormat::R32UI("R32UI", GL_R32UI, GL_RED_INTEGER, ChannelFormat::UINT, VK_FORMAT_R32_UINT, 4);
	const TextureFormat TextureFormat::RG8("RG8", GL_RG8, GL_RG, ChannelFormat::UNORM8, VK_FORMAT_R8G8_UNORM, 2);
	const TextureFormat TextureFormat::RG16("RG16", GL_RG16, GL_RG, ChannelFormat::UNORM16, VK_FORMAT_R16G16_UNORM, 4);
	const TextureFormat TextureFormat::RG8S("RG8S", GL_RG8_SNORM, GL_RG, ChannelFormat::SNORM8, VK_FORMAT_R8G8_SNORM, 2);
	const TextureFormat TextureFormat::RG16S("RG16S", GL_RG16_SNORM, GL_RG, ChannelFormat::SNORM16, VK_FORMAT_R16G16_SNORM, 4);
	const TextureFormat TextureFormat::RG16F("RG16F", GL_R16F, GL_RG, ChannelFormat::H_FLOAT, VK_FORMAT_R16G16_SFLOAT, 4);
	const TextureFormat TextureFormat::RG32F("RG32F", GL_R32F, GL_RG, ChannelFormat::FLOAT, VK_FORMAT_R32G32_SFLOAT, 8);
	const TextureFormat TextureFormat::RG8I("RG8I", GL_RG8I, GL_RG_INTEGER, ChannelFormat::BYTE, VK_FORMAT_R8G8_SINT, 2);
	const TextureFormat TextureFormat::RG8UI("RG8UI", GL_RG8UI, GL_RG_INTEGER, ChannelFormat::UBYTE, VK_FORMAT_R8G8_UINT, 2);
	const TextureFormat TextureFormat::RG16I("RG16I", GL_RG16I, GL_RG_INTEGER, ChannelFormat::SHORT, VK_FORMAT_R16G16_SINT, 4);
	const TextureFormat TextureFormat::RG16UI("RG16UI", GL_RG16UI, GL_RG_INTEGER, ChannelFormat::USHORT, VK_FORMAT_R16G16_UINT, 4);
	const TextureFormat TextureFormat::RG32I("RG32I", GL_RG32I, GL_RG_INTEGER, ChannelFormat::INT, VK_FORMAT_R32G32_SINT, 8);
	const TextureFormat TextureFormat::RG32UI("RG32UI", GL_RG32UI, GL_RG_INTEGER, ChannelFormat::UINT, VK_FORMAT_R32G32_UINT, 8);
	const TextureFormat TextureFormat::RGB8("RGB8", GL_RGB8, GL_RGB, ChannelFormat::UNORM8, VK_FORMAT_R8G8B8_UNORM, 3);
	const TextureFormat TextureFormat::BGR8("BGR8", GL_RGB8, GL_BGR, ChannelFormat::UNORM8, VK_FORMAT_B8G8R8_UNORM, 3);
	const TextureFormat TextureFormat::RGB16("RGB16", GL_RGB16, GL_RGB, ChannelFormat::UNORM16, VK_FORMAT_R16G16B16_UNORM, 6);
	const TextureFormat TextureFormat::RGB8S("RGB8S", GL_RGB8_SNORM, GL_RGB, ChannelFormat::SNORM8, VK_FORMAT_R8G8B8_SNORM, 3);
	const TextureFormat TextureFormat::BGR8S("BGR8S", GL_RGB8_SNORM, GL_BGR, ChannelFormat::SNORM8, VK_FORMAT_B8G8R8_SNORM, 3);
	const TextureFormat TextureFormat::RGB16S("RGB16S", GL_RGB16_SNORM, GL_RGB, ChannelFormat::SNORM16, VK_FORMAT_R16G16B16_SNORM, 6);
	const TextureFormat TextureFormat::SRGB8("SRGB8", GL_SRGB8, GL_RGB, ChannelFormat::SRGB8, VK_FORMAT_R8G8B8_SRGB, 3);
	const TextureFormat TextureFormat::SBGR8("SBGR8", GL_SRGB8, GL_BGR, ChannelFormat::SRGB8, VK_FORMAT_B8G8R8_SRGB, 3);
	const TextureFormat TextureFormat::RGB16F("RGB16F", GL_RGB16F, GL_RGB, ChannelFormat::H_FLOAT, VK_FORMAT_R16G16B16_SFLOAT, 6);
	const TextureFormat TextureFormat::RGB32F("RGB32F", GL_RGB32F, GL_RGB, ChannelFormat::FLOAT, VK_FORMAT_R32G32B32_SFLOAT, 12);
	const TextureFormat TextureFormat::RGB8I("RGB8I", GL_RGB8I, GL_RGB_INTEGER, ChannelFormat::BYTE, VK_FORMAT_R8G8B8_SINT, 3);
	const TextureFormat TextureFormat::RGB8UI("RGB8UI", GL_RGB8UI, GL_RGB_INTEGER, ChannelFormat::UBYTE, VK_FORMAT_R8G8B8_UINT, 3);
	const TextureFormat TextureFormat::BGR8I("BGR8I", GL_RGB8I, GL_BGR_INTEGER, ChannelFormat::BYTE, VK_FORMAT_B8G8R8_SINT, 3);
	const TextureFormat TextureFormat::BGR8UI("BGR8UI", GL_RGB8UI, GL_BGR_INTEGER, ChannelFormat::UBYTE, VK_FORMAT_B8G8R8_UINT, 3);
	const TextureFormat TextureFormat::RGB16I("RGB16I", GL_RGB16I, GL_RGB_INTEGER, ChannelFormat::SHORT, VK_FORMAT_R16G16B16_SINT, 6);
	const TextureFormat TextureFormat::RGB16UI("RGB16UI", GL_RGB16UI, GL_RGB_INTEGER, ChannelFormat::USHORT, VK_FORMAT_R16G16B16_UINT, 6);
	const TextureFormat TextureFormat::RGB32I("RGB32I", GL_RGB32I, GL_RGB_INTEGER, ChannelFormat::INT, VK_FORMAT_R32G32B32_SINT, 12);
	const TextureFormat TextureFormat::RGB32UI("RGB32UI", GL_RGB32UI, GL_RGB_INTEGER, ChannelFormat::UINT, VK_FORMAT_R32G32B32_UINT, 12);
	const TextureFormat TextureFormat::RGB565("RGB565", GL_RGB565, GL_RGB, ChannelFormat::UNORM565, VK_FORMAT_R5G6B5_UNORM_PACK16, 2);
	const TextureFormat TextureFormat::R11G11B10F("R11G11B10F", GL_R11F_G11F_B10F, GL_RGB, ChannelFormat::FLOAT111110, VK_FORMAT_B10G11R11_UFLOAT_PACK32, 4);
	const TextureFormat TextureFormat::RGBA8("RGBA8", GL_RGBA8, GL_RGBA, ChannelFormat::UNORM8, VK_FORMAT_R8G8B8A8_UNORM, 4);
	const TextureFormat TextureFormat::BGRA8("BGRA8", GL_RGBA8, GL_BGRA, ChannelFormat::UNORM8, VK_FORMAT_B8G8R8A8_UNORM, 4);
	const TextureFormat TextureFormat::RGBA16("RGBA16", GL_RGBA16, GL_RGBA, ChannelFormat::UNORM16, VK_FORMAT_R16G16B16A16_UNORM, 8);
	const TextureFormat TextureFormat::RGBA8S("RGBA8S", GL_RGBA8_SNORM, GL_RGBA, ChannelFormat::SNORM8, VK_FORMAT_R8G8B8A8_SNORM, 4);
	const TextureFormat TextureFormat::BGRA8S("BGRA8S", GL_RGBA8_SNORM, GL_BGRA, ChannelFormat::SNORM8, VK_FORMAT_B8G8R8A8_SNORM, 4);
	const TextureFormat TextureFormat::RGBA16S("RGBA16S", GL_RGBA16_SNORM, GL_RGBA, ChannelFormat::SNORM16, VK_FORMAT_R16G16B16A16_SNORM, 8);
	const TextureFormat TextureFormat::SRGBA8("SRGBA8", GL_SRGB8_ALPHA8, GL_RGBA, ChannelFormat::SRGB8, VK_FORMAT_R8G8B8A8_SRGB, 4);
	const TextureFormat TextureFormat::SBGRA8("SBGRA8", GL_SRGB8_ALPHA8, GL_BGRA, ChannelFormat::SRGB8, VK_FORMAT_B8G8R8A8_SRGB, 4);
	const TextureFormat TextureFormat::RGBA16F("RGBA16F", GL_RGBA16F, GL_RGBA, ChannelFormat::H_FLOAT, VK_FORMAT_R16G16B16A16_SFLOAT, 8);
	const TextureFormat TextureFormat::RGBA32F("RGBA32F", GL_RGBA32F, GL_RGBA, ChannelFormat::FLOAT, VK_FORMAT_R32G32B32A32_SFLOAT, 16);
	const TextureFormat TextureFormat::RGBA8I("RGBA8I", GL_RGBA8I, GL_RGBA_INTEGER, ChannelFormat::BYTE, VK_FORMAT_R8G8B8A8_SINT, 4);
	const TextureFormat TextureFormat::RGBA8UI("RGBA8UI", GL_RGBA8UI, GL_RGBA_INTEGER, ChannelFormat::UBYTE, VK_FORMAT_R8G8B8A8_UINT, 4);
	const TextureFormat TextureFormat::BGRA8I("BGRA8I", GL_RGBA8I, GL_BGRA_INTEGER, ChannelFormat::BYTE, VK_FORMAT_B8G8R8A8_SINT, 4);
	const TextureFormat TextureFormat::BGRA8UI("BGRA8UI", GL_RGBA8UI, GL_BGRA_INTEGER, ChannelFormat::UBYTE, VK_FORMAT_B8G8R8A8_UINT, 4);
	const TextureFormat TextureFormat::RGBA16I("RGBA16I", GL_RGBA16I, GL_RGBA_INTEGER, ChannelFormat::SHORT, VK_FORMAT_R16G16B16A16_SINT, 8);
	const TextureFormat TextureFormat::RGBA16UI("RGBA16UI", GL_RGBA16UI, GL_RGBA_INTEGER, ChannelFormat::USHORT, VK_FORMAT_R16G16B16A16_UINT, 8);
	const TextureFormat TextureFormat::RGBA32I("RGBA32I", GL_RGBA32I, GL_RGBA_INTEGER, ChannelFormat::INT, VK_FORMAT_R32G32B32A32_SINT, 16);
	const TextureFormat TextureFormat::RGBA32UI("RGBA32UI", GL_RGBA32UI, GL_RGBA_INTEGER, ChannelFormat::UINT, VK_FORMAT_R32G32B32A32_UINT, 16);
	const TextureFormat TextureFormat::RGBA4("RGBA4", GL_RGBA4, GL_RGBA, ChannelFormat::UNORM4444, VK_FORMAT_R4G4B4A4_UNORM_PACK16, 2);
	const TextureFormat TextureFormat::RGB5_A1("RGB5_A1", GL_RGB5_A1, GL_RGBA, ChannelFormat::UNORM5551, VK_FORMAT_B5G5R5A1_UNORM_PACK16, 2);
	const TextureFormat TextureFormat::RGB10A2("RGB10A2", GL_RGB10_A2, GL_RGBA, ChannelFormat::UNORM1010102, VK_FORMAT_A2R10G10B10_UNORM_PACK32, 4);
	const TextureFormat TextureFormat::BGR10A2("BGR10A2", GL_RGB10_A2, GL_BGRA, ChannelFormat::UNORM1010102, VK_FORMAT_A2B10G10R10_UNORM_PACK32, 4);
	const TextureFormat TextureFormat::RGB10A2UI("RGB10A2UI", GL_RGB10_A2UI, GL_RGBA_INTEGER, ChannelFormat::UINT1010102, VK_FORMAT_A2R10G10B10_UINT_PACK32, 4);
	// Depth and Stencil Format
	const TextureFormat TextureFormat::DEPTH16("DEPTH16", GL_DEPTH_COMPONENT16, GL_DEPTH_COMPONENT, ChannelFormat::USHORT, VK_FORMAT_D16_UNORM, 2);
	const TextureFormat TextureFormat::DEPTH24("DEPTH24", GL_DEPTH_COMPONENT24, GL_DEPTH_COMPONENT, ChannelFormat::UINT, -1, 3);
	const TextureFormat TextureFormat::DEPTH32("DEPTH32", GL_DEPTH_COMPONENT32, GL_DEPTH_COMPONENT, ChannelFormat::UINT, -1, 4);
	const TextureFormat TextureFormat::DEPTH32F("DEPTH32F", GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, ChannelFormat::FLOAT, VK_FORMAT_D32_SFLOAT, 4);
	const TextureFormat TextureFormat::STENCIL8("STENCIL8", GL_STENCIL_INDEX8, GL_STENCIL_INDEX, ChannelFormat::UBYTE, VK_FORMAT_S8_UINT, 1);
	const TextureFormat TextureFormat::DEPTH24_STENCIL8("DEPTH24_STENCIL8", GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL, ChannelFormat::UNORM24UINT8, VK_FORMAT_D24_UNORM_S8_UINT, 4);
	const TextureFormat TextureFormat::DEPTH32F_STENCIL8U("DEPTH32F_STENCIL8U", GL_DEPTH32F_STENCIL8, GL_DEPTH_STENCIL, ChannelFormat::FLOAT32UINT8, VK_FORMAT_D32_SFLOAT_S8_UINT, 8);

	const TextureFormat* TextureFormat::all[74] = {
		&R8,
		&R16,
		&R8S,
		&R16S,
		&R16F,
		&R32F,
		&R8I,
		&R8UI,
		&R16I,
		&R16UI,
		&R32I,
		&R32UI,
		&RG8,
		&RG16,
		&RG8S,
		&RG16S,
		&RG16F,
		&RG32F,
		&RG8I,
		&RG8UI,
		&RG16I,
		&RG16UI,
		&RG32I,
		&RG32UI,
		&RGB8,
		&BGR8,
		&RGB16,
		&RGB8S,
		&BGR8S,
		&RGB16S,
		&SRGB8,
		&SBGR8,
		&RGB16F,
		&RGB32F,
		&RGB8I,
		&RGB8UI,
		&BGR8I,
		&BGR8UI,
		&RGB16I,
		&RGB16UI,
		&RGB32I,
		&RGB32UI,
		&RGB565,
		&R11G11B10F,
		&RGBA8,
		&BGRA8,
		&RGBA16,
		&RGBA8S,
		&BGRA8S,
		&RGBA16S,
		&SRGBA8,
		&SBGRA8,
		&RGBA16F,
		&RGBA32F,
		&RGBA8I,
		&RGBA8UI,
		&BGRA8I,
		&BGRA8UI,
		&RGBA16I,
		&RGBA16UI,
		&RGBA32I,
		&RGBA32UI,
		&RGBA4,
		&RGB5_A1,
		&RGB10A2,
		&BGR10A2,
		&RGB10A2UI,
		&DEPTH16,
		&DEPTH24,
		&DEPTH32,
		&DEPTH32F,
		&STENCIL8,
		&DEPTH24_STENCIL8,
		&DEPTH32F_STENCIL8U,
	};
}