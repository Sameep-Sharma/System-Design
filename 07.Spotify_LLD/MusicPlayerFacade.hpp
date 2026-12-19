
#pragma once

#include <iostream>
#include <stdexcept>
#include <string>

#include "core/AudioEngine.hpp"
#include "models/Playlist.hpp"
#include "models/Song.hpp"

#include "device/IAudioOutputDevice.hpp"

#include "strategies/PlayStrategy.hpp"

#include "enums/DeviceType.hpp"
#include "enums/PlayStrategyType.hpp"

#include "managers/DeviceManager.hpp"
#include "managers/PlaylistManager.hpp"
#include "managers/StrategyManager.hpp"

class MusicPlayerFacade {
private:
    static MusicPlayerFacade* instance;

    AudioEngine* audioEngine;
    Playlist* loadedPlaylist;
    PlayStrategy* playStrategy;

    MusicPlayerFacade() {
        loadedPlaylist = nullptr;
        playStrategy = nullptr;
        audioEngine = new AudioEngine();
    }

public:
    static MusicPlayerFacade* getInstance() {
        if (!instance) {
            instance = new MusicPlayerFacade();
        }

        return instance;
    }

    void connectDevice(DeviceType deviceType) {
        DeviceManager::getInstance()->connect(deviceType);
    }

    void setPlayStrategy(PlayStrategyType strategyType) {
        playStrategy =
            StrategyManager::getInstance()->getStrategy(strategyType);
    }

    void loadPlaylist(const std::string& name) {
        if (!playStrategy) {
            throw std::runtime_error("Play strategy not set before loading.");
        }

        loadedPlaylist =
            PlaylistManager::getInstance()->getPlaylist(name);

        playStrategy->setPlaylist(loadedPlaylist);
    }

    void playSong(Song* song) {
        if (!DeviceManager::getInstance()->hasOutputDevice()) {
            throw std::runtime_error("No audio device connected.");
        }

        IAudioOutputDevice* device =
            DeviceManager::getInstance()->getOutputDevice();

        audioEngine->play(device, song);
    }

    void pauseSong(Song* song) {
        if (audioEngine->getCurrentSongTitle() != song->getTitle()) {
            throw std::runtime_error(
                "Cannot pause \"" + song->getTitle() +
                "\"; not currently playing."
            );
        }

        audioEngine->pause();
    }

    void playAllTracks() {
        if (!loadedPlaylist) {
            throw std::runtime_error("No playlist loaded.");
        }

        while (playStrategy->hasNext()) {
            Song* nextSong = playStrategy->next();

            IAudioOutputDevice* device =
                DeviceManager::getInstance()->getOutputDevice();

            audioEngine->play(device, nextSong);
        }

        std::cout << "Completed playlist: "
                  << loadedPlaylist->getPlaylistName() << "\n";
    }

    void playNextTrack() {
        if (!loadedPlaylist || !playStrategy) {
            throw std::runtime_error("Playlist or strategy not initialized.");
        }

        if (playStrategy->hasNext()) {
            Song* nextSong = playStrategy->next();

            IAudioOutputDevice* device =
                DeviceManager::getInstance()->getOutputDevice();

            audioEngine->play(device, nextSong);
        }
        else {
            std::cout << "Completed playlist: "
                      << loadedPlaylist->getPlaylistName() << "\n";
        }
    }

    void playPreviousTrack() {
        if (!loadedPlaylist || !playStrategy) {
            throw std::runtime_error("Playlist or strategy not initialized.");
        }

        if (playStrategy->hasPrevious()) {
            Song* prevSong = playStrategy->previous();

            IAudioOutputDevice* device =
                DeviceManager::getInstance()->getOutputDevice();

            audioEngine->play(device, prevSong);
        }
        else {
            std::cout << "No previous track available.\n";
        }
    }

    void enqueueNext(Song* song) {
        if (!playStrategy) {
            throw std::runtime_error("Play strategy not initialized.");
        }

        playStrategy->addToNext(song);
    }
};
