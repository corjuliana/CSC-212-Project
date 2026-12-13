
#include <iostream>
#include <vector>
#include "MusicIndex.h"
#include "songReader.h"
#include "playlist_Generator.h"

// g++ main.cpp SongReader.cpp MusicIndex.cpp -o program

int main()
{
    // load songs from CSV
    SongReader reader;
    std::vector<Song> All_songs =
        reader.loadSongs("../data/Music Info.csv");

    std::cout << "Songs loaded: "
              << All_songs.size() << "\n";

    if (All_songs.empty())
    {
        std::cout << "No songs loaded. Check CSV path.\n";
        return 1;
    }

    // builf inverted index
    MusicIndex index;
    index.buildIndex(All_songs);

    // get matching rock
    std::unordered_set<int> candidateIDs =
        index.getSongsByTag("rock");

    std::cout << "Matching rock songs: "
              << candidateIDs.size() << "\n";

    // Create playlist generator
    Playlist_Generator generator;


    // TEST 1: Generate playlist by song count

    std::cout << "\n===== PLAYLIST BY COUNT =====\n";

    std::vector<Song> countPlaylist =
        generator.generateByCount(
            candidateIDs,
            All_songs,
            5
        );

    for (const Song& song : countPlaylist)
    {
        std::cout << song.name
                  << " - "
                  << song.artist
                  << "\n";
    }

    std::cout << "\nTotal songs: "
              << countPlaylist.size()
              << "\n";


    // generate playlist by duration

    std::cout << "\n===== PLAYLIST BY DURATION =====\n";

    std::vector<Song> durationPlaylist =
        generator.generateByDuration(
            candidateIDs,
            All_songs,
            30
        );

    long long totalDuration = 0;

    for (const Song& song : durationPlaylist)
    {
        std::cout << song.name
                  << " - "
                  << song.artist
                  << "\n";

        totalDuration += song.durationMS;
    }

    std::cout << "\nTotal songs: "
              << durationPlaylist.size()
              << "\n";

    std::cout << "Total duration: "
              << totalDuration / 60000.0
              << " minutes\n";


    return 0;
}
