#include <Arduino.h>

#include "app/scene_manager.h"
#include "display/display_driver.h"
#include "scenes/scene_arrow.h"
#include "scenes/scene_blank.h"
#include "scenes/scene_bounce.h"
#include "scenes/scene_corner_test.h"
#include "scenes/scene_heart.h"
#include "scenes/scene_text_short.h"

namespace {

// ---------------------------------------------------------
// SECTION: V1 Playlist Durations
// ---------------------------------------------------------
constexpr uint32_t kSceneDurationMs = 10000;
constexpr uint32_t kBlankDurationMs = 3000;

// ---------------------------------------------------------
// SECTION: App Singletons
// ---------------------------------------------------------
DisplayDriver g_display;
SceneManager g_sceneManager;

// Marathon playlist scenes.
SceneBlank g_sceneBlank;
SceneHeart g_sceneHeart;
SceneArrow g_sceneArrow;
SceneTextShort g_sceneTextGo(SceneTextShort::Message::GO);
SceneTextShort g_sceneTextAllez(SceneTextShort::Message::ALLEZ);

// Development/debug scenes kept available.
SceneCornerTest g_sceneCornerTest;
SceneBounce g_sceneBounce;

bool registerScenes() {
    return g_sceneManager.addScene(&g_sceneBlank) &&
           g_sceneManager.addScene(&g_sceneHeart) &&
           g_sceneManager.addScene(&g_sceneArrow) &&
           g_sceneManager.addScene(&g_sceneTextGo) &&
           g_sceneManager.addScene(&g_sceneTextAllez) &&
           g_sceneManager.addScene(&g_sceneCornerTest) &&
           g_sceneManager.addScene(&g_sceneBounce);
}

bool buildDefaultPlaylist() {
    g_sceneManager.clearPlaylist();

    // ---------------------------------------------------------
    // SECTION: Marathon-Friendly Default Loop
    // ---------------------------------------------------------
    // Pattern:
    // scene 10s -> blank 3s -> next scene.
    return g_sceneManager.addPlaylistEntry(&g_sceneHeart, kSceneDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneBlank, kBlankDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneArrow, kSceneDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneBlank, kBlankDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneTextGo, kSceneDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneBlank, kBlankDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneTextAllez, kSceneDurationMs) &&
           g_sceneManager.addPlaylistEntry(&g_sceneBlank, kBlankDurationMs);
}

void setupScenes(uint32_t nowMs) {
    if (!registerScenes()) {
        Serial.println("Scene registration failed.");
        return;
    }

    if (!buildDefaultPlaylist()) {
        Serial.println("Playlist build failed.");
        return;
    }

    if (!g_sceneManager.startPlaylist(g_display, nowMs)) {
        Serial.println("Playlist start failed.");
    }
}

}  // namespace

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("====================================");
    Serial.println("vest2.0 V1 marathon playlist mode");
    Serial.println("GPIO map: panelTop=27, panelBottom=12");
    Serial.println("Playlist: Heart, Arrow, GO, ALLEZ");
    Serial.println("Pattern: 10s scene + 3s blank");
    Serial.println("====================================");

    g_display.begin();

    const uint32_t nowMs = millis();
    setupScenes(nowMs);
}

void loop() {
    const uint32_t nowMs = millis();
    g_sceneManager.update(g_display, nowMs);
}
