#include "MusicIndex.h"
#include <algorithm>
#include <cctype>


// Cleans artist and tag names before indexing or searching.
std::string MusicIndex::normalize(std::string text)
{
    // convert all letters to lowercase
    for(char& c : text)
    {
        c = std::tolower(c);
    }

    // remove front white space
    while(!text.empty() && std::isspace(text.front()))
    {
        text.erase(text.begin());
    }

    // remove trailing spaces
    while(!text.empty() && std::isspace(text.back()))
    {
        text.pop_back();
    }

    return text;
}



void MusicIndex::buildIndex(const std::vector<Song>& songs)
{
    for(const Song& song : songs)
    {
        artistIndex[normalize(song.artist)].insert(song.id);

        for(const std::string& tag :song.tags)
        {
            tagIndex[normalize(tag)].insert(song.id);
        }
    }
}

std::unordered_set<int> MusicIndex::getSongsByTag(
        const std::string& tag)
{
    return tagIndex[normalize(tag)];
}


std::unordered_set<int> MusicIndex::getSongsByArtist(
        const std::string& artist)
{
    return artistIndex[normalize(artist)];
}


// Intersection: AND, keeps only songs that satisfy all search criteria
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

// Union, keeps songs that satisfy either criteria
std::unordered_set<int> MusicIndex::unionSets(
    const std::unordered_set<int>& set1,
    const std::unordered_set<int>& set2)
{
    std::unordered_set<int> result = set1;

    for(int id : set2)
    {
        result.insert(id);
    }
    return result;
}


// Difference, removes excluded songs
std::unordered_set<int> MusicIndex::difference(
    const std::unordered_set<int>& set1,
    const std::unordered_set<int>& set2)
{
    std::unordered_set<int> result;

    for(int id : set1)
    {
        if(!set2.count(id))
        {
            result.insert(id);
        }
    }

    return result;
}



