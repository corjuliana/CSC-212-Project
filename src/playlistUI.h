#ifndef PLAYLIST_UI_H
#define PLAYLIST_UI_H

#include "song.h"
#include "MusicIndex.h"

#include <vector>

// displays menu - user interface
void playlistMenu(const std::vector<Song>& all_Songs, MusicIndex& index);

// displays generated playlist
void displayPlaylist(const std::vector<Song>& playlist);




#endif