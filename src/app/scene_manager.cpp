#include "app/scene_manager.h"

#include "display/display_driver.h"
#include "scenes/scene_base.h"

namespace {

bool isValidDuration(uint32_t durationMs) {
    return durationMs > 0;
}

}  // namespace

bool SceneManager::addScene(SceneBase* scene) {
    if (scene == nullptr || m_sceneCount >= kMaxScenes) {
        return false;
    }

    for (uint8_t i = 0; i < m_sceneCount; ++i) {
        if (m_scenes[i] == scene) {
            return true;
        }
    }

    m_scenes[m_sceneCount++] = scene;
    return true;
}

int8_t SceneManager::findSceneIndex(const SceneBase* scene) const {
    for (uint8_t i = 0; i < m_sceneCount; ++i) {
        if (m_scenes[i] == scene) {
            return static_cast<int8_t>(i);
        }
    }

    return -1;
}

// ---------------------------------------------------------
// SECTION: Core Switch Logic
// ---------------------------------------------------------
// 📘 Teach-mode:
// All transitions flow through this helper so lifecycle ordering
// stays consistent everywhere:
// 1) old scene onExit(...)
// 2) new scene onEnter(...)
bool SceneManager::switchToScene(SceneBase* nextScene,
                                 int8_t nextIndex,
                                 DisplayDriver& display,
                                 uint32_t nowMs) {
    if (nextScene == nullptr) {
        return false;
    }

    if (m_activeScene != nullptr) {
        m_activeScene->onExit(display, nowMs);
    }

    m_activeScene = nextScene;
    m_activeIndex = nextIndex;
    m_activeScene->onEnter(display, nowMs);
    return true;
}

bool SceneManager::switchTo(uint8_t sceneIndex, DisplayDriver& display, uint32_t nowMs) {
    if (sceneIndex >= m_sceneCount) {
        return false;
    }

    return switchToScene(m_scenes[sceneIndex], static_cast<int8_t>(sceneIndex), display, nowMs);
}

bool SceneManager::next(DisplayDriver& display, uint32_t nowMs) {
    if (m_sceneCount == 0) {
        return false;
    }

    if (m_activeIndex < 0) {
        return switchTo(0, display, nowMs);
    }

    const uint8_t nextIndex = static_cast<uint8_t>((m_activeIndex + 1) % m_sceneCount);
    return switchTo(nextIndex, display, nowMs);
}

void SceneManager::clearPlaylist() {
    m_playlistCount = 0;
    m_playlistIndex = -1;
    m_playlistEntryStartMs = 0;
    m_playlistRunning = false;
}

bool SceneManager::addPlaylistEntry(SceneBase* scene, uint32_t durationMs) {
    if (m_playlistCount >= kMaxPlaylistEntries || scene == nullptr || !isValidDuration(durationMs)) {
        return false;
    }

    if (findSceneIndex(scene) < 0) {
        return false;
    }

    m_playlist[m_playlistCount].scene = scene;
    m_playlist[m_playlistCount].durationMs = durationMs;
    ++m_playlistCount;
    return true;
}

bool SceneManager::startPlaylist(DisplayDriver& display, uint32_t nowMs) {
    if (m_playlistCount == 0) {
        return false;
    }

    m_playlistRunning = true;
    m_playlistIndex = 0;
    m_playlistEntryStartMs = nowMs;

    SceneBase* firstScene = m_playlist[0].scene;
    const int8_t firstIndex = findSceneIndex(firstScene);
    return switchToScene(firstScene, firstIndex, display, nowMs);
}

void SceneManager::advancePlaylist(DisplayDriver& display, uint32_t nowMs) {
    if (!m_playlistRunning || m_playlistCount == 0 || m_playlistIndex < 0) {
        return;
    }

    const PlaylistEntry& currentEntry = m_playlist[m_playlistIndex];
    if (nowMs - m_playlistEntryStartMs < currentEntry.durationMs) {
        return;
    }

    const uint8_t nextPlaylistIndex = static_cast<uint8_t>((m_playlistIndex + 1) % m_playlistCount);
    m_playlistIndex = static_cast<int8_t>(nextPlaylistIndex);
    m_playlistEntryStartMs = nowMs;

    SceneBase* nextScene = m_playlist[nextPlaylistIndex].scene;
    const int8_t nextSceneIndex = findSceneIndex(nextScene);
    switchToScene(nextScene, nextSceneIndex, display, nowMs);
}

void SceneManager::update(DisplayDriver& display, uint32_t nowMs) {
    advancePlaylist(display, nowMs);

    if (m_activeScene == nullptr) {
        return;
    }

    m_activeScene->update(display, nowMs);
}

uint8_t SceneManager::sceneCount() const {
    return m_sceneCount;
}

int8_t SceneManager::activeSceneIndex() const {
    return m_activeIndex;
}

uint8_t SceneManager::playlistCount() const {
    return m_playlistCount;
}

int8_t SceneManager::playlistIndex() const {
    return m_playlistIndex;
}
