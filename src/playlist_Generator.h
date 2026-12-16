#ifndef PLAYLIST_GENERATOR_H
#define PLAYLIST_GENERATOR_H
#pragma once

#include "song.h"


#include <vector>
#include <unordered_set>


class Playlist_Generator{
    public:

    // Generate playlist based on duration
    std::vector<Song>generateByDuration(const std::unordered_set<int>& candidateIDs, const std::vector<Song>& All_songs, int selected_duration );

    // Generate platlist based on song capacity
    std::vector<Song>generateByCount(const std::unordered_set<int>& candidateIDs, const std::vector<Song>& All_songs, int song_Max );


};

#endif