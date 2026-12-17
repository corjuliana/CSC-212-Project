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

//get songs matching user's selected criteria
std::unordered_set<int> getCandidateSongs(const PlaylistFilters& filters,MusicIndex& index,const std::vector<Song>& All_songs){
    //stores all eligible song IDs
    std::unordered_set<int> candidateIds;

    //tracks whether first group processed
    bool firstGroup = true;

    //go thru each filter group
    for (const FilterGroup& group : filters.groups){
    // skips empty groups
    if (group.filters.empty())
    {
        continue;
    }

    // stores songs matching this group
    std::unordered_set<int> groupIDs;

    bool firstFilter = true;
    // go through each filter in the group
    for (const Filter& filter : group.filters){
        std::unordered_set<int> matchingIDs;

        // find matching songs based on filter type
        if (filter.isArtist){
            matchingIDs = index.getSongsByArtist(filter.name);}

        else{
         matchingIDs = index.getSongsByTag(filter.name);}

        // first filter starts the group's results
        if (firstFilter){
            groupIDs = matchingIDs;
            firstFilter = false;}

        else{
        // AND: songs must match all filters in this group
        groupIDs = index.intersect(groupIDs, matchingIDs);}
    }

    // OR: combine results from different groups
    if (firstGroup){
        candidateIds = groupIDs;
        firstGroup = false;}

    else{
        candidateIds = index.unionSets(candidateIds, groupIDs);}
    }

    // if no inclusion groups selected, start with all songs
    if (firstGroup){
    for (const Song& song : All_songs){
    candidateIds.insert(song.id);}
    }

    // remove songs matching excluded genres or artists
    for (const Filter& filter : filters.exclusions){
        std::unordered_set<int> excludedIDs;

        if (filter.isArtist){
            excludedIDs = index.getSongsByArtist(filter.name);
        }

        else{
            excludedIDs = index.getSongsByTag(filter.name);
        }

        // NOT: removes excluded songs
        candidateIds = index.difference(candidateIds, excludedIDs);
    }

    return candidateIds;
}




