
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
    
    auto artistSongs =
    index.getSongsByArtist("Lorde");

auto tagSongs =
    index.getSongsByTag("electronic");

auto results =
    index.intersect(artistSongs, tagSongs);

for(int id : results)
{
    std::cout
        << songs[id].name << " - " << songs[id].artist
        << std::endl;
}
    return 0;
}
