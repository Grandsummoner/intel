#pragma once
// MetaModule-only widget substitutes for Intel.
//
// Only included when building with -DMETAMODULE (see CMakeLists.txt in this
// folder). The VCV Rack build never sees this file.
//
// MetaModule draws Param/Jack/Light widgets itself (no NanoVG), so Intel's
// hand-drawn widgets can't render there. Each class below keeps the SAME NAME
// and the SAME public fields the construction code in Intel.cpp already sets,
// but uses the pattern proven on hardware by skyline-mm and the Spaces Command
// port: bundled-SVG jacks, plain VCVButton with a separate light child, and
// bundled-SVG knob.
//
// Known visual differences on device (cosmetic only, the DSP is identical):
//  - Octagon FX buttons and the 4-level fill-bar TRIG buttons become round
//    buttons with a light: on/off for the FX buttons, brightness = fill level
//    (1/4..4/4) for the TRIG buttons.
//  - The gradient meter bar becomes 10 segment lights (METER_SEG_LIGHT).
//  - FX knobs are bundled SvgKnob art at the original 6 mm size.
#include "plugin.hpp"

using namespace rack::componentlibrary;

struct IntelKnob : app::SvgKnob {
	IntelKnob() {
		minAngle = -0.83f * (float) M_PI;
		maxAngle = 0.83f * (float) M_PI;
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/IntelKnob.svg")));
	}
};

struct IntelPort : app::SvgPort {
	IntelPort() {
		setSvg(APP->window->loadSvg(asset::plugin(pluginInstance, "res/IntelJack.svg")));
	}
};
#define PJ301MPort IntelPort

struct IntelButton : VCVButton {  // DELAY / REVERB / SHIMMER / SYNC
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor color{};  // ignored on MetaModule (light colour is chosen per button)
};

struct IntelBarButton : VCVButton {  // TRIG rate-div / depth
	Module* mod = nullptr;
	int lightId = -1;
	NVGcolor color{};  // ignored on MetaModule
};

// Pulled into IntelWidget (see Intel.cpp): hands the button to the stock
// addParam(), then adds its light as a separate child at the button centre.
#define MM_WIDGET_ADDPARAM_OVERLOADS \
	using ModuleWidget::addParam; \
	void addParam(IntelButton* b) { \
		ModuleWidget::addParam(static_cast<app::SvgSwitch*>(b)); \
		if (b->lightId < 0) return; \
		Vec c = b->box.pos.plus(b->box.size.div(2.f)); \
		if (b->lightId == Intel::DELAY_LIGHT) \
			addChild(createLightCentered<MediumSimpleLight<YellowLight>>(c, b->mod, b->lightId)); \
		else if (b->lightId == Intel::REVERB_LIGHT) \
			addChild(createLightCentered<MediumSimpleLight<RedLight>>(c, b->mod, b->lightId)); \
		else if (b->lightId == Intel::SHIMMER_LIGHT) \
			addChild(createLightCentered<MediumSimpleLight<BlueLight>>(c, b->mod, b->lightId)); \
		else \
			addChild(createLightCentered<MediumSimpleLight<WhiteLight>>(c, b->mod, b->lightId)); \
	} \
	void addParam(IntelBarButton* b) { \
		ModuleWidget::addParam(static_cast<app::SvgSwitch*>(b)); \
		if (b->lightId < 0) return; \
		Vec c = b->box.pos.plus(b->box.size.div(2.f)); \
		bool isDepth = b->lightId == Intel::DEPTH1_LIGHT || b->lightId == Intel::DEPTH2_LIGHT \
			|| b->lightId == Intel::DEPTH3_LIGHT || b->lightId == Intel::DEPTH4_LIGHT; \
		if (isDepth) \
			addChild(createLightCentered<MediumSimpleLight<GreenLight>>(c, b->mod, b->lightId)); \
		else \
			addChild(createLightCentered<MediumSimpleLight<BlueLight>>(c, b->mod, b->lightId)); \
	}
