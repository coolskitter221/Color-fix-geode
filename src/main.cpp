#include <Geode/Geode.hpp>
#include <Geode/modify/EffectGameObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

class $modify(CFEffectGameObject, EffectGameObject) {
    void triggerObject(GJBaseGameLayer* layer, int p1, gd::vector<int> const* p2) {
        if (Mod::get()->getSettingValue<bool>("enabled")) {
            const char* key = nullptr;
            switch (m_objectID) {
                case 2916: key = "block-grayscale"; break;
                case 2917: key = "block-sepia"; break;
                case 2918: key = "block-invert"; break;
                case 2919: key = "block-hue"; break;
                case 2920: key = "block-edit-color"; break;
                default: break;
            }
            if (key && Mod::get()->getSettingValue<bool>(key)) {
                return; // skip the effect, keep original colors
            }
        }
        EffectGameObject::triggerObject(layer, p1, p2);
    }
};

class $modify(CFPlayLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        if (!Mod::get()->getSettingValue<bool>("enabled")) return;
        if (!Mod::get()->getSettingValue<bool>("true-tone")) return;

        float w = static_cast<float>(
            Mod::get()->getSettingValue<double>("true-tone-warmth"));
        w = std::clamp(w, 0.f, 1.f);

        // Multiply tint: kurangi hijau dan biru sedikit = putih lebih hangat
        auto tint = CCLayerColor::create(ccc4(
            255,
            static_cast<GLubyte>(255.f - 40.f * w),
            static_cast<GLubyte>(255.f - 90.f * w),
            255
        ));
        tint->setBlendFunc({GL_DST_COLOR, GL_ZERO});
        tint->setID("true-tone"_spr);
        this->addChild(tint, 10);
    }
};
