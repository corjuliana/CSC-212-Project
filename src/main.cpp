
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
    
   auto songs1 = index.getSongsByArtist("Lorde");
 auto songs2 = index.getSongsByArtist("lorde");
 auto songs3 = index.getSongsByArtist(" LORDE ");

std::cout << songs1.size() << std::endl;
std::cout << songs2.size() << std::endl;
std::cout << songs3.size() << std::endl;
}
