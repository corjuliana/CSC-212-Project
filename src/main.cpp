
#include <iostream>
#include <vector>
#include "MusicIndex.h"
#include "songReader.h"

// g++ main.cpp SongReader.cpp MusicIndex.cpp -o program

int main()
{
    SongReader reader;

    std::vector<Song> songs =
        reader.loadSongs("../data/Music Info.csv");

    std::cout << "Songs loaded: "
              << songs.size()
              << std::endl;

    MusicIndex index;

    index.buildIndex(songs);
    
    auto rockSongs =
        index.getSongsByTag("rock");

    auto countrySongs =
        index.getSongsByTag("country");

    std::cout << "Rock songs: "
              << rockSongs.size()
              << std::endl;

    std::cout << "Country songs: "
              << countrySongs.size()
              << std::endl;

    auto andResults =
        index.intersect(rockSongs, countrySongs);

    std::cout << "Rock AND Country: "
              << andResults.size()
              << std::endl;

    auto orResults =
        index.unionSets(rockSongs, countrySongs);

    std::cout << "Rock OR Country: "
              << orResults.size()
              << std::endl;

    auto notResults =
        index.difference(rockSongs, countrySongs);

    std::cout << "Rock NOT Country: "
              << notResults.size()
              << std::endl;

    return 0;
}
