#include "playlistUI.h"
#include <iostream>
#include <iomanip>
#include <unordered_set>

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
    bool hasGeneratedPlaylist = false;


    //playlist removal and autofill
    std::unordered_set<int> originalCandidates;
    std::unordered_set<int> removedIDs;

    // Original requested playlist size
    int originalSongCount = 0;
    bool generatedByDuration = false;


    while(choice!=4){
        std::cout<< "\n====== MUSIC PLAYLIST GENERATOR ======\n";
        std::cout<< "1. Generate playlist by duration"<<std::endl;
        std::cout<< "2. Generate playlist by number of songs"<<std::endl;
        std::cout<< "3. Manage current playlist\n";
        std::cout<< "4. Exit \n";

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
            std::cout << "Invalid input. Please enter 1, 2, 3, or 4.\n";
            choice = 0;
            continue;
        }

        switch(choice){

        case 1:{

            //resets playlist
            playlist.clear();
            originalCandidates.clear();
            removedIDs.clear();
            originalSongCount = 0;
            generatedByDuration = false;
            hasGeneratedPlaylist = false;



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

        
        //checks if playlist generation worked
         if(playlist.empty()){
        std::cout<<"Could not generate a playlist within requested duration.\n";
        break;
        }

        originalCandidates = candidateIDs;
        removedIDs.clear();
        originalSongCount = static_cast<int>(playlist.size());
        generatedByDuration = true;
        hasGeneratedPlaylist = true;

        // display generated playlist
        displayPlaylist(playlist);

        break;}

        
    // case 2 - Generate by count
        case 2:{

         //resets playlist
         playlist.clear();
         originalCandidates.clear();
         removedIDs.clear();
         originalSongCount = 0;
         generatedByDuration = false;
         hasGeneratedPlaylist = false;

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
    
    //saves og requirements for autofill
    originalCandidates = candidateIDs;
    removedIDs.clear();
    originalSongCount=song_Max;
    generatedByDuration = false;
    hasGeneratedPlaylist = true;


    //display generated playlist
    displayPlaylist(playlist);

    //notify user if requested song count not reached
    if(playlist.size()<static_cast<size_t>(song_Max)){
        std::cout<<"\nSorry, only "<< playlist.size()<< " songs matched your preferences.\n";
    }

    break;
    }
        // displays playlist and allows removing/filling songs
        case 3:{
            if(!hasGeneratedPlaylist){
                std::cout<<"No songs in your current playlist.\n";
                break;
            }
            int manageChoice=0;
            while(manageChoice!=3){
                displayPlaylist(playlist);

                std::cout<<"\n====== MANAGE PLAYLIST ======\n";
                std::cout<<"1. Remove a song\n";
                std::cout<<"2. Autofill playlist\n";
                std::cout<<"3. Back to main menu\n";
                std::cout<< "Enter your choice: ";

                if(!(std::cin>>manageChoice)){
                    if(std::cin.eof()){
                        return;
                    }

                    std::cin.clear();
                    std::cin.ignore(1000,'\n');
                    std::cout<<"Invalid input\n";
                    continue;
                }

                switch(manageChoice){
                    case 1: {
                        int songNumber;
                        std::cout<< "Enter the number of the song to remove: \n";

                        //error cases
                        if(!(std::cin >> songNumber)){
                            if(std::cin.eof()){
                                return;
                            }

                            std::cin.clear();
                            std::cin.ignore(1000, '\n');

                            std::cout<<"Invalid song number.\n";
                            break;
                        }

                        if(songNumber<1|| songNumber>static_cast<int>(playlist.size())){
                            std::cout <<"Song number is out of range.\n";
                            break;
                        }

                        int index = songNumber-1;

                        //removes song so autofill doesn't reselect
                        removedIDs.insert(playlist[index].id);

                        std::cout<<"Removed: "<<playlist[index].name<<" - "<<playlist[index].artist <<"\n";

                        playlist.erase(playlist.begin()+index);
                        break;
                    }

                    //not supported with generatebyDuration
                    case 2:{
                        if(generatedByDuration){
                            std::cout<<"Autofill is currently supported for song-count playlists only.\n";
                            break;
                        }

                        //songs matching og preference
                        std::unordered_set<int>refillCandidates = originalCandidates;

                        //exclude songs currently in playlist
                        for(const Song& song:playlist){
                            refillCandidates.erase(song.id);
                        }

                        //exclude previously removed songs
                        for(int id:removedIDs){
                            refillCandidates.erase(id);
                        }

                        int missingSongs =originalSongCount -static_cast<int>(playlist.size());

                        // full capacity
                        if(missingSongs<=0){
                            std::cout<<"Playlist already full.\n";
                            break;
                        }

                        auto replacements = generator.generateByCount(refillCandidates, All_songs, missingSongs);

                        playlist.insert(playlist.end(),replacements.begin(),replacements.end());

                        std::cout<<"Added  " << replacements.size()<<" new songs. \n";

                        if(replacements.size()<static_cast<size_t>(missingSongs)){
                            std::cout<<"Not enough eligible songs to completely refill the playlist.\n";
                        }
                        break;

                    }

                    case 3:
                        std::cout<<"Returning to main menu.\n";
                        break;

                    default:
                        std::cout<<"Invalid choice. Please select again.\n";
                        break;
                        
                }
            }

                break;


        }

        case 4:
            std::cout <<"Goodbye!\n";
            break;
            

        default:
            std::cout<<"Invalid choice. Please try again.\n";
            break;
      } // closes switch

  } // closes loop

} // closes playlistMenu()


