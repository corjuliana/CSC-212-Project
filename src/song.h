#pragma once

#include <string>
#include <vector>

// Contains song data
struct Song
{
    int id = -1;

    std::string name;
    std::string artist;

    int year = 0;
    int durationMS = 0;

    // the duration in seconds as an int. ignores the last couple miliseconds and is better for making public eyes easier
    int durrationS = durationMS / 1000;

    // vector will combine both genre & tags of song
    std::vector<std::string> tags;
};