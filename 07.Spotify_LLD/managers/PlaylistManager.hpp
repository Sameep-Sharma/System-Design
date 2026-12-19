
#pragma once

#include <iostream>
#include <string>
#include <map>
#include <stdexcept>

#include "../models/Playlist.hpp"
#include "../models/Song.hpp"

class PlaylistManager {
private:
    static PlaylistManager* instance;

    std::map<std::string, Playlist*> playlists;

    PlaylistManager() {}

public:
    static PlaylistManager* getInstance() {
        if (!instance) {
            instance = new PlaylistManager();
        }

        return instance;
    }

    void createPlaylist(const std::string& name) {
        if (playlists.count(name)) {
            throw std::runtime_error(
                "Playlist \"" + name + "\" already exists."
            );
        }

        playlists[name] = new Playlist(name);
    }

    void addSongToPlaylist(
        const std::string& playlistName,
        Song* song
    ) {
        if (!playlists.count(playlistName)) {
            throw std::runtime_error(
                "Playlist \"" + playlistName + "\" not found."
            );
        }

        playlists[playlistName]->addSongToPlaylist(song);
    }

    Playlist* getPlaylist(const std::string& name) {
        if (!playlists.count(name)) {
            throw std::runtime_error(
                "Playlist \"" + name + "\" not found."
            );
        }

        return playlists[name];
    }
};
