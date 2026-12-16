#include "playlistUI.h"
#include <iostream>
#include <iomanip>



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
              << std::setw(2) << playlistSeconds % 60
              << std::setfill(' ') << "\n";

}


// playlist MENU
void playlistMenu(const std::vector<Song>& All_songs,MusicIndex& index){
    int choice = 0;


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
            choice = 0;
        }

        switch(choice){

        case 1:
            std::cout << "Duration selected\n";
            break;

        case 2:
            std::cout<< "Song Count selected\n";
            break;
        
        case 3:
            std::cout<< "Goodbye!\n";
            break;

        default:
            std::cout<<"Invalid choice. Please try again.\n";
            break;
    }

    }

}


// gets a valid menu choice, 0 means back
static int getMenuChoice(int maxChoice)
{
    int choice = -1;

    while (true)
    {
        std::cout << "Enter choice (0 to go back): ";
        std::cin >> choice;

        if (std::cin.eof())
        {
            return 0;
        }

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid input.\n";
        }
        else if (choice >= 0 && choice <= maxChoice)
        {
            return choice;
        }
        else
        {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
}

