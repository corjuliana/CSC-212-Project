

#pragma once
#include "song.h"
#include "filterMenu.h"

#include <unordered_map>
#include <unordered_set>
#include <vector>

class MusicIndex
{
private:
    std::unordered_map<std::string, std::unordered_set<int>> tagIndex; // genres
    std::unordered_map<std::string, std::unordered_set<int>> artistIndex; // artist

    std::string normalize(std::string text); // normalizes text

public:
    void buildIndex(const std::vector<Song>& songs);

    std::unordered_set<int> getSongsByTag(const std::string& tag);
    std::unordered_set<int> getSongsByArtist(const std::string& artist);

    // AND method (inclusions)
    std::unordered_set<int> intersect(
    const std::unordered_set<int>& set1,
    const std::unordered_set<int>& set2);

    
    // OR method (inclusions)
    std::unordered_set<int> unionSets(
        const std::unordered_set<int>& set1,
        const std::unordered_set<int>& set2);


    // NOT method (exclusions)
    std::unordered_set<int> difference(
        const std::unordered_set<int>& set1,
        const std::unordered_set<int>& set2);
};

//gets song IDs matching the user's selected filters
std::unordered_set<int>getCandidateSongs(const PlaylistFilters& filters, MusicIndex& index, const std::vector<Song>& All_songs);

