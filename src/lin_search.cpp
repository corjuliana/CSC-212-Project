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
