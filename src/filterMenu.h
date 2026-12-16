#pragma once

#include <string>
#include <vector>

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