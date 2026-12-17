#include "lin_search.h"

#include <algorithm>
#include <cctype>

static std::string normalize(std::string text) {
    for (char& character : text) {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character)));
    }

    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.front()))) {
        text.erase(text.begin());
    }

    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) {
        text.pop_back();
    }

    return text;
}

static bool matchesFilter(const Song& song, const Filter& filter) {
    if (filter.isArtist) {
        return normalize(song.artist) == normalize(filter.name);
    }

    return std::any_of(song.tags.begin(), song.tags.end(), [&filter](const std::string& tag) {
        return normalize(tag) == normalize(filter.name);
    });
}

std::vector<Song> linearSearch(const std::vector<Song>& songs, const std::string& query) {
    std::vector<Song> matches;
    const std::string normalizedQuery = normalize(query);
    if (normalizedQuery.empty()) {
        return matches;
    }

    for (const Song& song : songs) {

        bool matchesSong = normalize(song.name).find(normalizedQuery) != std::string::npos
            || normalize(song.artist).find(normalizedQuery) != std::string::npos;

        for (const std::string& tag : song.tags) {
            if (normalize(tag).find(normalizedQuery) != std::string::npos) {
                matchesSong = true;
                break;
            }
        }

        if (matchesSong) {
            matches.push_back(song);
        }
    }

    return matches;
}

std::unordered_set<int> linearSearch(
    const std::vector<Song>& songs, const PlaylistFilters& filters) {
    const bool hasInclusions = std::any_of(
        filters.groups.begin(), filters.groups.end(),
        [](const FilterGroup& group) { return !group.filters.empty(); });
    std::unordered_set<int> matchingIds;
    std::unordered_set<int> excludedIds;

    for (const Song& song : songs) {
        bool matchesInclusions = !hasInclusions;
        for (const FilterGroup& group : filters.groups) {
            if (!group.filters.empty() &&
                std::all_of(group.filters.begin(), group.filters.end(),
                            [&song](const Filter& filter) {
                                return matchesFilter(song, filter);
                            })) {
                matchesInclusions = true;
                break;
            }
        }

        if (matchesInclusions) {
            matchingIds.insert(song.id);
        }

        if (std::any_of(filters.exclusions.begin(), filters.exclusions.end(),
                        [&song](const Filter& filter) {
                            return matchesFilter(song, filter);
                        })) {
            excludedIds.insert(song.id);
        }
    }

    for (int excludedId : excludedIds) {
        matchingIds.erase(excludedId);
    }

    return matchingIds;
}

bool addSongToPlaylist(const std::vector<Song>& songs, int songId, std::vector<Song>& playlist)
{
    const auto song = std::find_if(songs.begin(), songs.end(), [songId](const Song& candidate) {
        return candidate.id == songId;
    });

    if (song == songs.end()) {
        return false;
    }

    const auto alreadyAdded = std::find_if(
        playlist.begin(), playlist.end(), [songId](const Song& candidate) {
            return candidate.id == songId;
        });

    if (alreadyAdded != playlist.end()) {
        return false;
    }

    playlist.push_back(*song);
    return true;
}
