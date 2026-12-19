
#pragma once

#include <queue>
#include "../models/Song.hpp"
#include "../models/Playlist.hpp"
#include "PlayStrategy.hpp"

class CustomQueueStrategy : public PlayStrategy {
private:
    std::queue<Song*> customQueue;

public:
    void setPlaylist(Playlist* playlist) override {
        while (!customQueue.empty()) {
            customQueue.pop();
        }

        // Start with an empty custom queue.
    }

    bool hasNext() override {
        return !customQueue.empty();
    }

    Song* next() override {
        if (customQueue.empty()) {
            return nullptr;
        }

        Song* song = customQueue.front();
        customQueue.pop();

        return song;
    }

    bool hasPrevious() override {
        return false;
    }

    Song* previous() override {
        return nullptr;
    }

    void addToNext(Song* song) override {
        customQueue.push(song);
    }
};
