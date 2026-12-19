
#pragma once

#include <string>
#include <vector>

#include "Song.hpp"

class Playlist {
private:
    std::string playlistName;
    std::vector<Song*> songList;

public:
    Playlist(const std::string& name)
        : playlistName(name) {}

    std::string getPlaylistName() const {
        return playlistName;
    }

    const std::vector<Song*>& getSongs() const {
        return songList;
    }

    int getSize() const {
        return static_cast<int>(songList.size());
    }

    void addSongToPlaylist(Song* song) {
        songList.push_back(song);
    }
};
