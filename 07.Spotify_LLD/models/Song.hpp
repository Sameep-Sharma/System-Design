#pragma once

#include<bits/stdc++.h>
using namespace std;

class Song {
private:
    string title;
    string artist;
    string filePath;
public:
    Song(string title, string artist, string filePath) : title(title), artist(artist), filePath(filePath) {}

    string getTitle() const {
        return title;
    }

    string getArtist() const {
        return artist;
    }

    string getFilePath() const {
        return filePath;
    }
};