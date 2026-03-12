#pragma once

#include <Arduino.h>

class DisplayDriver;
class SceneBase;

class SceneManager {
public:
    static constexpr uint8_t kMaxScenes = 8;
    static constexpr uint8_t kMaxPlaylistEntries = 16;

    struct PlaylistEntry {
        SceneBase* scene = nullptr;
        uint32_t durationMs = 0;
    };

    bool addScene(SceneBase* scene);

    bool switchTo(uint8_t sceneIndex, DisplayDriver& display, uint32_t nowMs);
    bool next(DisplayDriver& display, uint32_t nowMs);

    void clearPlaylist();
    bool addPlaylistEntry(SceneBase* scene, uint32_t durationMs);
    bool startPlaylist(DisplayDriver& display, uint32_t nowMs);

    void update(DisplayDriver& display, uint32_t nowMs);

    uint8_t sceneCount() const;
    int8_t activeSceneIndex() const;
    uint8_t playlistCount() const;
    int8_t playlistIndex() const;

private:
    int8_t findSceneIndex(const SceneBase* scene) const;
    bool switchToScene(SceneBase* nextScene, int8_t nextIndex, DisplayDriver& display, uint32_t nowMs);
    void advancePlaylist(DisplayDriver& display, uint32_t nowMs);

    SceneBase* m_scenes[kMaxScenes] = {nullptr};
    uint8_t m_sceneCount = 0;
    int8_t m_activeIndex = -1;
    SceneBase* m_activeScene = nullptr;

    PlaylistEntry m_playlist[kMaxPlaylistEntries] = {};
    uint8_t m_playlistCount = 0;
    int8_t m_playlistIndex = -1;
    uint32_t m_playlistEntryStartMs = 0;
    bool m_playlistRunning = false;
};
