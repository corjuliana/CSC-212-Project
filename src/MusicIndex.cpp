#include "MusicIndex.h"

void MusicIndex::buildIndex(const std::vector<Song>& songs)
{
    for(const Song& song : songs)
    {
        artistIndex[song.artist].insert(song.id);

        for(const std::string& tag :song.tags)
        {
            tagIndex[tag].insert(song.id);
        }
    }
}

std::unordered_set<int> MusicIndex::getSongsByTag(
        const std::string& tag)
{
    return tagIndex[tag];
}


std::unordered_set<int> MusicIndex::getSongsByArtist(
        const std::string& artist)
{
    return artistIndex[artist];
}


// Intersection, keeps only songs that satisfy all search criteria
std::unordered_set<int> MusicIndex::intersect(
    const std::unordered_set<int>& set1,
    const std::unordered_set<int>& set2)
{
    std::unordered_set<int> result;

    for(int id : set1)
    {
        if(set2.count(id))
        {
            result.insert(id);
        }
    }

    return result;
}

