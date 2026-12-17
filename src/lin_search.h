#ifndef LIN_SEARCH_H
#define LIN_SEARCH_H

#include "filterMenu.h"
#include "song.h"

#include <string>
#include <unordered_set>
#include <vector>

// Returns songs whose name, artist, or tags contain the query (case-insensitive).
std::vector<Song> linearSearch(const std::vector<Song>& songs, const std::string& query);

// Returns IDs matching the playlist filters, scanning the songs linearly.
std::unordered_set<int> linearSearch(
    const std::vector<Song>& songs, const PlaylistFilters& filters);

// Adds a song by ID unless it is missing or already in the playlist.
bool addSongToPlaylist(const std::vector<Song>& songs, int songId, std::vector<Song>& playlist);

#endif
