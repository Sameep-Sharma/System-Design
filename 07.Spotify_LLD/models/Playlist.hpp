#include<bits/stdc++.h>
using namespace std;

class Playlist{
private:
  string playlistName;
  vector<Song*> songList;

public:
  Playlist(string name) : playlistName(name) {}

  string getPlaylistName() const {
      return playlistName;
  }

  const vector<Song*> getSongs(){
    return  songList;
  }

  int getSize(){
    return (int)songList.size();
  }
  void addSongtoPlaylist(Song* song) {
      songList.push_back(song);
  }

};