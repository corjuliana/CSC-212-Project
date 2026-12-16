#ifndef PLAYLIST_UI_H
#define PLAYLIST_UI_H

#include "song.h"
#include "MusicIndex.h"

#include <vector>
#include <string>
#include <unordered_set>


// Stores tag or artist
struct Filter {

    std::string name;
    bool isArtist = false;
};

// stores filters that must all match (AND)
struct FilterGroup{

    std::vector<Filter> filters;
};

//stores all the user's selected filters
struct PlaylistFilters{

    std::vector<FilterGroup> groups;
    std::vector<Filter> exclusions;
};

// allows user to select and edit playlist filters
PlaylistFilters filterMenu();




// displays menu - user interface
void playlistMenu(const std::vector<Song>& all_Songs, MusicIndex& index);

// displays generated playlist
void displayPlaylist(const std::vector<Song>& playlist);




#endif