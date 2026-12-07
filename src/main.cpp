#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>

#include <algorithm>

using namespace geode::prelude;

// How it works
// ------------
// GD sets up its resolution in CCDirector::updateScreenScale(CCSize screenSize):
// it derives the design resolution (e.g. 569x320 on 16:9) and the
// "screen scale" factors from the aspect ratio of the size it is given, then
// calls CCEGLView::setDesignResolutionSize(..., kResolutionExactFit).
//
// We hook that function and hand it a size with the target aspect ratio
// instead, so the game lays itself out exactly as it would on a real 3:2
// (or whatever) device. ExactFit then stretches that to the real screen,
// which is the "Stretch" mode. For "Letterbox" we patch the view's scale
// and viewport afterwards so the image keeps its proportions and is centred,
// with black bars filling the rest. Touch input is mapped through the same
// viewport/scale values, so taps stay aligned.

namespace {
    struct Config {
        bool enabled;
        float aspect;   // width / height
        bool letterbox;
    };

    Config readConfig() {
        auto mod = Mod::get();
        Config cfg{};
        cfg.enabled = mod->getSettingValue<bool>("enabled");
        cfg.letterbox = mod->getSettingValue<std::string>("mode") != "Stretch";

        auto preset = mod->getSettingValue<std::string>("aspect");
        if (preset == "4:3")        cfg.aspect = 4.f / 3.f;
        else if (preset == "16:10") cfg.aspect = 16.f / 10.f;
        else if (preset == "16:9")  cfg.aspect = 16.f / 9.f;
        else if (preset == "2:1")   cfg.aspect = 2.f;
        else if (preset == "Custom") {
            auto w = mod->getSettingValue<double>("custom-width");
            auto h = mod->getSettingValue<double>("custom-height");
            cfg.aspect = (w > 0 && h > 0) ? static_cast<float>(w / h) : 1.5f;
        }
        else cfg.aspect = 3.f / 2.f;

        return cfg;
    }

    // Largest rectangle with the given aspect ratio that fits inside `size`.
    CCSize fitAspect(CCSize const& size, float aspect) {
        if (size.width / size.height > aspect) {
            return { size.height * aspect, size.height }; // screen is wider: pillarbox
        }
        return { size.width, size.width / aspect };       // screen is taller: letterbox
    }

    // After GD has set an ExactFit design resolution (stretched over the whole
    // screen), switch to a uniform scale and centre the viewport.
    void applyLetterbox() {
        auto view = CCEGLView::get();
        if (!view) return;

        auto const design = view->m_obDesignResolutionSize;
        float const sx = view->m_fScaleX;
        float const sy = view->m_fScaleY;
        float const s = std::min(sx, sy);

        // Full stretched area, in the same units glViewport ends up using.
        float const fullW = design.width * sx;
        float const fullH = design.height * sy;
        float const newW = design.width * s;
        float const newH = design.height * s;

        auto& vp = view->m_obViewPortRect;
        vp.origin.x += (fullW - newW) / 2.f;
        vp.origin.y += (fullH - newH) / 2.f;
        vp.size = CCSize(newW, newH);

        view->m_fScaleX = s;
        view->m_fScaleY = s;
    }
}

class $modify(AspectDirector, CCDirector) {
    void updateScreenScale(CCSize size) {
        auto cfg = readConfig();
        if (!cfg.enabled || size.width <= 0.f || size.height <= 0.f) {
            CCDirector::updateScreenScale(size);
            return;
        }

        auto fake = fitAspect(size, cfg.aspect);
        log::info("updateScreenScale: real {}x{} -> fake {}x{}", size.width, size.height, fake.width, fake.height);

        CCDirector::updateScreenScale(fake);

        if (cfg.letterbox) {
            applyLetterbox();
        }

        // Re-apply the GL viewport/projection with the patched values.
        this->setProjection(m_eProjection);

        auto view = CCEGLView::get();
        if (view) {
            log::info(
                "design {}x{}, scale {}x{}, viewport ({}, {}) {}x{}",
                view->m_obDesignResolutionSize.width, view->m_obDesignResolutionSize.height,
                view->m_fScaleX, view->m_fScaleY,
                view->m_obViewPortRect.origin.x, view->m_obViewPortRect.origin.y,
                view->m_obViewPortRect.size.width, view->m_obViewPortRect.size.height
            );
        }
    }
};

// The game already ran its own screen setup before mods were loaded, so redo
// it once now (our hook kicks in). Mods load during the loading screen, so
// the main menu and everything after it is built at the new resolution.
$on_mod(Loaded) {
    Loader::get()->queueInMainThread([] {
        if (!Mod::get()->getSettingValue<bool>("enabled")) return;
        auto view = CCEGLView::get();
        if (!view) return;
        CCDirector::get()->updateScreenScale(view->getFrameSize());
    });
}
