#pragma once

#include "BlendFactor.h"
#include "BlendOp.h"

namespace pge {

	template<typename E>
	struct ColourAndAlpha {
		E rgb;
		E alpha;

		bool same() const { return rgb == alpha; }
	};

	struct Blending {
		ColourAndAlpha<const BlendFactor&> src = ColourAndAlpha<const BlendFactor&>(BlendFactor::SRC_ALPHA, BlendFactor::ONE);
		ColourAndAlpha<const BlendFactor&> dst = ColourAndAlpha<const BlendFactor&>(BlendFactor::ONE_MINUS_SRC_ALPHA, BlendFactor::ZERO);
		ColourAndAlpha<const BlendOp&> op = ColourAndAlpha<const BlendOp&>(BlendOp::ADD, BlendOp::ADD);

		Blending(
			const BlendFactor& rgbSrc = BlendFactor::SRC_ALPHA, const BlendFactor& alphaSrc = BlendFactor::SRC_ALPHA,
			const BlendFactor& rgbDst = BlendFactor::ONE_MINUS_SRC_ALPHA, const BlendFactor& alphaDst = BlendFactor::DST_ALPHA,
			const BlendOp& rgbOp = BlendOp::ADD, const BlendOp& alphaOp = BlendOp::MAX) :
			src(ColourAndAlpha<const BlendFactor&>(rgbSrc, alphaSrc)),
			dst(ColourAndAlpha<const BlendFactor&>(rgbDst, alphaDst)),
			op(ColourAndAlpha<const BlendOp&>(rgbOp, alphaOp)) {

		}

		bool factorsAreSame() const { return src.same() && dst.same(); }
		bool opsAreSame() const { return op.same(); }

	};
}
