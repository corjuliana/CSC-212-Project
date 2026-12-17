#include "playlistUI.h"
#include <iostream>
#include <vector>
#include "MusicIndex.h"
#include "songReader.h"
#include "playlist_Generator.h"

// compiles program using inverted Musicindex 
//g++ -std=c++17 main.cpp SongReader.cpp MusicIndex.cpp playlistUI.cpp filterMenu.cpp playlistGenerator.cpp -o playlistApp.exe
// runs program - 
// ./playlistApp.exe

int main()
{
    // Load songs from CSV
    SongReader reader;

    std::vector<Song> All_songs =
        reader.loadSongs("../data/Music Info.csv");

    // Check if songs loaded successfully
    if (All_songs.empty())
    {
        std::cout << "Error: No songs were loaded.\n";
        return 1;
    }

    std::cout << "Successfully loaded "
              << All_songs.size() << " songs.\n";

    // Create and build inverted index
    MusicIndex index;
    index.buildIndex(All_songs);

    std::cout << "Music index built successfully!\n";

    // Starts interactive playlist generator
    playlistMenu(All_songs, index);

    return 0;
}
