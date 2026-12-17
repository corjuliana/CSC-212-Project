#include "playlistUI.h"
#include <iostream>
#include <iomanip>

#include "filterMenu.h"
#include "playlist_Generator.h"



// displays generated playlist
void displayPlaylist(const std::vector<Song>& playlist){

    // if playlist is empty, it returns no songs
    if (playlist.empty()){
    std::cout << "No songs to display.\n";
    return; }
    long long total_duration = 0;

    std::cout<< "\n====== Your Playlist ======\n";

    for(int i=0; i< static_cast<int>(playlist.size()); i++){
        const Song& song = playlist[i];
        
        //convert song duration to min and ints
        int totalSeconds = song.durationMS / 1000;
        int minutes = totalSeconds / 60;
        int seconds = totalSeconds % 60;

        std::cout << i + 1 << ". "
                  << song.name << " - "
                  << song.artist << " ("
                  << minutes << ":"
                  << std::setfill('0') << std::setw(2)
                  << seconds << ")"
                  <<std::setfill(' ')<< "\n";

        total_duration += song.durationMS;

    }

    // Display total playlist information
    long long playlistSeconds = total_duration / 1000;

    std::cout << "\nTotal songs: " << playlist.size() << "\n";

    std::cout << "Total duration: "
              << playlistSeconds / 60 << ":"
              << std::setfill('0') << std::setw(2)
              << (playlistSeconds%60)<<
              std::setfill(' ')<< "\n";

}


// playlist MENU
void playlistMenu(const std::vector<Song>& All_songs,MusicIndex& index){
    int choice = 0;

    //creates the generator object
    Playlist_Generator generator;

    //stores the generated playlist
    std::vector<Song> playlist;


    while(choice!=3){
        std::cout<< "\n====== MUSIC PLAYLIST GENERATOR ======\n";
        std::cout<< "1. Generate playlist by duration"<<std::endl;
        std::cout<< "2. Generate playlist by number of songs"<<std::endl;
        std::cout<< "3. Exit \n";

        std::cout<<"Enter your choice: ";
        std::cin>>choice;

        // checks for invalid input
        if (std::cin.fail())
        {
            if (std::cin.eof())
            {
                break;
            }

            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input. Please enter 1, 2, or 3.\n";
            choice = 0;
            continue;
        }

        switch(choice){

        case 1:{
            int selected_duration=0;
            //asks user for playlist duration
            std::cout << "\nHow long would you like your playlist (in minutes)? ";
            std::cin >> selected_duration;

            if(std::cin.fail()){
                if(std::cin.eof()){
                    return;
                }

                std::cin.clear();
                std::cin.ignore(1000,'\n');

                std::cout<< "Invalid duration.\n";
                break;
            }

            if(selected_duration<=0||selected_duration>120){
                std::cout<<"Please enter a duration between 1 and 120 minutes.\n";
                break;
            }

            // collect user's preferences
            PlaylistFilters filters = filterMenu();

            // get matching songs using inverted index
        std::unordered_set<int> candidateIDs =
        getCandidateSongs(filters, index, All_songs);

        if (candidateIDs.empty())
        {
        std::cout << "No songs matched your preferences.\n";
        break;
        }

        // generate playlist
        playlist = generator.generateByDuration(candidateIDs, All_songs, selected_duration);

        // display generated playlist
        displayPlaylist(playlist);

        break;}

        
    // case 2 - Generate by count
        case 2:{

         int song_Max= 0;
         //asks user for num of songs
         std::cout << "\nHow many songs would you like? ";
         std::cin >> song_Max;

         //check for invalid input
         if (std::cin.fail()){
            if (std::cin.eof()){
            return;
        }

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Invalid song count.\n";
        break;}

    if (song_Max <= 0){
        std::cout << "Song count must be greater than zero.\n";
        break;}

    // collect user's preferences
    PlaylistFilters filters = filterMenu();

    // get matching songs using inverted index
    std::unordered_set<int> candidateIDs =
        getCandidateSongs(filters, index, All_songs);

    if (candidateIDs.empty()){
        std::cout << "No songs matched your preferences.\n";
        break;}

    // generate playlist
    playlist = generator.generateByCount(candidateIDs, All_songs, song_Max);

    //display generated playlist
    displayPlaylist(playlist);

    //notify user if requested song count not reached
    if(playlist.size()<static_cast<size_t>(song_Max)){
        std::cout<<"\nSorry, only "<< playlist.size()<< " songs matched your preferences.\n";
    }

    break;
    }
        
        case 3:
            std::cout<< "Goodbye!\n";
            break;

        default:
            std::cout<<"Invalid choice. Please try again.\n";
            break;
      } // closes switch

  } // closes loop

} // closes playlistMenu()


